#ifndef sheaf_included
#define sheaf_included

template<class Qsimplex, class Value> class sheaf {
    Value*            oq_;
    const square*  Sq_;
    const Qsimplex*    Spq_;
    int               ndata_;

public:
    sheaf(const square& S);
    sheaf(const sheaf<Qsimplex, Value>& f);
    sheaf(){}
    ~sheaf() {
        SAFE_DELETE_ARRAY(oq_);
     }
    const square& S() const { return *Sq_; }
    void setby(const square& S);
    const Qsimplex&   Spq() const { return *Spq_; }
    void setby(const sheaf<Qsimplex, Value>& f);

          Value& operator()(const isequence& i);
    const Value& operator()(const isequence& i) const;
          Value& operator()(const int& ix, const int& iy);
    const Value& operator()(const int& ix, const int& iy) const;
          Value& operator()(const vectZ2& ivec);
    const Value& operator()(const vectZ2& ivec) const;
          Value  operator()(const vectR2& pnt) const; //for only SpZ-type
          Value  operator()
              (const double& dx, const double& dy) const;
    const isequence begin() const { return Spq_->begin(); }
    const isequence end()   const { return Spq_->end(); };
    void operator= (const sheaf<Qsimplex, Value>& f);
    void operator+=(const sheaf<Qsimplex, Value>& f);
    void operator-=(const sheaf<Qsimplex, Value>& f);
    void operator-=(const Value& c);
    void operator+=(const Value& c);

    sheaf<Qsimplex, Value> operator-();
    sheaf<Qsimplex, Value> operator*(const Value& a) const;
    sheaf<Qsimplex, Value> operator*(const sheaf<Qsimplex, Value>& f) const;
    sheaf<Qsimplex, Value> multiS(const sheaf<Qsimplex, Value>& f);
    sheaf<Qsimplex, Value> operator+(const sheaf<Qsimplex, Value>& f);
    sheaf<Qsimplex, Value> operator-(const sheaf<Qsimplex, Value>& f);
    void write(ofstream& fout) const;
    bool read( ifstream& fin);
    friend sheaf<Qsimplex, Value> operator*(const Value& a, 
                                            const sheaf<Qsimplex, Value>& b);

private:
    void valinit();
    void eachvalinit(int*    iq) { *iq = 0; }
    void eachvalinit(double* dq) { *dq = 0.0; }
    void eachvalinit(vectR2* vq) { vq->x = 0.0; vq->y = 0.0; }
};

template<class Qsmplex, class Value> 
    sheaf<Qsmplex, Value> operator*(const Value& a,
                                    const sheaf<Qsmplex, Value>& b) {
    sheaf<Qsmplex, Value> rtnsf(b.S());
    for(isequence iq = b.begin(); iq != b.end(); ++iq ) {
        rtnsf(iq) = a * b(iq);
    }
    return rtnsf;
}

#endif
