include ../../Makehead
include Makehead

SRC  = imgdata.cpp\
       digdata.cpp\
       tobmp.cpp 
HDR  = imgdata.h \
       tobmp.h

POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

all : libsquareadd.a


libsquareadd.a : $(OBJ)
	$(AR) $@  $(OBJ)

imgdata.o  : imgdata.h 
tobmp.o    : imgdata.h tobmp.h 

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core*

# For printing:  make pdf  ->  squareadd.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

squareadd.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > squareadd.src

pdf: squareadd.src
	a2ps -o squareadd.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 squareadd.src
	ps2pdf -sPAPERSIZE=a3 squareadd.ps squareadd_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	squareadd_A3.pdf squareadd.pdf
	rm -f squareadd_A3.pdf

pdfclean:
	rm -f squareadd.src squareadd.ps squareadd.pdf squareadd_A3.pdf
