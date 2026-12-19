#include <stdio.h>
#include <math.h>

#define EPS 4e-5
#define MAX_ITER 1000000

/**
 * @brief Вычисляет сумму ряда для arctan(x).
 *
 * @param x Аргумент функции.
 * @return Приближённое значение arctan(x).
 */
double CalculateSum(const double x)
{
    double term = x;
    double sum = x;
    int n = 0;

    while (fabs(term) >= EPS && n < MAX_ITER) {
        n++;

        term *= -x * x * (2.0 * n - 1.0)
                / (2.0 * n + 1.0);

        sum += term;
    }

    return sum;
}

/**
 * @brief Точка входа в программу.
 *
 * @return Код завершения программы.
 */
int main(void)
{
    double start;
    double end;
    double step;

    printf("Введите начало интервала: ");
    if (scanf("%lf", &start) != 1) {
        printf("Ошибка ввода\n");
        return 1;
    }

    printf("Введите конец интервала: ");
    if (scanf("%lf", &end) != 1) {
        printf("Ошибка ввода\n");
        return 1;
    }

    printf("Введите шаг: ");
    if (scanf("%lf", &step) != 1 || step <= 0) {
        printf("Ошибка ввода шага\n");
        return 1;
    }

    if (start > end) {
        printf("Ошибка: начало интервала больше конца\n");
        return 1;
    }

    printf("%8s %15s %15s\n", "x", "atan(x)", "sum");

    for (double x = start; x <= end; x += step) {
        double exact = atan(x);

        /*
         * Ряд arctg(x) сходится при |x| <= 1.
         */
        if (fabs(x) > 1.0) {
            printf("%8.2f %15.8f %15s\n",
                   x, exact, "diverges");
        } else {
            double sum = CalculateSum(x);

            printf("%8.2f %15.8f %15.8f\n",
                   x, exact, sum);
        }
    }

    return 0;
}
