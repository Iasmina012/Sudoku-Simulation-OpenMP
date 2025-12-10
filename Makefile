#compiler + options
# /opt/homebrew/bin/gcc-15 -O2 -std=c11 -fopenmp src/sudoku_serial.c src/utils.c -o bin/sudoku_serial
CC=/opt/homebrew/bin/gcc-15
CFLAGS=-O2 -std=c11
OMP=-fopenmp

#binary directories (src + dst)
SRC=src
BIN=bin

#targets
all: serial parallel

serial: $(SRC)/sudoku_serial.c $(SRC)/utils.c #target depends on prerequisite
	mkdir -p $(BIN)
#	creates bin directory
	$(CC) $(CFLAGS) $^ -o $(BIN)/sudoku_serial
#    compiles with pre     creates bin file

parallel: $(SRC)/sudoku_parallel.c $(SRC)/utils.c
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $(OMP) $^ -o $(BIN)/sudoku_parallel
#				 OpenMP support

clean:
	rm -rf $(BIN) results
#deletes bin and results directories