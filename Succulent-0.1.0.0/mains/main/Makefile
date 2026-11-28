include ../../../Makehead
include Makehead

SRC  = main.cpp\



POBJ = $(SRC:.cpp=.po)
OBJ  = $(SRC:.cpp=.o)


Sucus.exe : $(OBJ)
	g++ -o Sucus.exe main.o $(INC) $(LIN)

clean: pdfclean
	rm -f *.o *.po *.a core* *exe

distclean: pdfclean
	rm -f *.o *.po *.a core* *exe *tmp* lib*

# For printing:  make pdf  ->  main.pdf  (headers first, then sources;
# each file on a new page; 80 characters fit the width of A4;
# a2ps makes A3 and ps2pdf reduces it to A4 for narrower margins)
PRTOOLS = ../../../srctools
PRTFILE = $(wildcard *.h) $(wildcard *.cpp) $(wildcard *.c)

main.src: $(PRTFILE)
	sh $(PRTOOLS)/connect.sh $(PRTFILE) > main.src

pdf: main.src
	a2ps -o main.ps --portrait --no-header --borders=no \
	--columns=1 --chars-per-line=80 --highlight-level=none \
	--footer='- %s. -' \
	--medium=A3 --encoding=latin1 main.src
	ps2pdf -sPAPERSIZE=a3 main.ps main_A3.pdf
	ps2pdf -sPAPERSIZE=a4 -dFIXEDMEDIA -dPDFFitPage \
	main_A3.pdf main.pdf
	rm -f main_A3.pdf

pdfclean:
	rm -f main.src main.ps main.pdf main_A3.pdf
