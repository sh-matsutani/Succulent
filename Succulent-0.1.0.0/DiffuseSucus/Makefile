include ../../Makehead

HDR  = diffusesucus.h 
SRC  = diffusesucus.cpp 
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../square/square/ -I../../basictools/definition/  \
      -I../Leaf/ -I../SucusField/ -I../SucusSource/  \


libdiffusesucus.a : $(OBJ) 
	$(AR) $@  $(OBJ)


diffusesucus.o    : diffusesucus.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core* *tmp* .*swp

# For printing:  make pdf  ->  DiffuseSucus.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

DiffuseSucus.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > DiffuseSucus.src

pdf: DiffuseSucus.src
	a2ps -o DiffuseSucus.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 DiffuseSucus.src
	ps2pdf -sPAPERSIZE=a3 DiffuseSucus.ps DiffuseSucus_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	DiffuseSucus_A3.pdf DiffuseSucus.pdf
	rm -f DiffuseSucus_A3.pdf

pdfclean:
	rm -f DiffuseSucus.src DiffuseSucus.ps DiffuseSucus.pdf DiffuseSucus_A3.pdf
