#include <stdio.h>

int main()
{
    int a;
    int b;
    int c;
    double d;
    double e;
    scanf("%d %*s %*s %d %d %d %d", &a, &b, &c, &d, &e);
    printf("%d, %d, %d, %d %d", a, b, c, d, e);
}