#!/usr/bin/env bash

# Vytvorené pomocou Gemini AI
# Prompt: Vytvor mi run.sh skript, ktorý pre n = (5,10,50,100,500,1000,5000,10000,50000,100000) vytvorí 2 n-početné súbory čísel na nových riadkoch.
# Jeden súbor obsahuje zoradené a druhý nezoradené hodnoty. Následne pre každý z týchto s=uborov spustí ./560_optimalized a ./560_unoptimalized 
# a bude sledovať, koľko trvá ich beh. tieto údaje uločí do súborov output_random.csv a output_sorted.csv.
set -u

OUTPUT_RANDOM="output_random.csv"
OUTPUT_SORTED="output_sorted.csv"
TMP_IN="$(mktemp /tmp/560_input.XXXXXX.txt)"
BIN_UNOPT="./560_unoptimalized"
BIN_OPT="./560_optimalized"

cleanup() {
    rm -f "$TMP_IN"
}
trap cleanup EXIT

if [[ ! -f "560_unoptimalized.c" || ! -f "560_optimalized.c" ]]; then
    echo "CHYBA: Chýba 560_unoptimalized.c alebo 560_optimalized.c v aktuálnom priečinku!"
    exit 1
fi

SIZES=(5 10 50 100 500 1000 5000 10000 50000 100000)

echo "N,cas_unopt_ms,cas_opt_ms,zhoda" > "$OUTPUT_RANDOM"
echo "N,cas_unopt_ms,cas_opt_ms,zhoda" > "$OUTPUT_SORTED"

generate_input() {
    local n=$1
    local k=$(( $(shuf -i 0-200000 -n 1) - 100000 ))
    {
        echo "$k"
        shuf -i 0-200000 -n "$n" -r | awk '{print $1 - 100000}'
    } > "$TMP_IN"
}

generate_sorted_input() {
    local n=$1
    local k=$(( $(shuf -i 0-200000 -n 1) - 100000 ))
    {
        echo "$k"
        shuf -i 0-200000 -n "$n" -r | awk '{print $1 - 100000}' | sort -n
    } > "$TMP_IN"
}

measure_run() {
    local bin=$1
    local start end out elapsed_ms
    start=$(date +%s%N)
    out=$("$bin" < "$TMP_IN")
    local rc=$?
    end=$(date +%s%N)
    if [[ $rc -ne 0 ]]; then
        echo "ERR;ERR"
        return
    fi
    elapsed_ms=$(awk "BEGIN {printf \"%.3f\", ($end - $start) / 1000000}")
    echo "${elapsed_ms};${out}"
}

run_benchmark() {
    local n=$1
    local out_csv=$2
    local label=$3

    local res_unopt t_unopt v_unopt res_opt t_opt v_opt match

    res_unopt=$(measure_run "$BIN_UNOPT")
    t_unopt="${res_unopt%%;*}"
    v_unopt="${res_unopt#*;}"

    res_opt=$(measure_run "$BIN_OPT")
    t_opt="${res_opt%%;*}"
    v_opt="${res_opt#*;}"

    if [[ "$v_unopt" == "ERR" || "$v_opt" == "ERR" ]]; then
        match="RUN_ERR"
    elif [[ "$v_unopt" == "$v_opt" ]]; then
        match="OK"
    else
        match="FAIL"
    fi

    echo "${n},${t_unopt},${t_opt},${match}" >> "$out_csv"
    echo "N=$n ($label) -> unopt: ${t_unopt} ms, opt: ${t_opt} ms ($match)"
}

echo "Spúšťam merania..."
for n in "${SIZES[@]}"; do
    if ! gcc -O2 -Wall -Wextra -DMAX_N="$n" 560_unoptimalized.c -o "$BIN_UNOPT"; then
        echo "CHYBA kompilácie 560_unoptimalized.c pre N=$n"
        continue
    fi

    if ! gcc -O2 -Wall -Wextra -DMAX_N="$n" 560_optimalized.c -o "$BIN_OPT"; then
        echo "CHYBA kompilácie 560_optimalized.c pre N=$n"
        continue
    fi

    generate_input "$n"
    run_benchmark "$n" "$OUTPUT_RANDOM" "random"

    generate_sorted_input "$n"
    run_benchmark "$n" "$OUTPUT_SORTED" "sorted"
done

echo "Hotovo! Výsledky sú v $OUTPUT_RANDOM a $OUTPUT_SORTED."