#include <stdio.h>
#include <math.h>

#define A (-2.0)
#define B (-0.1)
#define H 0.1
#define EPS 4e-5
#define MAX_ITER 1000000

int main(void)
{
    double x;

    printf("%8s %15s %15s\n", "x", "atan(x)", "sum");

    for (x = A; x <= B + H / 2; x += H)
    {
        double exact = atan(x);

        /*
           Ряд arctg(x) сходится только при |x| <= 1.
        */
        if (fabs(x) > 1.0 + 1e-12)
        {
            printf("%8.2f %15.8f %15s\n",
                   x, exact, "diverges");
            continue;
        }

        double term = x;
        double sum = x;
        int n = 0;

        while (fabs(term) >= EPS && n < MAX_ITER)
        {
            n++;

            /*
               Следующий член вычисляется рекуррентно:
               t(n) = -t(n-1) * x^2 * (2n-1)/(2n+1)
            */
            term *= -x * x * (2.0 * n - 1.0)
                    / (2.0 * n + 1.0);

            sum += term;
        }

        printf("%8.2f %15.8f %15.8f\n",
               x, exact, sum);
    }

    return 0;
}
