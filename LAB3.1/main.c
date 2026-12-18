/*
 * Lab work #3, part 1: research of the function f(x) (variant 6)
 * Student : Kreis Mykhailo
 * Group   : RB-61
 * Faculty : RTF
 *
 * f(x)  = x^2/1000 - 0.5*x - 1000
 * f'(x) = x/500 - 0.5
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/* ---------------- function prototypes ---------------- */
double math_function(double x);        /* f(x)  */
double derivative_function(double x);  /* f'(x) */

void   clearInputBuffer(void);
unsigned int chooseVariant(void);
void   inputByPoints(double *x1, double *x2, unsigned int *n, double *delta);
void   inputByStep(double *x1, double *x2, double *delta, unsigned int *n);
void   printInputData(double x1, double x2, unsigned int n, double delta);
void   printTable(const char *title, const char *last_column, double (*func)(double),
                  double x1, double delta, unsigned int n);
void   printLine(void);
void   findIsolationIntervals(double x1, double delta, unsigned int n);

/* ---------------- main ---------------- */
int main(void)
{
    double x1, x2, delta;
    unsigned int n, variant;

    variant = chooseVariant();

    if (variant == 1)
        inputByPoints(&x1, &x2, &n, &delta);
    else
        inputByStep(&x1, &x2, &delta, &n);

    printInputData(x1, x2, n, delta);

    printTable("Table of f(x) = x^2/1000 - 0.5*x - 1000", "f(x)",
               math_function, x1, delta, n);
    printTable("Table of derivative f'(x) = x/500 - 0.5", "f'(x)",
               derivative_function, x1, delta, n);

    findIsolationIntervals(x1, delta, n);

    return 0;
}

/* ---------------- math functions ---------------- */
double math_function(double x)
{
    return pow(x, 2) / 1000.0 - 0.5 * x - 1000.0;
}

double derivative_function(double x)
{
    return x / 500.0 - 0.5;
}

/* ---------------- input ---------------- */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* reads a double; repeats until a number is entered */
static double readDouble(const char *prompt)
{
    double value;
    int ok;
    do {
        printf("%s", prompt);
        ok = scanf("%lf", &value);
        if (ok != 1)
            printf("Error: enter a number!\n");
        clearInputBuffer();
    } while (ok != 1);
    return value;
}

/* choice of the input variant with validation (1 or 2) */
unsigned int chooseVariant(void)
{
    int ok;
    unsigned int variant = 0;

    do {
        printf("Choose the input variant:\n");
        printf("  1 - X1, X2, number of points N\n");
        printf("  2 - X1, X2, step delta\n");
        printf("Variant (1 or 2): ");
        ok = scanf("%u", &variant);
        clearInputBuffer();
        if (ok != 1 || (variant != 1 && variant != 2))
            printf("Error: variant must be 1 or 2!\n\n");
    } while (ok != 1 || (variant != 1 && variant != 2));

    return variant;
}

/* variant 1: X1, X2, N -> delta is calculated */
void inputByPoints(double *x1, double *x2, unsigned int *n, double *delta)
{
    int ok;

    *x1 = readDouble("X1 = ");
    do {
        *x2 = readDouble("X2 = ");
        if (*x2 <= *x1)
            printf("Error: X2 must be greater than X1 (%.3lf)!\n", *x1);
    } while (*x2 <= *x1);

    do {
        printf("N (number of points, N >= 2) = ");
        ok = scanf("%u", n);
        clearInputBuffer();
        if (ok != 1 || *n < 2)
            printf("Error: N must be an integer >= 2!\n");
    } while (ok != 1 || *n < 2);

    *delta = (*x2 - *x1) / (double)(*n - 1);
}

/* variant 2: X1, X2, delta -> N is calculated */
void inputByStep(double *x1, double *x2, double *delta, unsigned int *n)
{
    *x1 = readDouble("X1 = ");
    do {
        *x2 = readDouble("X2 = ");
        if (*x2 <= *x1)
            printf("Error: X2 must be greater than X1 (%.3lf)!\n", *x1);
    } while (*x2 <= *x1);

    do {
        *delta = readDouble("delta (step, 0 < delta <= X2-X1) = ");
        if (*delta <= 0.0 || *delta > (*x2 - *x1))
            printf("Error: delta must be in range (0; %.3lf]!\n", *x2 - *x1);
    } while (*delta <= 0.0 || *delta > (*x2 - *x1));

    *n = (unsigned int)floor((*x2 - *x1) / *delta + 1e-9) + 1;
}

/* ---------------- output ---------------- */
void printInputData(double x1, double x2, unsigned int n, double delta)
{
    printf("\n==============================\n");
    printf("Input data:\n");
    printf("  X1    = %.4lf\n", x1);
    printf("  X2    = %.4lf\n", x2);
    printf("  N     = %u\n", n);
    printf("  delta = %.4lf\n", delta);
    printf("==============================\n\n");
}

void printLine(void)
{
    printf("+----------+------------------+------------------+\n");
}

void printTable(const char *title, const char *last_column, double (*func)(double),
                double x1, double delta, unsigned int n)
{
    unsigned int i;
    double x;

    printf("%s\n", title);
    printLine();
    printf("| %-8s | %-16s | %-16s |\n", "Point #", "x", last_column);
    printLine();
    for (i = 0; i < n; i++) {
        x = x1 + (double)i * delta;
        printf("| %8u | %16.4lf | %16.4lf |\n", i + 1, x, func(x));
    }
    printLine();
    printf("\n");
}

/* looks for the intervals [alpha; beta] where f(x) changes its sign
   and checks whether f'(x) keeps its sign on them (isolation interval) */
void findIsolationIntervals(double x1, double delta, unsigned int n)
{
    unsigned int i, found = 0;
    double a, b, fa, fb, da, db;

    printf("Intervals where f(x) changes its sign:\n");
    for (i = 0; i + 1 < n; i++) {
        a  = x1 + (double)i * delta;
        b  = x1 + (double)(i + 1) * delta;
        fa = math_function(a);
        fb = math_function(b);

        if (fa * fb < 0.0) {
            da = derivative_function(a);
            db = derivative_function(b);
            found++;
            printf("  [%.4lf; %.4lf]: f(a)=%.4lf, f(b)=%.4lf, f'(a)=%.4lf, f'(b)=%.4lf -> ",
                   a, b, fa, fb, da, db);
            if (da * db > 0.0)
                printf("f'(x) keeps its sign: isolation interval\n");
            else
                printf("f'(x) changes its sign: interval is NOT isolating\n");
        }
    }
    if (found == 0)
        printf("  none found on [%.4lf; %.4lf]\n", x1, x1 + (double)(n - 1) * delta);
}
