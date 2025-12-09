#!/bin/bash

SERIAL=bin/sudoku_serial
PAR=bin/sudoku_parallel

GRIDS=(Easy Medium Hard Extreme Nightmare)
THREADS=(1 2 4 8)

OUT="results/measurements.csv"
mkdir -p results

#CSV header
echo "Puzzle,Mode,Threads,Time" > $OUT

#Terminal header
printf "\n%-10s | %-12s | %-7s | %-10s\n" "Puzzle" "Mode" "Threads" "Time"
echo "-----------------------------------------------"

for g in "${GRIDS[@]}"; do
    
    #Serial
    T=$($SERIAL grids/$g.txt | grep TIME | grep -o '[0-9]\+\.[0-9]\+')
    echo "$g,Serial,1,$T" >> $OUT
    printf "%-10s | %-12s | %-7s | %-10s\n" "$g" "Serial" 1 "$T"

    for t in "${THREADS[@]}"; do
        #OpenMP Tasks
        T=$($PAR grids/$g.txt 1 $t | grep TIME | grep -o '[0-9]\+\.[0-9]\+')
        echo "$g,Tasks,$t,$T" >> $OUT
        printf "%-10s | %-12s | %-7s | %-10s\n" "$g" "Tasks" "$t" "$T"

        #OpenMP Parallel-For
        T=$($PAR grids/$g.txt 2 $t | grep TIME | grep -o '[0-9]\+\.[0-9]\+')
        echo "$g,Parallel-For,$t,$T" >> $OUT
        printf "%-10s | %-12s | %-7s | %-10s\n" "$g" "Parallel-For" "$t" "$T"
    done
done

echo -e "\nDone! Results saved in $OUT\n"