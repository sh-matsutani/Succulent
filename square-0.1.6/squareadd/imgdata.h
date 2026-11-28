#ifndef imgdata_INCLUDED
#define imgdata_INCLUDED

//namespace imgfiledbasic {

typedef sheaf<QsmpII, double> imgfield;
typedef sheaf<QsmpII, int>    digfield;


class imgdata {
    double dMAX;
    double dMIN;

    square   S_;
    imgfield Img_;
    string   name_;
    bool     normalized_;
    double   vmax_;
    double   vmin_; 
    bool     debug_;
  public:
    imgdata() : dMAX(255.0), dMIN(0.0),
                S_(), Img_(), name_(), normalized_(false),
                vmax_(0.0), vmin_(0.0), debug_(false) {}
    imgdata(const square&   S,   const string& name);
    imgdata(const imgfield& Img, const string& name);
    imgdata(const imgdata&  Idata);
    ~imgdata() {}
    void setby(const square&   S,   const string& name);
    void setby(const imgfield& Img, const string& name);
    void setby(const imgdata&  Idata);
    void setmaxmin();
    void operator=(const imgdata&  Idata);
    void vmax(const double& value) { vmax_ = value; }
    void vmin(const double& value) { vmax_ = value; }
    const string& name() const  { return name_; }
    const double& vmax() const  { return vmax_; }
    const double& vmin() const  { return vmin_; }
    const square& S()    const  { return S_; }
    const imgfield& Img() const { return Img_; }
          imgfield& Img()       { return Img_; }
    const double& Img(       const iSqII& isq) const { return Img_(isq); }
          double& Img(       const iSqII& isq)       { return Img_(isq); }
    const double& operator()(const iSqII& isq) const { return Img_(isq); }
          double& operator()(const iSqII& isq)       { return Img_(isq); }
    const double& Img(const int& ix, const int& iy) const 
                                { return Img_(ix,iy); }
    const double& operator()(const int& ix, const int& iy) const 
                                { return Img_(ix,iy); }
    void renamedby(const string& name) { name_ = name; }
    void normalization();
    void recoverdata();
 private:
    double max() const;
    double min() const;
};

class digdata {
    int      dMAX;
    int      dMIN;

    square   S_;
    digfield Img_;
    string   name_;
    bool     normalized256_;
    int      vmax_;
    int      vmin_; 
    bool     debug_;
  public:
    digdata() : dMAX(255.0), dMIN(0.0),
                S_(), Img_(), name_(), normalized256_(false),
                vmax_(0.0), vmin_(0.0), debug_(false) {}
    digdata(const square&   S,   const string& name);
    digdata(const digfield& Img, const string& name);
    digdata(const digdata&  Idata);
    ~digdata() {}
    void setby(const square&   S,   const string& name);
    void setby(const digfield& Img, const string& name);
    void setby(const digdata&  Idata);
    void operator=(const digdata&  Idata);
    void vmax(const int& value) { vmax_ = value; }
    void vmin(const int& value) { vmax_ = value; }
    const digfield& Img() const { return Img_; }
          digfield& Img()       { return Img_; }
    const int& Img(const iSqII& isq) const { return Img_(isq); }
          int& Img(const iSqII& isq)       { return Img_(isq); }
    const int& operator()(const iSqII& isq) const { return Img_(isq); }
          int& operator()(const iSqII& isq)       { return Img_(isq); }
    const int& Img(const int& ix, const int& iy) const 
                                { return Img_(ix,iy); }
    const int& operator()(const int& ix, const int& iy) const 
                                { return Img_(ix,iy); }
    const string& name() const  { return name_; }
    const int& vmax() const  { return vmax_; }
    const int& vmin() const  { return vmin_; }
    const square& S()    const  { return S_; }
    void renamedby(const string& name) { name_ = name; }
    void normalization256();
    void From(const  imgdata&  Imgdata);
    void To(         imgdata&  Imgdata) const;
    void From(const  imgfield&  Imgfield, const string& name);
    void To(         imgfield&  Imgfield) const;
    void From(const imgdata&  Idata, const string& name,
              const int&      nsteps, 
              const int&      imax,   const int&      imin);
    void From(const imgfield& Ifield, const string& name,
              const double&   dmax,   const double& dmin,
              const int&      nsteps, 
              const int&      imax,   const int&      imin);
    void From(const imgfield& Ifield, const string& name,
              const vector<double>& dvalue,
              const vector<int>&    ivalue);
    void contor(const imgdata& Idata, const string& name,
                const int& nlines,
                const int& imax,   const int& imin);
    void contor(const imgdata& Idata, const string& name,
                const vector<double>& dvalue,
                const vector<int>&    ivalue);
    sheaf<QsmpIx, int> diffx();
    sheaf<QsmpIy, int> diffy();
    digfield contour(sheaf<QsmpIx,int>& dx, 
                     sheaf<QsmpIy,int>& dy,
                     const int&         vline,
                     const int&         vbkgnd);
 private:
    int  max() const;
    int  min() const;
};

#endif
