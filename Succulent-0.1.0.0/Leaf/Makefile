include ../../Makehead

HDR  = leaf.h 
SRC  = leaf.cpp 
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../square/square/ -I../../basictools/definition/ 


libleaf.a : $(OBJ) 
	$(AR) $@  $(OBJ)


leaf.o     : leaf.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core* *tmp* .*swp

# For printing:  make pdf  ->  Leaf.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

Leaf.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > Leaf.src

pdf: Leaf.src
	a2ps -o Leaf.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 Leaf.src
	ps2pdf -sPAPERSIZE=a3 Leaf.ps Leaf_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	Leaf_A3.pdf Leaf.pdf
	rm -f Leaf_A3.pdf

pdfclean:
	rm -f Leaf.src Leaf.ps Leaf.pdf Leaf_A3.pdf
