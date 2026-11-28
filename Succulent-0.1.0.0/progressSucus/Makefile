include ../../Makehead

HDR  = progresssucus.h 
SRC  = progresssucus.cpp
POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)

INC = -I../../square/square  \
      -I../../basictools/definition/  \


libprogresssucus.a : $(OBJ) 
	$(AR) $@  $(OBJ)


progresssucus.o  : progresssucus.h

clean: pdfclean
	rm -f *.o *.po *.a core*

distclean: pdfclean
	rm -f *.o *.po *.a core* *tmp*

# For printing:  make pdf  ->  progressSucus.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

progressSucus.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > progressSucus.src

pdf: progressSucus.src
	a2ps -o progressSucus.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 progressSucus.src
	ps2pdf -sPAPERSIZE=a3 progressSucus.ps progressSucus_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	progressSucus_A3.pdf progressSucus.pdf
	rm -f progressSucus_A3.pdf

pdfclean:
	rm -f progressSucus.src progressSucus.ps progressSucus.pdf progressSucus_A3.pdf
