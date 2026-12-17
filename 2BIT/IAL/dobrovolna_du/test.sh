#!/bin/bash

#Vytvorené pomocou Gemini AI s promptom:
# Vytvor testovací súbor test.sh a sadu .in a .out súborov na testovanie leetcode zadania číslo 560. 
# Program 560_unoptimalized.c a 560_optimalized.c na stdin zoberie číslo k a následne n čísel individuálne
# na novom riadku, ktoré bude brrať ako prvky nums. Pri kompilácií použi prepínač -DMAX_N=10000. 
# 

# Kompilácia (použijeme dostatočné MAX_N pre testy)
gcc -O2 -Wall -Wextra -DMAX_N=10000 560_unoptimalized.c -o 560_unoptimalized || exit 1
gcc -O2 -Wall -Wextra -DMAX_N=10000 -DHASH_SIZE=20011 560_optimalized.c -o 560_optimalized || exit 1

pass=0
fail=0

for infile in tests/*.in; do
    test_name=$(basename "$infile" .in)
    expected=$(cat "tests/${test_name}.out" | tr -d '[:space:]')

    res_naive=$(./560_unoptimalized < "$infile" | tr -d '[:space:]')
    res_opt=$(./560_optimalized < "$infile" | tr -d '[:space:]')

    if [ "$res_naive" == "$expected" ] && [ "$res_opt" == "$expected" ]; then
        echo "[PASS] $test_name (výsledok: $expected)"
        ((pass++))
    else
        echo "[FAIL] $test_name | očakávané: $expected | naive: $res_naive | opt: $res_opt"
        ((fail++))
    fi
done

echo "---"
echo "Hotovo: $pass úspešných, $fail neúspešných."