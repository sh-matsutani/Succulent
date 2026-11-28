#ifndef sucusfield_included
#define sucusfield_included

class sucusfield {
protected:
    sheaf<QsmpII, double> o_;
public:
    sucusfield() : o_() {}
    sucusfield(const square& S);
    sucusfield(const sheaf<QsmpII, double>& o);
    sucusfield(const sucusfield&    Sf);
    ~sucusfield() {}
    void setby(const square& S);
    void setby(const sucusfield& Sf);
    void setby(const sheaf<QsmpII, double>& Sf);
    void print() const;
    void write(ofstream& fout) const;
    void read( ifstream& fin);
    void operator=(const sucusfield& Sf);
    
          sheaf<QsmpII, double>& operator()()        { return o_; }
    const sheaf<QsmpII, double>& operator()() const  { return o_; }
          double& operator()(const iSqII& i)       { return o_(i); }
    const double& operator()(const iSqII& i) const { return o_(i); }
          double& operator()(const int& ix, const int& iy) 
	                                               { return o_(ix, iy); }
    const double& operator()(const int& ix, const int& iy) const 
                                                       { return o_(ix, iy); }
          double& operator()(const vectZ2& ivec)       { return o_(ivec); }
    const double& operator()(const vectZ2& ivec) const { return o_(ivec); }
          double  operator()(const vectR2& pnt)  const { return o_(pnt); }
          double  operator()(const double& dx, const double& dy) const 
	                                               { return o_(dx, dy); }
    void maxmin(double& max, double& min) const;
  private:
};

class sucuscurrent {
protected:
    sheafV<double> o_;
public:
    sucuscurrent() : o_() {}
    sucuscurrent(const square& S);
    sucuscurrent(const sheaf<QsmpII, double>& o);
    sucuscurrent(const sucuscurrent&    Sc);
    ~sucuscurrent() {}
    void setby(const square& S);
    void setby(const sucuscurrent& Sc);
    void setby(const sheafV<double>& o);
    void print() const;
    void write(ofstream& fout) const;
    void read( ifstream& fin);
    void operator=(const sucuscurrent& Sc);
    
          sheafV<double>& operator()()        { return o_; }
    const sheafV<double>& operator()() const  { return o_; }
          sheaf<QsmpIx, double>& x()        { return o_.x; }
    const sheaf<QsmpIx, double>& x() const  { return o_.x; }
          sheaf<QsmpIy, double>& y()        { return o_.y; }
    const sheaf<QsmpIy, double>& y() const  { return o_.y; }
          double& x(const iSqII& i)       { return o_.x(i); }
          double& y(const iSqII& i)       { return o_.y(i); }
    const double& x(const iSqII& i) const { return o_.x(i); }
    const double& y(const iSqII& i) const { return o_.y(i); }
          double& x(const int& ix, const int& iy)       { return o_.x(ix, iy); }
          double& y(const int& ix, const int& iy)       { return o_.y(ix, iy); }
    const double& x(const int& ix, const int& iy) const { return o_.x(ix, iy); }
    const double& y(const int& ix, const int& iy) const { return o_.y(ix, iy); }
          double& x(const vectZ2& ivec)       { return o_.x(ivec); }
          double& y(const vectZ2& ivec)       { return o_.y(ivec); }
    const double& x(const vectZ2& ivec) const { return o_.x(ivec); }
    const double& y(const vectZ2& ivec) const { return o_.y(ivec); }
          double  x(const vectR2& pnt)  const { return o_.x(pnt); }
          double  y(const vectR2& pnt)  const { return o_.y(pnt); }
          double  x(const double& dx, const double& dy) const 
	                                      { return o_.x(dx, dy); }
          double  y(const double& dx, const double& dy) const 
	                                      { return o_.y(dx, dy); }
    vectR2  operator()(const vectR2& pnt)  const
                            { return vectR2(o_.x(pnt), o_.y(pnt)); }
  private:
};

#endif

