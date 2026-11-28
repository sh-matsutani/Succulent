#include ../Makehead
include ../../../Makehead

INC = -I../src -I../../definition
LIB = -L../src -lbasicutils

HDR = 
SRC = 
OBJ = $(SRC:.cpp=.o)

all: main 

main: $(OBJ) main.o
	$(CC) $(OPT) -static -o $@ main.o $(LIB) $(OBJ)

main.o: main.cpp ../src/libbasicutils.a ../src/dft.h

all.ps:      all.src

clean:
	rm -f  main.exe *.o  *.exe
	rm -f  core main.dat
	rm -f  core *csv
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man

distclean:
	rm -f  main.exe *.o
	rm -f  core *csv
	rm -f  core
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man
	rm -rf main *tmp* *dat

all.src: $(TPL) $(HDR) $(SRC) main.cpp
	connect.sh $(TPL) $(HDR) $(SRC) main.cpp | pager > all.src
