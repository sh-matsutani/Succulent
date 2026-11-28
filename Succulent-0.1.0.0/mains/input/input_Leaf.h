#ifndef input_Leaf_INCLUDE
#define input_Leaf_INCLUDE

namespace  Succulent {
namespace  inputdata  {
    class Leaf : public jparams {
        string type_;
        double init_pos_;
        double init_rad_;
        double vel_translation_;
        double vel_extension_;
        double vel_enlarge0_;
        double vel_enlargeI_;
        double vel_enlargeII_;
        double alph_translationI_;
        double vel_slow_age_;
        double beta_enlargeI_;
        double ratio_localglobal_;
        double dist_min_;
        double deltat_leaves_;
        double epsratioI_dfrm_cmp_;
        double epsratioII_dfrm_cmp_;
        int    init_nvs_;
        int    init_ncpnts_;
    public:
        Leaf() : jparams() {} 
        Leaf(const string& file, const bool& debug) : 
               jparams(file, debug){}
        Leaf(const string& file, const content& cont,
              const bool& debug = true) : 
               jparams(file, cont, debug){}
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        ~Leaf() {}
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
	void setby(const Leaf& iLf);
	void operator=(const Leaf& iLf);
        const string& type()            const { return type_;        }
        const double& init_pos()        const { return init_pos_;    }
        const double& init_rad()        const { return init_rad_;    }
        const double& vel_translation() const { return vel_translation_;   }
        const double& vel_extension()   const { return vel_extension_;   }
        const double& vel_enlarge0()    const { return vel_enlarge0_;   }
        const double& vel_enlargeI()    const { return vel_enlargeI_;   }
        const double& vel_enlargeII()   const { return vel_enlargeII_;   }
        const double& alph_translationI() const { return alph_translationI_; }
        const double& vel_slow_age()      const { return vel_slow_age_; }
        const double& beta_enlargeI()     const { return beta_enlargeI_;   }
        const double& ratio_localglobal() const { return ratio_localglobal_; }
        const double& dist_min()        const { return dist_min_;    }
        const double& deltat_leaves()      const { return deltat_leaves_; }
        const double& epsratioI_dfrm_cmp() const { return epsratioI_dfrm_cmp_; }
        const double& epsratioII_dfrm_cmp() 
		                      const { return epsratioII_dfrm_cmp_; }
        const int&    init_nvs()      const { return init_nvs_;    }
        const int&    init_ncpnts()   const { return init_ncpnts_; }
        void print() const;
    };
}
}
#endif
