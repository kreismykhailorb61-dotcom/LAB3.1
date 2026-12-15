#include <stdio.h>
#include <math.h>

double f(double x)
{
    double y;
    if (x >= 10 && x < 100)
        y = log(x * x / 10) + 2;
    else if (x >= 100 && x < 1001)
        y = log10(x) + (x * x - 4) / (x * x * x + 5);
    else if (x >= 1800 && x < 2000)
        y = -3 * pow(sin(x), 2) + 3;
    else
        y = 1;
    return y;
}

int main()
{
    double x, y;
    printf("Enter x: ");
    scanf("%lf", &x);
    y = f(x);
    printf("x = %lf\n", x);
    printf("y = %lf\n", y);
    return 0;
}
