#ifndef growleaf_included
#define growleaf_included

class paramsleaf {
protected:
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
    double init_ds_;
    double epsratioI_dfrm_cmp_;
    double epsratioII_dfrm_cmp_;
    int    init_nvs_;
    int    init_ncpnts_;
    int    type_;
public:
    paramsleaf() : init_pos_(0.0), init_rad_(0.0),
                   vel_translation_(0.0),
                   vel_extension_(0.0),
                   vel_enlarge0_(0.0),
                   vel_enlargeI_(0.0),
                   vel_enlargeII_(0.0),
                   alph_translationI_(0.0),
                   vel_slow_age_(0.0),
                   beta_enlargeI_(0.0),
                   ratio_localglobal_(0.0),
                   dist_min_(0.0), 
                   deltat_leaves_(0.0),
                   init_ds_(0.0),
                   epsratioI_dfrm_cmp_(0.0),
                   epsratioII_dfrm_cmp_(0.0),
                   init_nvs_(10), 
                   init_ncpnts_(10), type_(2) { }
    paramsleaf(const paramsleaf& pd);
    ~paramsleaf() {}
    void setby(const double& pos, const double& rad,
               const double& vel_translation,
               const double& vel_extension,
               const double& vel_enlarge0,
               const double& vel_enlargeI,
               const double& vel_enlargeII,
               const double& alph_translationI,
               const double& vel_slow_age,
               const double& beta_enlargeI,
               const double& ratio_localglobal,
               const double& dist_min,
               const double& deltat_leaves,
               const double& epsratioI_dfrm_cmp,
               const double& epsratioII_dfrm_cmp,
               const int&    init_nvs,
               const int&    init_ncpnts,
               const int&    type);
    void setby(const paramsleaf& pl);
    void operator=(const paramsleaf& pl);
    const double& init_pos()          const { return init_pos_; }
    const double& init_rad()          const { return init_rad_; }
    const double& vel_translation()   const { return vel_translation_; }
    const double& vel_extension()     const { return vel_extension_; }
    const double& vel_enlarge0()      const { return vel_enlarge0_; }
    const double& vel_enlargeI()      const { return vel_enlargeI_; }
    const double& vel_enlargeII()     const { return vel_enlargeII_; }
    const double& alph_translationI() const { return alph_translationI_; }
    const double& vel_slow_age()      const { return vel_slow_age_; }
    const double& beta_enlargeI()     const { return beta_enlargeI_; }
    const double& ratio_localglobal() const { return ratio_localglobal_; }
    const double& dist_min()          const { return dist_min_; }
    const double& deltat_leaves()     const { return deltat_leaves_; }
    const double& init_ds()           const { return init_ds_; }
    const double& epsratioI_dfrm_cmp()  const { return epsratioI_dfrm_cmp_; }
    const double& epsratioII_dfrm_cmp() const { return epsratioII_dfrm_cmp_; }
    const int&    init_nvs()      const { return init_nvs_; }
    const int&    init_ncpnts()   const { return init_ncpnts_; }
    const int&    type()          const { return type_; }
};


class growleaf {
protected:
    paramsleaf     pleaf_;
    const square*  Sq_;
    vector<vectR2> pntinit_;
public:
    growleaf() {}
    growleaf(const paramsleaf& pleaf, const square& Sq);
    growleaf(const growleaf& Grow);
    ~growleaf() {}
    void setby(const paramsleaf& pleaf, const square& Sq);
    void setby(const growleaf& Grow);
    void operator=(const growleaf& Grow);
    const square& Sq() const { return *Sq_; }
    void firstleaf(leaves& Lf) const;
    void generate(leaves& Lf, const sucusfield& Sf) const;
    void operator()(leaves& Lf, const sucuscurrent& Sc,
                    const double& dt) const;
  private:
    void deformmove_typeI( leaves& Lf, const sucuscurrent& Sc,
                                      const double& dt) const;
    void deformmove_typeII(leaves& Lf, const sucuscurrent& Sc,
                                       const double& dt) const;
    double slowfactor_age(const double& age) const;
    double growratio_t(const double& dfdt,    const double& cvabs) const;
    double growratio_n(const double& dfdn,    const double& dfdnmax,
                       const double& dfdnmin, const double& dfdnave) const;
    bool   dist_enough(const leaves& Lf) const;
    bool   interval_enough(const leaves& Lf) const;
    void   comp_pntinit();
    void   find_minpnt(vectR2& pnt, const sucusfield& Sf) const;
};

#endif
