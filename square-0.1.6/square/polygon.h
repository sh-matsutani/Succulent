#ifndef polygon_included
#define polygon_included

class polygon {
 public:
    vector<vectR2> v_;
    vector<vectR2> u_; // vdual_;
    vector<vectR2> n_;
    vector<vectR2> t_;
    vector<double> l_;
    vector<double> s_;
    int            nvs_;
    vectR2         c_;
    vectR2         max_;
    vectR2         min_;
    //
    polygon(const vector<vectR2>& v);
    polygon(const polygon& poly);
    polygon() : v_(), u_(), n_(), t_(), l_(), s_(), 
                nvs_(0), c_(), max_(), min_() {}
    ~polygon() {}
    void print() const;
    void print(ofstream& fout) const;
    void print_all() const;
    void print_all(ofstream& fout) const;
    void setby(const vector<vectR2>& v);
    void setby(const polygon& poly);
    void resetby(const vector<vectR2>& v);
    void write(ofstream& fout) const;
    void read( ifstream& fin);
    void operator=(const polygon& poly);
    const int&    nvs() const { return nvs_; }
    const vectR2& c()   const { return c_; }
    const vectR2& max() const { return max_; }
    const vectR2& min() const { return min_; }
    const vector<vectR2>& n() const { return n_; }
    const vectR2& v(const int& i) const { return v_[i]; }
    const vectR2& t(const int& i) const { return t_[i]; }
    const vectR2& n(const int& i) const { return n_[i]; }
    const double& l(const int& i) const { return l_[i]; }
    const double& s(const int& i) const { return s_[i]; }
    const vectR2& u(    const int& i) const { return u_[i]; }
    const vectR2& vdual(const int& i) const { return u_[i]; }

    double area() const;
    vectR2 v(const double& s) const;
    int    nwind( const double& s) const;
    double modlen(const double& s) const;
    int    is(const double& s) const;
    double len() const { return s_[nvs_ - 1]; }
    void reform(const double& ds);
    void reform(const int&    nvs);
    void reform(const int&    nvs, const double& ds);
    void renumber(const int&  i0);
    vector<vectR2> pos_deform(const vector<double>&  w,
                              const double& eps,
                              const double& ratio_min) const;
    void deform(const vector<double>&  w,
                const double& eps, const double& ratio_min);
    void move(  const vectR2&          v);
    void rotate(const double&          theta);
    bool isin(       const vectR2& pnt) const;
    bool isin_convex(const vectR2& pnt) const;
  private:
    void all_resize(const int& nsize);
    void comp();
    void maxmin_comp();
    void u_comp();
    void t_comp();
    void n_comp(const vector<vectR2>& t);
    void l_comp();
    void s_comp(const vector<double>& l);
    void c_comp(const vector<vectR2>& v);
    void n_normalized();
    vectR2 n(const vectR2& v) const;
    double determinant(const double& a11, const double& a12, 
                       const double& a21, const double& a22) const;
    vectR2 solve(const double& a11, const double& a12, 
                 const double& a21, const double& a22, 
                 const vectR2& b,   const double& det) const;
    vectR2 new_v(const vectR2& up,  const vectR2& tp,
                 const vectR2& um,  const vectR2& tm,
                 const double& eps, const double& ratio_min) const;
    vectR2 rotate(const double& theta, const vectR2& v) const;
};

#endif
