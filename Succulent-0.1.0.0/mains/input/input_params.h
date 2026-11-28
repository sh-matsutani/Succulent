#ifndef input_params_included
#define input_params_included

namespace  Succulent  {
namespace  inputdata  {
    class openfile : public jparams {
    public:
        openfile(const string& file, const bool& debug) 
           : jparams( file, debug ){}
        void setby(const string& file, const bool& debug) { 
            jparams::setby(file, debug);
        }
    };
    class params {
        bool       Debug_;
        openfile  *File_;
        mesh      *Mesh_;
        Leaf      *Lf_;
        Diffuse   *Dff_;
        Progress  *Prg_;
        Output    *Out_;
    public:
        params()  {}
        params(string& file, const bool& debug = true ){
            Debug_ = debug;
            File_  = new openfile(file, debug);
            Mesh_  = new mesh(   file, File_->cont(), debug);
            Lf_    = new Leaf(file, File_->cont(), debug);
            Dff_   = new Diffuse(file, File_->cont(), debug);
            Prg_   = new Progress(file, File_->cont(), debug);
            Out_   = new Output(file, File_->cont(), debug);
        }
        ~params(){
            delete File_;
            delete Mesh_;
            delete Lf_;
            delete Dff_;
            delete Prg_;
            delete Out_;
        }
        // The file is read silently; then Debug in class Mesh
        // (default: true) decides whether the input is echoed.
        void setby(const string& file) {
            File_ = new openfile( file, false );
            Mesh_ = new mesh(     file, File_->cont(), false);
            Mesh_->readDebug();
            Debug_ = Mesh_->Debug();
            if (Debug_) {
                cout << "///// input file: " << file << " /////" << endl;
                cout << File_->cont().text() << endl;
                cout << "///// end of the input file /////" << endl;
            }
            Mesh_->setby(file, File_->cont(), Debug_);
            Lf_   = new Leaf(     file, File_->cont(), Debug_);
            Dff_  = new Diffuse(  file, File_->cont(), Debug_);
            Prg_  = new Progress( file, File_->cont(), Debug_);
            Out_  = new Output(   file, File_->cont(), Debug_);
        }
        void set() {
            Mesh_->set(Debug_);
            Lf_->set(Debug_);
            Dff_->set(Debug_);
            Prg_->set(Debug_);
            Out_->set(Debug_);
        }
        const bool&         Debug() const { return Debug_; }
        const mesh&         Mesh()  const { return *Mesh_; }
        const Leaf&         Lf()    const { return *Lf_; }
        const Diffuse&      Dff()   const { return *Dff_; }
        const Progress&     Prg()   const { return *Prg_; }
        const Output&       Out()   const { return *Out_; }
        void print() const {
            Mesh_->print();
            Lf_->print();
            Dff_->print();
            Prg_->print();
            Out_->print();
        }
    };
}
}
#endif
