include ../../Makehead

SRC  = \
       morphism.cpp\
       sheafv.cpp \
       sheaf.cpp \
       square.cpp \
       qsimplex.cpp \
       polygon.cpp\
       vectII.cpp \
       cmplex.cpp\

HDR  = polygon.h\
       cmplex.h \
       vectII.h \
       qsimplex.h \
       square_def.h \
       square.h \
       sheaf.h \
       sheafv.h \
       morphism.h

POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

all : libsquare.a


libsquare.a : $(OBJ) sheafII.o
	$(AR) $@  $(OBJ)
	ar cr libsheafII.a sheafII.o


simplex.o  : vectII.h qsimplex.h 
square.o   : vectII.h qsimplex.h square_def.h square.h
sheaf.o    : vectII.h qsimplex.h square_def.h square.h sheaf.h
morphism.o : vectII.h qsimplex.h square_def.h square.h sheaf.h \
              sheafv.h morphism.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core*

# For printing:  make pdf  ->  square.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

square.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > square.src

pdf: square.src
	a2ps -o square.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 square.src
	ps2pdf -sPAPERSIZE=a3 square.ps square_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	square_A3.pdf square.pdf
	rm -f square_A3.pdf

pdfclean:
	rm -f square.src square.ps square.pdf square_A3.pdf
