include ../../Makehead

HDR  = sucussource.h 
SRC  = sucussource.cpp 
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../square/square/ -I../../basictools/definition/ 


libsucussource.a : $(OBJ) 
	$(AR) $@  $(OBJ)


sucussource.o    : sucussource.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core* *tmp* .*swp

# For printing:  make pdf  ->  SucusSource.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

SucusSource.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > SucusSource.src

pdf: SucusSource.src
	a2ps -o SucusSource.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 SucusSource.src
	ps2pdf -sPAPERSIZE=a3 SucusSource.ps SucusSource_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	SucusSource_A3.pdf SucusSource.pdf
	rm -f SucusSource_A3.pdf

pdfclean:
	rm -f SucusSource.src SucusSource.ps SucusSource.pdf SucusSource_A3.pdf
