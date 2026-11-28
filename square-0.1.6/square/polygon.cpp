#include <iostream>
#include <fstream>
#include <strstream>
#include <complex>
#include <vector>
#include <stack>
#include <list>
#include <string>
#include <cassert>

using namespace std;

#include "square_def.h"
#include "cmplex.h"
#include "vectII.h"
#include "polygon.h"


polygon::polygon(const vector<vectR2>& v) {
    setby(v);
}


polygon::polygon(const polygon& poly) {
    setby(poly);
}

void polygon::operator=(const polygon& poly) {
    setby(poly);
}


void polygon::setby(const vector<vectR2>& v) {
    v_   = v;
    nvs_ = v_.size();
    u_.resize(nvs_);
    t_.resize(nvs_);
    n_.resize(nvs_);
    l_.resize(nvs_);
    s_.resize(nvs_);
    comp();
}

void polygon::resetby(const vector<vectR2>& v) {
    setby(v);
}

void polygon::setby(const polygon& poly) {
    v_   = poly.v_;
    u_   = poly.u_;
    t_   = poly.t_;
    n_   = poly.n_;
    l_   = poly.l_;
    s_   = poly.s_;
    nvs_ = poly.nvs_;
    c_   = poly.c_;
    max_ = poly.max_;
    min_ = poly.min_;
}

void polygon::write(ofstream& fout) const {
    fout.write((char*) &nvs_, sizeof nvs_);
    for (int i = 0; i < nvs_; i ++) {
       fout.write((char*) &v_[i].x, sizeof v_[i].x);
       fout.write((char*) &v_[i].y, sizeof v_[i].y);
    }
}

void polygon::read(ifstream& fin) {
    fin.read((char*) &nvs_, sizeof nvs_);
    all_resize(nvs_);
    for (int i = 0; i < nvs_; i ++) {
        fin.read((char*) &v_[i].x, sizeof v_[i].x);
        fin.read((char*) &v_[i].y, sizeof v_[i].y);
    }
    comp();
}

void polygon::all_resize(const int& nvs) {
    v_.resize(nvs);
    u_.resize(nvs);
    t_.resize(nvs);
    n_.resize(nvs);
    l_.resize(nvs);
    s_.resize(nvs);
}

void polygon::print() const {
    cout << " nvs = " << nvs_ << endl;
    for (int i = 0; i < nvs_; i ++) {
        cout << " v[" << i << "]: " << v_[i].x << ", " << v_[i].y << endl;
    }
}

void polygon::print(ofstream& fout) const {
    fout << " nvs = " << nvs_ << endl;
    for (int i = 0; i < nvs_; i ++) {
        fout << " v[" << i << "]: " << v_[i].x << ", " << v_[i].y << endl;
    }
}

void polygon::print_all() const {
    cout << " nvs = " << nvs_ << endl;
    for (int i = 0; i < nvs_; i ++) {
        cout << " v[" << i << "]: " << v_[i].x << ", " << v_[i].y << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        cout << " n[" << i << "]: " << n_[i].x << ", " << n_[i].y << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        cout << " t[" << i << "]: " << t_[i].x << ", " << t_[i].y << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        cout << " l[" << i << "]: " << l_[i] << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        cout << " s[" << i << "]: " << s_[i] << endl;
    }
    cout << " c   = " << c_.x << ", " << c_.y << endl;
}

void polygon::print_all(ofstream& fout) const {
    fout << " nvs = " << nvs_ << endl;
    for (int i = 0; i < nvs_; i ++) {
        fout << " v[" << i << "]: " << v_[i].x << ", " << v_[i].y << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        fout << " n[" << i << "]: " << n_[i].x << ", " << n_[i].y << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        fout << " t[" << i << "]: " << t_[i].x << ", " << t_[i].y << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        fout << " l[" << i << "]: " << l_[i] << endl;
    }
    for (int i = 0; i < nvs_; i ++) {
        fout << " s[" << i << "]: " << s_[i] << endl;
    }
    fout << " c   = " << c_.x << ", " << c_.y << endl;
}

vectR2 polygon::n(const vectR2& v) const {
    return vectR2(v.y, -v.x);
}

void polygon::comp() {
    u_comp(); 
    t_comp(); 
    n_comp(t_); 
    l_comp(); 
    s_comp(l_); 
    c_comp(v_); 
    n_normalized(); 
    maxmin_comp();
}

void polygon::maxmin_comp() {
    max_ = v_[0];
    min_ = v_[0];
    for (int i = 1; i < nvs_; i ++) {
        if (max_.x < v_[i].x) max_.x = v_[i].x;
        if (max_.y < v_[i].y) max_.y = v_[i].y;
        if (min_.x > v_[i].x) min_.x = v_[i].x;
        if (min_.y > v_[i].y) min_.y = v_[i].y;
    }
}

//-------------Odd-even method:
// If the number of sides intersecting the half-line 
// from the point in the +x direction is odd, it is on the inside.
bool polygon::isin(const vectR2& pnt) const {

    bool in = false;
    for (int i = 0, j = nvs_ - 1; i < nvs_; j = i++) {
        const vectR2& a = v_[i];
        const vectR2& b = v_[j];
        if (((a.y > pnt.y) != (b.y > pnt.y)) &&
            (pnt.x < (b.x - a.x) * (pnt.y - a.y) / (b.y - a.y) + a.x))
            in = !in;
    }
    return in;
}


bool polygon::isin_convex(const vectR2& pnt) const {
    double e0 = Eprod(v_[0] - pnt, v_[nvs_ - 1] - pnt);
    double e1;
    for (int i = 0; i < nvs_ - 1; i ++) {
        double e1 = Eprod(v_[i + 1] - pnt, v_[i] - pnt);
	if (e0 * e1 < 0.0) return false;
    }
    return true;
}

void polygon::u_comp() {
    for (int i = 0; i < nvs_ - 1; i ++) {
        u_[i] = (v_[i + 1] + v_[i]) / 2.0;
    }
    u_[nvs_ - 1] = (v_[0] + v_[nvs_ - 1]) / 2.0;
}

void polygon::t_comp() {
    for (int i = 0; i < nvs_ - 1; i ++) {
        t_[i] = v_[i + 1] - v_[i];
    }
    t_[nvs_ - 1] = v_[0] - v_[nvs_ - 1];
    for (int i = 0; i < nvs_; i ++) {
        t_[i] = t_[i] / sqrt(Iprod(t_[i], t_[i]));
    }
}

void polygon::n_comp(const vector<vectR2>& t) {
    for (int i = 0; i < nvs_; i ++) {
        n_[i] = n(t[i]);
    }
}

void polygon::l_comp() {
    for (int i = 0; i < nvs_ - 1; i ++) {
        vectR2 v = v_[i + 1] - v_[i];
        l_[i] = sqrt(Iprod(v, v));
    }
    vectR2 v = v_[0] - v_[nvs_ - 1];
    l_[nvs_ - 1] = sqrt(Iprod(v, v));
}

void polygon::s_comp(const vector<double>& l) {
    double s = 0.0;
    for (int i = 0; i < nvs_; i ++) {
        s     += l_[i];
	s_[i]  = s;
    }
}

void polygon::c_comp(const vector<vectR2>& v) {
    c_ = vectR2(0.0, 0.0);
    for (int i = 0; i < nvs_; i ++) {
        c_ += v_[i];
    }
    c_ = c_ / (double)nvs_;
}

void polygon::n_normalized() {
    int nps = 0;
    int nms = 0;
    for (int i = 0; i < nvs_; i ++) {
	if (Iprod(n_[i], u_[i] - c_) > 0.0) nps ++;
        else                                nms ++;
    }
    if (nms > nps) 
        for (int i = 0; i < nvs_; i ++) n_[i] = -1.0 * n_[i];
}


void polygon::renumber(const int& i0) {
    vector<vectR2> v(nvs_);
    v = v_; 
    for (int i = 0, j = i0; i < nvs_; i ++, j ++) {
        int k = j % nvs_;
        v_[i] = v[k]; 
    }
    comp();
}

void polygon::reform(const int& nvs) {
    double ds = len() / nvs;
//  cout << "reform " << nvs << ", " << ds << endl;
    reform(nvs, ds);
}

void polygon::reform(const double& ds) {
    int nvs = len() / ds;
    reform(nvs, ds);
}

void polygon::reform(const int& nvs, const double& ds) {
    vector<vectR2> vnew(nvs);
    double s = 0.0;
    for (int i = 0; i < nvs; i ++) {
        vnew[i] = v(s);
        s   += ds;
        //cout << "reform " << s << ": v[" << i << "].x = " << vnew[i].x;
        //cout << ", " << vnew[i].y << endl;
    }
    nvs_ = nvs;
    all_resize(nvs);
    v_ = vnew;
    comp();
    //print_all();
    //exit(0);
}

double polygon::area() const {
    double area = 0.0;
    for (int i = 0; i < nvs_ - 1; i ++) {
        area += Eprod(v_[i + 1] - c_, v_[i] - c_);
    }
    area += Eprod(v_[0] - c_, v_[nvs_ - 1] - c_);
    area *= 0.5;
    if (area < 0.0) return - area;
    return area;
}

int polygon::nwind(const double& s) const {
    int n = s / len(); 
    if (len() == n * s) return n - 1;
    return n;
}
   
double polygon::modlen(const double& s) const {
    return s - nwind(s) * len(); 
}
 
int polygon::is(const double& s) const {
    if (nwind(s) == 0) {
       for (int iv = 0; iv < nvs_; iv ++){
           if (s < s_[iv]) return iv; 
       }
    } else {
       for (int iv = 0; iv < nvs_; iv ++){
           if (modlen(s) < s_[iv]) return iv; 
       }
    }
    return nvs_ - 1;
}
 
vectR2 polygon::v(const double& s) const {
    vectR2 v;
    int iv = is(s);
    double rm;
    double rp;
    if (iv == 0) {
        rm =  s / l_[0];
        rp = (s_[0] - s) / l_[0];
    } else {
        rm = (s      - s_[iv - 1]) / l_[iv];
        rp = (s_[iv] - s)          / l_[iv];
    }
    if (iv == nvs_ - 1) {
        v = rm * v_[0]      + rp * v_[nvs_ - 1]; 
    } else {
        v = rm * v_[iv + 1] + rp * v_[iv]; 
    }
    return v;
}

//--------------------
void polygon::deform(const vector<double>& w,
                     const double& eps, 
                     const double& ratio_min) {
    v_ = pos_deform(w, eps, ratio_min);
    comp();
}

void polygon::move(const vectR2& v) {
    for (int i = 0; i < nvs_; i ++) {
        v_[i] = v_[i] + v;
        u_[i] = u_[i] + v;
    }
    c_ = c_ + v;
    maxmin_comp();
}

void polygon::rotate(const double& theta) {
    for (int i = 0; i < nvs_; i ++) {
        v_[i] = rotate(theta, v_[i] - c_) + c_;
        u_[i] = rotate(theta, v_[i] - c_) + c_;
    }
    t_comp(); 
    n_comp(t_); 
    n_normalized(); 
    maxmin_comp();
}

vector<vectR2> polygon::pos_deform(const vector<double>& w,
                                   const double& eps, 
                                   const double& ratio_min) const {
    vector<vectR2> vnew(nvs_);
    if (w.size() != nvs_) {
        vnew.resize(0);
        return vnew;
    }
    vector<vectR2> unew(nvs_);

    for (int i = 0; i < nvs_; i ++) {
        unew[i] = u_[i] + w[i] * n_[i];
    }
    for (int i = 0; i < nvs_ - 1; i ++) {
        vnew[i] = new_v(unew[i+1], t_[i+1], unew[i], t_[i], eps, ratio_min);
    }
    vnew[nvs_ - 1] = new_v(unew[0], t_[0], unew[nvs_ - 1], t_[nvs_ - 1],
                           eps, ratio_min);
    return vnew;
} 

vectR2 polygon::new_v(const vectR2& up,  const vectR2& tp,
                      const vectR2& um,  const vectR2& tm,
                      const double& eps, const double& ratio_min) const {
    double det = determinant(tm.x, -tp.x, tm.y, -tp.y); 
    if (-eps < det  && det < eps) {
        return (up + um) / 2.0;
    }
    vectR2 s = solve(tm.x, -tp.x, tm.y, -tp.y, up - um, det); 

    double min = ratio_min * len() / nvs();

    if (-min > s.x || s.x > min) return (up + um) / 2.0;

    vectR2 v = um + s.x * tm;
    return v;
}

double polygon::determinant(const double& a11, const double& a12, 
                            const double& a21, const double& a22) const {
    return a11 * a22 - a12 * a21;
}

vectR2 polygon::solve(const double& a11, const double& a12, 
                      const double& a21, const double& a22, 
                      const vectR2& b,   const double& det) const {
    double x = (  a22 * b.x - a12 * b.y) / det;
    double y = (- a21 * b.x + a11 * b.y) / det;
    return vectR2(x, y);
};

vectR2 polygon::rotate(const double& theta, const vectR2& v) const {
    vectR2 vnew;
    vnew.x = cos(theta) * v.x - sin(theta) * v.y;
    vnew.y = sin(theta) * v.x + cos(theta) * v.y;
    return vnew;
} 
