/*
 * 比较逐项用 pow() 求幂和用秦九韶算法求多项式的值。
 * 用 clock() 记录两种算法的运行时间。
 */

#include <math.h>
#include <stdio.h>
#include <time.h>

#define MAXN 100000

static double method1(const int a[], int n, double x)
{
    double p = a[0];
    for (int i = 1; i <= n; i++) {
        p += a[i] * pow(x, i);
    }
    return p;
}

static double method2(const int a[], int n, double x)
{
    double p = a[n];
    for (int i = n; i > 0; i--) {
        p = a[i - 1] + x * p;
    }
    return p;
}

void runPolynomialDemo(void)
{
    int a[MAXN];
    for (int i = 0; i < MAXN; i++) {
        a[i] = i;
    }

    double x = 0.99;  // 用小于 1 的 x，避免高次幂溢出。
    clock_t start1 = clock();
    double p1 = method1(a, MAXN - 1, x);
    double time1 = (double)(clock() - start1) / CLOCKS_PER_SEC;

    clock_t start2 = clock();
    double p2 = method2(a, MAXN - 1, x);
    double time2 = (double)(clock() - start2) / CLOCKS_PER_SEC;

    printf("pow: %.2f, %.6f s\n", p1, time1);     // 9900.00，耗时随运行变化
    printf("Horner: %.2f, %.6f s\n", p2, time2);  // 9900.00
}
