CC=/opt/homebrew/bin/gcc-15
# /opt/homebrew/bin/gcc-15 -O2 -std=c11 -fopenmp src/sudoku_serial.c src/utils.c -o bin/sudoku_serial
CFLAGS=-O2 -std=c11
OMP=-fopenmp

SRC=src
BIN=bin

all: serial parallel

serial: $(SRC)/sudoku_serial.c $(SRC)/utils.c
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $^ -o $(BIN)/sudoku_serial

parallel: $(SRC)/sudoku_parallel.c $(SRC)/utils.c
	mkdir -p $(BIN)
	$(CC) $(CFLAGS) $(OMP) $^ -o $(BIN)/sudoku_parallel

clean:
	rm -rf $(BIN) results