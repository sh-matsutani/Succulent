include ../../Makehead

HDR  = sucusfield.h 
SRC  = sucusfield.cpp 
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../square/square/ -I../../basictools/definition/ 


libsucusfield.a : $(OBJ) 
	$(AR) $@  $(OBJ)


sucusfield.o    : sucusfield.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core* *tmp* .*swp

# For printing:  make pdf  ->  SucusField.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

SucusField.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > SucusField.src

pdf: SucusField.src
	a2ps -o SucusField.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 SucusField.src
	ps2pdf -sPAPERSIZE=a3 SucusField.ps SucusField_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	SucusField_A3.pdf SucusField.pdf
	rm -f SucusField_A3.pdf

pdfclean:
	rm -f SucusField.src SucusField.ps SucusField.pdf SucusField_A3.pdf
