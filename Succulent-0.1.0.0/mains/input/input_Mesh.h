#ifndef input_Mesh_included
#define input_Mesh_included

namespace  Succulent{
namespace  inputdata {
    class mesh : public jparams {
        double         xmax_;
        double         xmin_;
        double         ymax_;
        double         ymin_;
        int            nx_;
        int            ny_;
        bool           Debug_;
    public:
        mesh() : jparams() {}
        mesh(const string& file, const bool& debug) : 
             jparams(file, debug) {}
        mesh(const string& file, const content& cont, 
             const bool& debug = true) : 
             jparams(file, cont, debug) {}
        mesh(const mesh& Mesh);
        ~mesh() {} 
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
        void setby(const string& file, const content& cont, const bool& debug){ 
            jparams::setby(file, cont, debug);
        }
        void set(const bool& debug);
        void set(const string& scopename, const bool& debug);
        void readDebug();
        const bool&   Debug() const { return Debug_; }
        const double& xmax()  const { return xmax_; }
        const double& xmin()  const { return xmin_; }
        const double& ymax()  const { return ymax_; }
        const double& ymin()  const { return ymin_; }
        const int&    nx()    const { return nx_; }
        const int&    ny()    const { return ny_; }
        void operator=(const mesh& Mesh);
        void print() const;
    };
}
}
#endif
