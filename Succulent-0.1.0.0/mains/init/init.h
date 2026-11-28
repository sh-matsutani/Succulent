#ifndef init_included
#define init_included

namespace  Succulent{
    class setSquare {
     public:
       setSquare() {}
       ~setSquare() {}
        void operator()(square& Sq, const inputdata::mesh& IMesh); 
    };
    class setGrowLeaf {
     public:
        setGrowLeaf() {}
        ~setGrowLeaf() {}
        void operator()(      growleaf&         GLf,
                        const square&           Sq,
                        const inputdata::Leaf&  ILf);
    };
    class setDiffuse {
     public:
        setDiffuse() {}
        ~setDiffuse() {}
        void operator()(      diffusesucus&       Diff,
                        const square&             Sq,
                        const inputdata::Diffuse& IDF);
    };
    class setProgress {
     public:
        setProgress() {}
        ~setProgress() {}
        void operator()(progresssucus&              Prog,
                        const inputdata::Progress&  IProg);
    };
    class setDisplay {
     public:
        setDisplay() {}
        ~setDisplay() {}
        void operator()(dispparameter&            Dpara,
                        outpsucculent&            OutS,
                        const inputdata::Output&  IO);
    };

    class  init {
      public:
        init()  {}
        ~init() {}
        void operator()(square& Sq, const inputdata::mesh& IMesh) {
            setSquare   setSq;
            setSq(Sq, IMesh);
        } 
        void operator()(      growleaf&         GLf,
                        const square&           Sq,
                        const inputdata::Leaf&  IL) {
            setGrowLeaf  setGL;
            setGL(GLf, Sq, IL);
        }
        void operator()(      diffusesucus&        Diff,
                        const square&              Sq,
                        const inputdata::Diffuse&  IDF) {
            setDiffuse  setDF;
            setDF(Diff, Sq, IDF);
        }
        void operator()(progresssucus&              Prog,
                        const inputdata::Progress&  IProg) {
            setProgress  setProg;
            setProg(Prog, IProg);
        }
        void operator()(dispparameter&            Dpara,
                        outpsucculent&            OutS,
                        const inputdata::Output&  IO) {
            setDisplay setD;
            setD(Dpara, OutS, IO);
        }
    };
}

#endif
