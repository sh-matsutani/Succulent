#ifndef dispsucculent_included
#define dispsucculent_included

class dispparameter {
    string filehead_;
    int    ibegin_;
    int    iend_;
    int    interval_;
    int    iterminal_;
public:
    dispparameter() {}
    dispparameter(const dispparameter& Dpara);
    dispparameter(const string& filehead,
                  const int& ibegin,   const int& iend,
                  const int& interval, const int& iterminal);
    ~dispparameter() {}
    void setby(const dispparameter& Dpara);
    void setby(const string& filehead,
               const int& ibegin,   const int& iend,
               const int& interval, const int& iterminal);
    void operator=(const dispparameter& Dpara);
    const string& filehead() const { return filehead_; }
    const int& iterminal()   const { return iterminal_; }
    const int& interval()    const { return interval_; }
    const int& ibegin()      const { return ibegin_; }
    const int& iend()        const { return iend_; }
    void print() const;
    string leafname(  const int& it) const;
    string sucusname( const int& it) const;
    string sucusCname(const int& it) const;
    bool willoutput(const int& it) const {
        if (it < ibegin())        return false;
        if (it > iend())          return false;
        if (it > iterminal())     return false;
        if (it % interval() == 0) return true;
        return false;
    }
};

class dispsucculent {
protected:
    imgdata               Idata_;
    digdata               Ddata_;
    vector<vectR2>        vtx_; 
    tobmp                 Tobmp_;
  public:
    dispsucculent() : Idata_(), Ddata_(), vtx_(0), Tobmp_() {}
    dispsucculent(const square& Sqr,              const string& name);
    dispsucculent(const sheaf<QsmpII, double>& o, const string& name);
    dispsucculent(const dispsucculent& DispS);
    ~dispsucculent() {}
    void setby(const square& Sqr,              const string& name);
    void setby(const sheaf<QsmpII, double>& o, const string& name);
    void setby(const dispsucculent& DispS);
    void operator=(const dispsucculent& DispS);
    void settype(const string& type);
    const imgdata& Idata() const { return Idata_;  }
          imgdata& Idata()       { return Idata_;  }
    void initialize();
    void initialize(const sheaf<QsmpII, double>& o);
    void Ddata_contour(const int& nlines);
    void Ddata_contour(const vector<double>& dvalue);
    void Ddata_polygon(const polygon& poly);
    void Ddata_leaves( const leaves&  Lvs);
    void Tobmp();
    void TobmpImg();
};

class outpsucculent {
    double   x_;
    double   y_;
    string   fnamex_;
    string   fnamey_;
    ofstream foutx_;
    ofstream fouty_;
  public:
    outpsucculent() : x_(), y_(), fnamex_(), fnamey_(), foutx_(), fouty_() {}
    outpsucculent(const outpsucculent& OutpS);
    outpsucculent(const double& x,  const double& y, const string& filehead);
    ~outpsucculent() {}
    void setby(const double& x,  const double& y, 
               const string& filehead);
    void setby(const outpsucculent &OutpS);
    void operator=(const outpsucculent &OutpS);
    void operator()(const sheaf<QsmpII, double>& o, const double& time,
                    const int& itime);
    void xdir(const sheaf<QsmpII, double>& o, const double& time, const int& itime);
    void ydir(const sheaf<QsmpII, double>& o, const double& time, const int& itime);
    void close();
  private:
    string fnamex(const string& filehead) const;
    string fnamey(const string& filehead) const;
    void open();
};

#endif

