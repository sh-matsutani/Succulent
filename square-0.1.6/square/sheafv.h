#ifndef sheafv_included
#define sheafv_included

template<class Value> class sheafV {
public:
    sheaf<QsmpIx, Value> x;
    sheaf<QsmpIy, Value> y;
    sheafV() {}
    ~sheafV() {}
    sheafV(const square& S) {
        setby(S);
    }
    void setby(const square& S) {
        x.setby(S);
        y.setby(S);
    }
    void write(ofstream& fout) const {
        x.write(fout);
        y.write(fout);
    }
    bool read( ifstream& fin) {
        if (x.read(fin) == false)
            return false;
        if (y.read(fin) == false)
            return false;
        return true;
    }
    sheafV operator*(const sheafV<Value>& fV) const {
        const square& S = fV.x.S();
        sheafV rtnfV(S);
        rtnfV.x = x * fV.x;
        rtnfV.y = y * fV.y;
        return rtnfV;
    }
    sheafV<Value> multiS(const sheafV<Value>& fV) {
        const square& S = fV.x.S();
        sheafV<Value> rtnfV(S);
        rtnfV.x = x.multiS(fV.x);
        rtnfV.y = y.multiS(fV.y);
        return rtnfV;
    }


    sheafV<Value> operator*(const Value& val) {
        const square& S = x.S();
        sheafV<Value> rtnfV(S);
        rtnfV.x = x * val;
        rtnfV.y = y * val;
        return rtnfV;
    }

    friend sheafV<Value> operator*(const double& val, 
                                   const sheafV<Value>& fV) {
        const square& S = fV.x.S();
        sheafV<Value> rtnfV(S);
        rtnfV.x = fV.x * val;
        rtnfV.y = fV.y * val;
        return rtnfV;
    }

/*    friend sheafV<Value> operator*(const sheafV<Value>& fV, 
                                   const sheafV<Value>& gV) {
        const square& S = fV.x.S();
        sheafV<Value> rtnfV(S);
        rtnfV.x = fV.x * gV.x;
        rtnfV.y = fV.y * gV.y;
        return rtnfV;
    }
*/
};

#endif
