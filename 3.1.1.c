#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/**
 * @brief получает число и проверяет корректность ввода
 *
 * @return полученное значение
 */
double GetValue(void);

/**
 * @brief вычисляет значение функции
 *
 * @param x аргумент функции
 * @return значение функции
 */
double Y(const double x);

/**
 * @brief выполняет табуляцию функции
 *
 * @param start начало интервала
 * @param end конец интервала
 * @param step шаг интервала
 */
void Result(const double start, const double end, const double step);

/**
 * @brief проверяет корректность шага и интервала
 *
 * @param start начало интервала
 * @param end конец интервала
 * @param step шаг интервала
 */
void Limit(const double start, const double end, const double step);

/**
 * @brief точка входа в программу
 *
 * @return при успешном выполнении возвращает 0
 */
int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    printf("Введите начало интервала: ");
    double start = GetValue();

    printf("Введите конец интервала: ");
    double end = GetValue();

    printf("Введите шаг интервала: ");
    double step = GetValue();

    Limit(start, end, step);
    Result(start, end, step);

    return 0;
}

double GetValue(void)
{
    double value = 0;

    if (scanf("%lf", &value) != 1) {
        printf("Ошибка: неверный ввод\n");
        exit(1);
    }

    return value;
}

double Y(const double x)
{
    return x + cos(pow(x, 0.52) + 2);
}

void Limit(const double start, const double end, const double step)
{
    if (step <= 0 || start > end) {
        printf("Ошибка: неверный шаг или интервал\n");
        exit(1);
    }
}

void Result(const double start, const double end, const double step)
{
    for (double x = start; x <= end; x += step) {
        if (x < 0) {
            printf("x = %.2f, функция не определена\n", x);
        } else {
            printf("x = %.2f y = %.2f\n", x, Y(x));
        }
    }
}
