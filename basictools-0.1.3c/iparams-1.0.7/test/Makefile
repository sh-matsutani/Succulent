#include ../Makehead
include ../../../Makehead

INC = -I../src
LIB = -L../src -liparams

HDR = input_params.h 
SRC = 
OBJ = $(SRC:.c=.o)

all: main 

main: $(OBJ) main.o
	$(CC) $(OPT) -static -o $@ main.o $(LIB) $(OBJ)

main.o: input_params.h ../src/libiparams.a ../src/iparams.h

all.ps:      all.src

clean:
	rm -f  main *.o  *.exe
	rm -f  core main.dat
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man

distclean:
	rm -f  main *.o
	rm -f  core
	rm -f  *.src *.ps *.ps~
	rm -rf html latex man
	rm -rf main *tmp* *dat

all.src: $(TPL) $(HDR) $(SRC) main.c
	connect.sh $(TPL) $(HDR) $(SRC) main.c | pager > all.src
