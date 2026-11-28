#ifndef progresssucus_included
#define progresssucus_included

class PSparameter {
protected:
    int     iterminal_;
    int     ibegin_leaf_;
    int     interval_leaf_;
    double  dt_;
public:
    PSparameter() : iterminal_(0), interval_leaf_(10), dt_(0.0) { }
    PSparameter(const PSparameter& PSP);
    PSparameter(const int&     iterminal,     const int&     ibegin_leaf,
                const int&     interval_leaf, const double&  dt);
    ~PSparameter() {}
    void  setby(const PSparameter& PSP);
    void  setby(const int&     iterminal,     const int&     ibegin_leaf,
                const int&     interval_leaf, const double&  dt);
    void  operator=(const PSparameter& PSP);
    void  iterminal(    const int&    iterm) { iterminal_     = iterm; }
    void  ibegin_leaf(  const int&    iterm) { ibegin_leaf_   = iterm; }
    void  interval_leaf(const int&    iterm) { interval_leaf_ = iterm; }
    void  dt(           const double& ds)    { dt_            = ds;    }
    const int&    iterminal()      const { return iterminal_; }
    const int&    interval_leaf()  const { return interval_leaf_; }
    const int&    ibegin_leaf()    const { return ibegin_leaf_; }
    const double& dt()             const { return dt_; }
};

class progresssucus {
protected:
    PSparameter  params_;
public:
    progresssucus() : params_() {}
    progresssucus(const progresssucus& Psucus);
    progresssucus(const PSparameter&   params);
    ~progresssucus() {}
    void setby(const progresssucus& Psucus);
    void setby(const PSparameter& params);
    void operator=(const progresssucus& Psucus);
    const PSparameter& params() const { return params_; }
    const int& iterminal() const { return params().iterminal(); }

    bool willputaleaf(const int& itime) const {
	return (itime == params_.ibegin_leaf());
    }
    bool willgrowleaf(const int& itime) const {
	if (itime <= params_.ibegin_leaf()) return false;
	return (itime % params_.interval_leaf()) == 0;
    }
    bool doesfinish(  const int& itime) const {
	return itime == params_.iterminal();
    }
    const double& dt()  const { return params_.dt(); }
           double dtL() const { return dt() * params_.interval_leaf(); }
private:
};

#endif


