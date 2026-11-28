include ../../Makehead

HDR  = growleaf.h 
SRC  = growleaf.cpp 
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../square/square/ -I../../basictools/definition/  \
      -I../Leaf/ -I../SucusField/ -I../SucusSource/  \


libgrowleaf.a : $(OBJ) 
	$(AR) $@  $(OBJ)


growleaf.o    : growleaf.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core* *tmp* .*swp

# For printing:  make pdf  ->  GrowLeaf.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

GrowLeaf.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > GrowLeaf.src

pdf: GrowLeaf.src
	a2ps -o GrowLeaf.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 GrowLeaf.src
	ps2pdf -sPAPERSIZE=a3 GrowLeaf.ps GrowLeaf_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	GrowLeaf_A3.pdf GrowLeaf.pdf
	rm -f GrowLeaf_A3.pdf

pdfclean:
	rm -f GrowLeaf.src GrowLeaf.ps GrowLeaf.pdf GrowLeaf_A3.pdf
