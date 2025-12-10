#!/bin/bash

#exec files
SERIAL=bin/sudoku_serial
PAR=bin/sudoku_parallel

#arrays
GRIDS=(Easy Medium Hard Extreme Nightmare)
THREADS=(1 2 4 8)

#dst file + directory
OUT="results/measurements.csv"
mkdir -p results

#csv header
echo "Puzzle,Mode,Threads,Time" > $OUT

#terminal header
printf "\n%-10s | %-12s | %-7s | %-10s\n" "Puzzle" "Mode" "Threads" "Time"
echo "-----------------------------------------------"

for g in "${GRIDS[@]}"; do
    
    #runs the serial exec for the mentioned puzzle
    #extracts the lines with TIME in them
    #extracts and stores in T from TIME only the numeric part
    #T e suprascrisa la fiecare iteratie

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