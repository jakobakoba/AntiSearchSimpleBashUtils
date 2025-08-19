#!/bin/bash

FLAGS=(
    "-b" "--number-nonblank" 
    "-e" "-E" 
    "-n" "--number" 
    "-s" "--squeeze-blank" 
    "-t" "-T"
)

FILES=("test1.txt" "test2.txt" "test3.txt")

for flag in "${FLAGS[@]}"; do
    for file in "${FILES[@]}"; do
        echo "Testing $flag $file"
        diff <(./s21_cat $flag "$file") <(cat $flag "$file")
        if [ $? -ne 0 ]; then
            echo "FAIL: $flag $file"
            exit 1
        fi
    done
done

echo "All tests passed!"