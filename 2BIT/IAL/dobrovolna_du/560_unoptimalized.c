/**
 * Autor: Michal Jáger
 * Login: xjagerm00
 * Date: 17. 12. 2026
 * Source: https://leetcode.com/problems/subarray-sum-equals-k/
 */

#include <stdio.h>
#ifndef MAX_N
#define MAX_N 1000000
#endif

int array[MAX_N];

int main(void)
{
    int k;

    // read k on first line of stdin
    if (scanf("%d", &k) != 1)
    {
        return 1;
    }

    // read rest of stdin
    int n = 0;
    while (n < MAX_N && scanf("%d", &array[n]) == 1)
    {
        n++;
    }

    long long count = 0;

    for (int i = 0; i < n; i++)
    {
        long long sum = 0;
        for (int j = i; j < n; j++)
        {
            sum += array[j];
            if (sum == k)
            {
                count++;
            }
        }
    }

    printf("%lld\n", count);
    return 0;
}