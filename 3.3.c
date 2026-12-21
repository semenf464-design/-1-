#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define EPS 4e-5
#define MAX_ITER 1000000

/**
 * @brief Считывает вещественное число с клавиатуры.
 *
 * @param prompt Текст приглашения для ввода.
 * @return Введённое вещественное число.
 */
double GetValue(const char *prompt);

/**
 * @brief Вычисляет приближённое значение arctan(x) с помощью ряда.
 *
 * Ряд Лейбница используется при |x| <= 1:
 *
 * arctan(x) = x - x^3 / 3 + x^5 / 5 - ...
 *
 * @param x Аргумент функции.
 * @return Приближённое значение arctan(x).
 */
double CalculateSum(const double x);

/**
 * @brief Выполняет табулирование функции на заданном интервале.
 *
 * Для формирования очередного значения используется целый счётчик.
 * Поэтому ошибка округления при последовательном сложении шага
 * не приводит к пропуску точек.
 *
 * @param start Начало интервала.
 * @param end Конец интервала.
 * @param step Шаг табулирования.
 */
void Tabulate(const double start, const double end, const double step);

/**
 * @brief Точка входа в программу.
 *
 * @return 0 при успешном завершении программы.
 */
int main(void)
{
    const double start = GetValue("Введите начало интервала: ");
    const double end = GetValue("Введите конец интервала: ");
    const double step = GetValue("Введите шаг: ");

    if (step <= 0.0) {
        printf("Ошибка: шаг должен быть положительным\n");
        return EXIT_FAILURE;
    }

    if (start > end) {
        printf("Ошибка: начало интервала больше конца\n");
        return EXIT_FAILURE;
    }

    Tabulate(start, end, step);

    return EXIT_SUCCESS;
}

double GetValue(const char *prompt)
{
    double value = 0.0;

    printf("%s", prompt);

    if (scanf("%lf", &value) != 1) {
        printf("Ошибка ввода\n");
        exit(EXIT_FAILURE);
    }

    return value;
}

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

void Tabulate(const double start, const double end, const double step)
{
    printf("%8s %15s %15s\n", "x", "atan(x)", "sum");

    /*
     * Количество точек вычисляется заранее.
     * Значение x формируется как start + i * step,
     * поэтому ошибка округления не накапливается.
     */
    const double point_count =
        floor((end - start) / step + 1.0 + EPS);

    for (long long i = 0; i < (long long)point_count; i++) {
        const double x = start + i * step;
        const double exact = atan(x);

        /*
         * Ряд arctan(x) сходится при |x| <= 1.
         * При |x| > 1 используется только библиотечное значение atan(x).
         */
        if (fabs(x) > 1.0) {
            printf("%8.2f %15.8f %15s\n",
                   x, exact, "diverges");
        } else {
            const double sum = CalculateSum(x);

            printf("%8.2f %15.8f %15.8f\n",
                   x, exact, sum);
        }
    }
}
