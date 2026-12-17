/**
- Autor: Michal Jáger
- Login: xjagerm00
- Date: 17. 12. 2026
- Source: https://leetcode.com/problems/subarray-sum-equals-k/
 */

#include <stdio.h>
#include <stdbool.h>

#ifndef MAX_N
#define MAX_N 1000000
#endif

#ifndef HASH_SIZE
#define HASH_SIZE 2000003 // prvočíslo ~2 * MAX_N pre málo kolízií
#endif

typedef struct {
    long long key;
    long long count;
    bool used;
} HashEntry;

int array[MAX_N];
HashEntry hash_table[HASH_SIZE];

static inline int hash_func(long long key) {
    long long h = key % HASH_SIZE;
    if (h < 0) h += HASH_SIZE; // ošetrenie záporných kľúčov v C
    return (int)h;
}

static void hash_add(long long key, long long delta) {
    int idx = hash_func(key);
    while (hash_table[idx].used && hash_table[idx].key != key) {
        idx++;
        if (idx == HASH_SIZE) idx = 0;
    }
    if (!hash_table[idx].used) {
        hash_table[idx].used = true;
        hash_table[idx].key = key;
        hash_table[idx].count = delta;
    } else {
        hash_table[idx].count += delta;
    }
}

static long long hash_get(long long key) {
    int idx = hash_func(key);
    while (hash_table[idx].used) {
        if (hash_table[idx].key == key) {
            return hash_table[idx].count;
        }
        idx++;
        if (idx == HASH_SIZE) idx = 0;
    }
    return 0;
}

int main(void) {
    int k;
    if (scanf("%d", &k) != 1) {
        return 1;
    }

    int n = 0;
    while (n < MAX_N && scanf("%d", &array[n]) == 1) {
        n++;
    }

    long long count = 0;
    long long prefix_sum = 0;

    // prázdny prefix má súčet 0 s výskytom 1
    hash_add(0, 1);

    for (int i = 0; i < n; i++) {
        prefix_sum += array[i];
        count += hash_get(prefix_sum - k);
        hash_add(prefix_sum, 1);
    }

    printf("%lld\n", count);
    return 0;
}