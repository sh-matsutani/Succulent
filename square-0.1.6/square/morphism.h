#ifndef morphism_included
#define morphism_included

class oboxZ {
    vectZ2 max_;
    vectZ2 min_;
    bool    inner_;
    char    BCtype_;
public:
    oboxZ(const vectZ2& maxi, const vectZ2& mini) : 
          max_(maxi), min_(mini), inner_(true), BCtype_('P') {}
    oboxZ(const vectZ2& maxi, const vectZ2& mini, bool inner, char bctype) {
        setby(maxi, mini, inner, bctype);
    }
    void setby(const vectZ2& maxi, const vectZ2& mini) {
        max_    = maxi;
        min_    = mini;
        inner_  = true;
        BCtype_ = 'P';
    }
    void setby(const vectZ2& maxi, const vectZ2& mini, 
                bool inner, char bctype) {
        max_    = maxi;
        min_    = mini;
        inner_  = inner;
        BCtype_ = bctype;
    }
    oboxZ()  {}
    ~oboxZ() {}
    const vectZ2& omax() const { return max_;    }
    const vectZ2& omin() const { return min_;    }
    const bool&   inner() const { return inner_;  }
    const char&  BCtype() const { return BCtype_; }

    bool ok(const vectZ2& ipnt) const{
        ///return true;
        if (BCtype_ == 'P') return true;
        if (inner_) {
            return (max_.x >= ipnt.x) && (max_.y >= ipnt.y)
                && (min_.x <= ipnt.x) && (min_.y <= ipnt.y);
        } else {
            return !((max_.x >= ipnt.x) && (max_.y >= ipnt.y)
                  && (min_.x <= ipnt.x) && (min_.y <= ipnt.y));
        }
    }

    void read(ifstream& fin){
        max_.read(fin);
        min_.read(fin);
        fin.read((char*) &inner_,  sizeof inner_);
        fin.read((char*) &BCtype_, sizeof BCtype_);
    }
    void write(ofstream& fout){
        max_.write(fout);
        min_.write(fout);
        fout.write((char*) &inner_,  sizeof inner_);
        fout.write((char*) &BCtype_, sizeof BCtype_);
    }
};

class morphism {
protected:
    const oboxZ*  Regq_;
public:
    morphism(const oboxZ& Reg) : Regq_(&Reg) {}
    morphism() {}
    ~morphism() {}
    void tuned(const oboxZ& Reg) {
        Regq_ = &Reg;
    }
    const oboxZ& Reg() const { return *Regq_; }
};

class gradient : public morphism {
public:
    sheafV<double> operator()(const sheaf<QsmpII, double>& f);
};

class divergence : public morphism {
public:
   sheaf<QsmpII, double> operator()(const sheafV<double>& fV); 
};

class maximum : public morphism {
public:
   sheaf<QsmpII, double> operator()(const sheaf<QsmpII, double>& f,
                                    const sheaf<QsmpII, double>& g);
   sheafV<double> operator()(const sheafV<double>& f,
                             const sheafV<double>& g);
   sheaf<QsmpII, int> operator()(const sheaf<QsmpII, int>& f,
                                 const sheaf<QsmpII, int>& g);
   sheafV<int> operator()(const sheafV<int>& f, const sheafV<int>& g);
};

class minimum : public morphism {
public:
   sheaf<QsmpII, double> operator()(const sheaf<QsmpII, double>& f,
                                    const sheaf<QsmpII, double>& g);
   sheafV<double> operator()(const sheafV<double>& f,
                             const sheafV<double>& g);
   sheaf<QsmpII, int> operator()(const sheaf<QsmpII, int>& f,
                                 const sheaf<QsmpII, int>& g);
   sheafV<int> operator()(const sheafV<int>& f, const sheafV<int>& g);
};

class pairing : public morphism {
    int ndecomps_;
public:
    pairing() : morphism(), ndecomps_(1) { }
    ~pairing() { }
    double operator()(const sheaf<QsmpII, double>& f, 
                      const sheaf<QsmpII, double>& g);
    double predecomposed(const sheaf<QsmpII, double>& f, 
                         const sheaf<QsmpII, double>& g);
    void ndecomps(const int& ndecomps0) { ndecomps_ = ndecomps0; }
    double decomposed(const sheaf<QsmpII, double>& f, 
                      const sheaf<QsmpII, double>& g);
};

class maxabsS : public morphism {
public:
    double operator()(const sheaf<QsmpII, double>& f);
};

class convert : public morphism {
public:
    convert() {}
    ~convert() {}
    sheaf<QsmpZ, double> operator()(const sheaf<QsmpII, int>& f);
    sheaf<QsmpZ, double> operator()(const sheaf<QsmpII, double>& f);
    sheaf<QsmpZ, vectR2> operator()(const sheafV<double>& fV);
};

class convertSV : public morphism {
public:
    convertSV() {}
    ~convertSV() {}
    sheafV<double>        operator()(const sheaf<QsmpII, double>& f);
    sheaf<QsmpII, double> operator()(const sheafV<double>& fV);
    sheafV<double>        max(const sheaf<QsmpII, double>& f);

};

class inverseMatrixPCGM : public morphism {
public:
    inverseMatrixPCGM() {}
    ~inverseMatrixPCGM() {}
    sheaf<QsmpII, double> operator()(const sheafV<double>& fV);

};

extern gradient   Grad;
extern divergence Div;
extern pairing    Pairing;
extern maxabsS    MaxabsS;
extern convert    Convert;
extern convertSV  ConvertSV;
extern inverseMatrixPCGM invMatPCGM;
extern minimum    Min_p;
extern maximum    Max_p;

void   tuned(const oboxZ& obox);
void   tunedConvert(const oboxZ& obox, oboxZ& obconv);

#endif
