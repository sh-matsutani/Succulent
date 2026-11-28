#ifndef sucussource_included
#define sucussource_included

class sucussource {
protected:
    sheaf<QsmpII, double> o_;
public:
    sucussource() : o_() {}
    sucussource(const square& S);
    sucussource(const sheaf<QsmpII, double>& o);
    sucussource(const sucussource&    Ss);
    ~sucussource() {}
    void setby(const square& S);
    void setby(const sucussource& Ss);
    void setby(const sheaf<QsmpII, double>& Ss);
    void print() const;
    void write(ofstream& fout) const;
    void read( ifstream& fin);
    void operator=(const sucussource& Ss);
    
          sheaf<QsmpII, double>& operator()()       { return o_; }
    const sheaf<QsmpII, double>& operator()() const { return o_; }
          double& operator()(const iSqII& i)        { return o_(i); }
    const double& operator()(const iSqII& i)  const { return o_(i); }
          double& operator()(const int& ix, const int& iy) 
	                                               { return o_(ix, iy); }
    const double& operator()(const int& ix, const int& iy) const 
                                                       { return o_(ix, iy); }
          double& operator()(const vectZ2& ivec)       { return o_(ivec); }
    const double& operator()(const vectZ2& ivec) const { return o_(ivec); }
          double  operator()(const vectR2& pnt)  const { return o_(pnt); }
          double  operator()(const double& dx, const double& dy) const 
	                                               { return o_(dx, dy); }
  private:
};

#endif
