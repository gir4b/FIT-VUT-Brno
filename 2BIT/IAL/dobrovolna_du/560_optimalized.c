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
#define HASH_SIZE (4 * MAX_N + 3)
#endif

typedef struct
{
    long long key;
    int count;
    bool used;
} HtableItem;

HtableItem hashtable[HASH_SIZE];

static unsigned long sdbm(long long value)
{
    unsigned long hash = 0;
    unsigned long long v = (unsigned long long)value;

    for (unsigned int i = 0; i < sizeof(v); i++)
    {
        unsigned char c = v % 256;
        hash = c + hash * 65599;
        v = v / 256;
    }

    return hash;
}

static void htable_add(long long key, int value)
{
    unsigned long pos = sdbm(key) % HASH_SIZE;
    while (hashtable[pos].used == 1)
    {
        if (hashtable[pos].key == key)
        {
            hashtable[pos].count += 1;
            return;
        }
        pos = (pos + 1) % HASH_SIZE;
    }

    hashtable[pos].used = true;
    hashtable[pos].key = key;
    hashtable[pos].count = value;
}

static int htable_get(long long key)
{
    size_t pos = sdbm(key) % HASH_SIZE;

    while (hashtable[pos].used)
    {
        if (hashtable[pos].key == key)
        {
            return hashtable[pos].count;
        }
        pos = (pos + 1) % HASH_SIZE;
    }

    return 0;
}

int main(void)
{
    int k;
    if (scanf("%d", &k) != 1)
    {
        return 1;
    }

    long long count = 0;
    long long prefix_sum = 0;

    htable_add(0, 1);

    int x;
    int n = 0;
    while (n < MAX_N && scanf("%d", &x) == 1)
    {
        prefix_sum += x;
        count += htable_get(prefix_sum - k);
        htable_add(prefix_sum, 1);
        n++;
    }

    printf("%lld\n", count);
    return 0;
}
