#ifndef leaf_included
#define leaf_included

class leaf {
protected:
    double         age_;
    polygon        poly_;
    vector<iSqII>  iSqin_;
    const square*  Sq_;
    double         cr_;
    double         ctheta_;
    double         rmin_;
public:
    leaf() : poly_(), iSqin_(0), Sq_() {}
    leaf(const square& Sq);
    leaf(const leaf&    Lf);
    leaf(const vector<vectR2>& v, const square& Sq);
    leaf(const polygon& poly,     const square& Sq);
    ~leaf() {}
    void setby(const square& Sq);
    void setby(const leaf&    Lf);
    void setby(const vector<vectR2>& v, const square& Sq);
    void setby(const polygon& poly,     const square& Sq);
    void setby(const vectR2& cnt, const int& nvs, const double& radius,
               const square& Sq);
    void print() const;
    void print(ofstream& fout) const;
    void print_all() const;
    void print_all(ofstream& fout) const;
    void write(ofstream& fout) const;
    void read( ifstream& fin); // require setby(Sq) or leaf(Sq);
    void operator=(const leaf& lf);
    const int&    nvs()    const { return poly_.nvs(); }
    int           ncells() const { return iSqin_.size(); }
    const double& cr()     const { return cr_;       }
    const double& ctheta() const { return ctheta_;   }
    const double& rmin()   const { return rmin_;     }
    const double& age()    const { return age_; }
          double& age()          { return age_; }
    void          age(const double& dt) { age_ += dt; }
    const vectR2& c()      const { return poly_.c(); }
    const vectR2& v(const int& i) const { return poly_.v_[i]; }
    const vectR2& t(const int& i) const { return poly_.t_[i]; }
    const vectR2& n(const int& i) const { return poly_.n_[i]; }
    const double& l(const int& i) const { return poly_.l_[i]; }
    const double& s(const int& i) const { return poly_.s_[i]; }
    const vectR2& u(    const int& i) const { return poly_.u_[i]; }
    const vectR2& vdual(const int& i) const { return poly_.u_[i]; }
    double area()              const { return poly_.area(); }
    const polygon& poly()      const { return poly_; }
    vectR2 v(const double& s)  const { return poly_.v(s); }
    int    is(const double& s) const { return poly_.is(s); }
    double len()               const { return poly_.len(); }
    void reform(const double& ds)  { poly_.reform(ds);   }
    void reform(const int&    nvs) { poly_.reform(nvs);  }
    void renumber(const int&  i0)  { poly_.renumber(i0); }
    vector<vectR2> get_grad(const sheafV<double>& grdf) const;
    void deform(const vector<double>& dv,
                const double&         eps, const double& epsratio);
    void move(  const vectR2& v);
    void deform_move(const vector<double>& dv,  const vectR2& v,
                     const double&         eps, const double& epsratio);
    void rotate(const double& theta);
    vector<iSqII>  iSqIIin(const square& Sq) const;
    const iSqII&   iSqin(  const int& i) const  { return iSqin_[i]; }
  private:
    void comp();
    void comp_iSqin(const square& Sq);
    void comp_crtheta();
    void comp_rmin();
};

class leaves {
protected:
    sheaf<QsmpII, int> exist_;
    vector<leaf>       Lf_;
    const square*      Sq_;
    int                nlves_;
public:
    leaves() : exist_(), Lf_(), Sq_(), nlves_(0) {}
    leaves(const square& Sq);
    leaves(const square& Sq, const vector<leaf>& Lf);
    leaves(const leaves&    Lf);
    ~leaves() {}
    const int&    nlves() const { return nlves_; }
    void setby(const square& Sq);
    void setby(const square& Sq, const vector<leaf>& Lf);
    void setby(const leaves&    Lf);
    void operator=(const leaves& Lf);
    void print() const;
    void print(ofstream& fout) const;
    void print_all() const;
    void print_all(ofstream& fout) const;
    void write(ofstream& fout) const;
    void read( ifstream& fin);
    const leaf& Lf(const int& i) const { return Lf_[i]; }
          leaf& Lf(const int& i)       { return Lf_[i]; }
    const leaf& operator()(const int& i) const { return Lf_[i]; }
          leaf& operator()(const int& i)       { return Lf_[i]; }
    const sheaf<QsmpII, int>& exist() const { return exist_; }
          sheaf<QsmpII, int>& exist()       { return exist_; }
    const int& exist(const iSqII& iq) const { return exist_(iq); }
    void  age(const double& dt);
    void push_back(const leaf& Lf);
    bool isdisjoint() const;
    bool isdisjoint(const leaf& Lf) const;
    void exist_redefined() { regist_exist(); }
  private:
    void regist_exist();
    void regist_exist(const leaf& Lf);
};

#endif

