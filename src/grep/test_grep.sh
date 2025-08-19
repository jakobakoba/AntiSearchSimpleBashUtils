#!/bin/bash

echo "Running grep tests..."

TEST_FILES=("testgrep1.txt" "testgrep2.txt")
ERRORS=0

run_test() {
    local flags="$1"
    local pattern="$2"
    local file="$3"
    
    echo "Testing $flags '$pattern' $file"
    
    if ! diff <(./s21_grep $flags "$pattern" "$file") <(grep $flags "$pattern" "$file"); then
        echo "[FAIL] $flags '$pattern' $file"
        ((ERRORS++))
    fi
}

for flag in "-e" "-i" "-v" "-c" "-l" "-n"; do
    for file in "${TEST_FILES[@]}"; do
        run_test "$flag" "test" "$file"
        run_test "$flag" "hello" "$file"
        run_test "$flag" "^[A-Z]" "$file" 
        run_test "$flag" "end$" "$file"   
    done
done

if [ $ERRORS -eq 0 ]; then
    echo "ALL TESTS PASSED"
    exit 0
else
    echo "$ERRORS TESTS FAILED"
    exit 1
fi