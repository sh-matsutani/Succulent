include ../../../Makehead

HDR  = dft.h 
SRC  = dft.cpp
OBJ  = $(SRC:.cpp=.o)

INC+=-I../../definition


all: libbasicutils.a 


libbasicutils.a: $(OBJ)
	$(AR) $@ $(OBJ)

clean: pdfclean
	rm -f *.po *.o *.a core* *tmp*

distclean: pdfclean
	rm -f *.po *.o *.a core* *tmp*

# For printing:  make pdf  ->  basicutils.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

basicutils.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > basicutils.src

pdf: basicutils.src
	a2ps -o basicutils.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 basicutils.src
	ps2pdf -sPAPERSIZE=a3 basicutils.ps basicutils_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	basicutils_A3.pdf basicutils.pdf
	rm -f basicutils_A3.pdf

pdfclean:
	rm -f basicutils.src basicutils.ps basicutils.pdf basicutils_A3.pdf
