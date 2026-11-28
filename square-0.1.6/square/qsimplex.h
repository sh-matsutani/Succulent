#ifndef qsimplex_included
#define qsimplex_included

class isequence {
   public: 
    int       i;
    isequence(){ }
    isequence(const int& j) : i(j) {}
    isequence(const isequence& iS) : i(iS.i) {}
    ~isequence(){ }
    const int& operator()() const { return i; }
          int& operator()()       { return i; }
    void operator=(const int& j) { i = j; }
    void operator=(const isequence& iS) { i = iS.i; }
    void operator++() { i++; }  
    //isequence operator++() { /// NG! 
    //    isequence temp = *this;
    //    i++;
    //    return temp;
    //}
    isequence operator++(int notused) { 
        isequence temp = *this;
        i++;
        return temp;
    }
    bool operator!=(const isequence& iS) const { return (i != iS.i); }
    bool operator==(const isequence& iS) const { return (i == iS.i); }
    bool operator<=(const isequence& iS) const { return (i <= iS.i); }
    bool operator>=(const isequence& iS) const { return (i >= iS.i); }
    bool operator<( const isequence& iS)  const { return (i < iS.i);  }
    bool operator>( const isequence& iS)  const { return (i > iS.i);  }
};

class isequenceZero : public isequence {
   public:
    isequenceZero(){ }
    isequenceZero(const isequenceZero& iS) : isequence(iS) {}
    isequenceZero(const int& j) : isequence(j) {}
};
class isequenceIx   : public isequence {
   public:
    isequenceIx(){ }
    isequenceIx(const isequenceIx& iS) : isequence(iS) {}
    isequenceIx(const int& j) : isequence(j) {}
};
class isequenceIy   : public isequence {
   public:
    isequenceIy(){ }
    isequenceIy(const isequenceIy& iS) : isequence(iS) {}
    isequenceIy(const int& j) : isequence(j) {}
};

class isequenceII  : public isequence {
   public:
    isequenceII(){ }
    isequenceII(const isequenceII& iS) : isequence(iS) {}
    isequenceII(const int& j) : isequence(j) {}
};

class qsimplex {
 protected:
    vectZ2    Ssize_;
    vectR2    Smin_;
    vectR2    Smax_;
    vectR2    dB_;
    int       npoints_;
    int       nXs_;
    int       nXYs_;

 public:
    qsimplex() {}
    ~qsimplex(){}
    qsimplex(const vectZ2& Ssize,
             const vectR2& Smax,
             const vectR2& Smin,
             const vectR2& dB);
    void  setby(const vectZ2& Ssize, 
                const vectR2& Smax,
                const vectR2& Smin,
                const vectR2& dB);
    vectZ2   ipos(const isequence& ipnt)     const;
    vectR2   dpos(const isequence& ipnt)     const;
    isequence iserial(const vectZ2& ivct)    const;
    isequence iserial(int ix, int iy) const;
    void print() const;
    void print(ofstream& fout) const;
    void read(ifstream& fin);
    void write(ofstream& fout) const;

    const vectZ2& Ssize()   const { return Ssize_;   }
    const vectR2& dS()      const { return dB_;      }
    const vectR2& dB()      const { return dB_;      }
    const vectR2& Smin()    const { return Smin_;    }
    const vectR2& Smax()    const { return Smax_;    }
    const int      npoints() const { return npoints_; }
    isequence      begin()   const { return 0;        }
    isequence      end()     const { return npoints_; }
};

class qsimplexZero : public qsimplex {
 public:
    qsimplexZero() : qsimplex() {}
    ~qsimplexZero(){}
    void print() const;
    void print(ofstream& fout) const;
    vectZ2   ipos(const isequenceZero& ipnt)     const;
    vectR2   dpos(const isequenceZero& ipnt)     const;
    isequenceZero iserial(const vectZ2& ivct)    const;
    isequenceZero iserial(int ix, int iy) const;
    isequenceZero begin()   const { return 0;        }
    isequenceZero end()     const { return npoints_; }
};

class qsimplexIx : public qsimplex {
 public:
    qsimplexIx() : qsimplex() {}
    ~qsimplexIx(){}
    void print() const;
    void print(ofstream& fout) const;
    vectZ2   ipos(const isequenceIx& ipnt)     const;
    vectR2   dpos(const isequenceIx& ipnt)     const;
    isequenceIx iserial(const vectZ2& ivct)    const;
    isequenceIx iserial(int ix, int iy) const;
///    isequenceIx begin()   const { return 1;        }
    isequenceIx begin()   const { return 0;        }
    isequenceIx end()     const { return npoints_; }
};

class qsimplexIy : public qsimplex {
 public:
    qsimplexIy() : qsimplex() {}
    ~qsimplexIy(){}
    void print() const;
    void print(ofstream& fout) const;
    vectZ2   ipos(const isequenceIy& ipnt)     const;
    vectR2   dpos(const isequenceIy& ipnt)     const;
    isequenceIy iserial(const vectZ2& ivct)    const;
    isequenceIy iserial(int ix, int iy) const;
//    isequenceIy begin()   const { return nXs_;     }
    isequenceIy begin()   const { return 0;     }
    isequenceIy end()     const { return npoints_; }
};



class qsimplexII : public qsimplex {
 public:
    qsimplexII() : qsimplex() {}
    ~qsimplexII(){}
    void print() const;
    void print(ofstream& fout) const;
    vectZ2   ipos(const isequenceII& ipnt)     const;
    vectZ2   ipos(const vectR2&      dpos)     const;
    vectR2   dpos(const isequenceII& ipnt)     const;
    isequenceII iserial(const vectZ2& ivct)    const;
    isequenceII iserial(int ix, int iy) const;
    isequenceII begin()   const { return 0;        }
    isequenceII end()     const { return npoints_; }
};


typedef qsimplexZero  QsmpZ;
typedef qsimplexIx    QsmpIx;
typedef qsimplexIy    QsmpIy;
typedef qsimplexII    QsmpII;
typedef isequenceZero iSqZ;
typedef isequenceIx   iSqIx;
typedef isequenceIy   iSqIy;
typedef isequenceII   iSqII;

#endif
