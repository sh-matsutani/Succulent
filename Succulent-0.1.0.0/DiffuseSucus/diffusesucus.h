#ifndef diffusesucus_included
#define diffusesucus_included

class paramsdiff {
protected:
    double coef_;                 // diffusion coefficient (mu in the paper)
public:
    paramsdiff() : coef_(0.0) { }
    paramsdiff(const paramsdiff& pd);
    paramsdiff(const double&     coef);
    ~paramsdiff() {}
    void setby(const double&     coef);
    void setby(const paramsdiff& pd);
    void operator=(const paramsdiff& pd);
    void          coef(const double& coef)     { coef_ = coef; }
    const double& coef()                 const { return coef_; }
};

class paramssource {
protected:
    double center_radius_;
    double center_strength_;
    double leaf_init_strength_;   // q_init : q_l(age) for age <= t0
    double leaf_finl_strength_;   // q_final: q_l(age) for age >= t1
    double leaf_age0_;            // t0
    double leaf_ageI_;            // t1
public:
    paramssource() : center_radius_(0.0), center_strength_(0.0),
                      leaf_init_strength_(0.0), leaf_finl_strength_(0.0),
                      leaf_age0_(0.0), leaf_ageI_(0.0) {}
    paramssource(const double& rad,  const double& str,
                 const double& init, const double& finl,
                 const double& age0, const double& ageI);
    paramssource(const paramssource& psc);
    ~paramssource() {}
    void  setby(const double& rad,  const double& str,
                const double& init, const double& finl,
                const double& age0, const double& ageI);
    void  setby(const paramssource& psc);
    void  operator=(const paramssource& psc);
    void  center_radius(    const double& rad) { center_radius_     = rad; }
    void  center_strength(  const double& str) { center_strength_   = str; }
    void  leaf_init_strength(const double& init) { leaf_init_strength_ = init; }
    void  leaf_finl_strength(const double& finl) { leaf_finl_strength_ = finl; }
    void  leaf_age0(         const double& age)  { leaf_age0_          = age;  }
    void  leaf_ageI(         const double& age)  { leaf_ageI_          = age;  }
    const double& center_radius()     const { return center_radius_; }
    const double& center_strength()   const { return center_strength_; }
    const double& leaf_init_strength() const { return leaf_init_strength_; }
    const double& leaf_finl_strength() const { return leaf_finl_strength_; }
    const double& leaf_age0()          const { return leaf_age0_; }
    const double& leaf_ageI()          const { return leaf_ageI_; }
};



class diffusesucus {
protected:
    paramsdiff    pdiff_;
    paramssource  psource_;
    vector<iSqII> iSqcntr_;
    const square* Sq_;
public:
    diffusesucus() {}
    diffusesucus(const paramsdiff& pdiff, const paramssource& psource,
                 const square& Sq);
    diffusesucus(const diffusesucus& Diff);
    ~diffusesucus() {}
    void setby(const paramsdiff& pdiff, const paramssource& psource,
               const square& Sq);
    void setby(const diffusesucus& Diff);
    void operator=(const diffusesucus& Diff);
    void operator()(const sucusfield&   Sf, sucuscurrent& Sc) const;
    void operator()(const leaves&       Lf, sucussource& Ss) const;
    void operator()(const sucuscurrent& Sc, const sucussource&  Ss,
                    const double&       dt, sucusfield&   Sf) const;
  private:
    void comp_iSqcntr(const square& Sq);
    double strength(const double& age) const;
	    
};

#endif
