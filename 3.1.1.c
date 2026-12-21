#include <float.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/**
 * @brief Получает число и проверяет корректность ввода.
 *
 * @return Введённое значение.
 */
double GetValue(void);

/**
 * @brief Вычисляет значение функции.
 *
 * @param x Аргумент функции.
 * @return Значение функции.
 */
double Y(const double x);

/**
 * @brief Выполняет табуляцию функции на заданном интервале.
 *
 * @param start Начало интервала.
 * @param end Конец интервала.
 * @param step Шаг табуляции.
 */
void Result(const double start, const double end, const double step);

/**
 * @brief Проверяет корректность шага и границ интервала.
 *
 * @param start Начало интервала.
 * @param end Конец интервала.
 * @param step Шаг табуляции.
 */
void Limit(const double start, const double end, const double step);

/**
 * @brief Точка входа в программу.
 *
 * @return 0 при успешном завершении программы.
 */
int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    printf("Введите начало интервала: ");
    const double start = GetValue();

    printf("Введите конец интервала: ");
    const double end = GetValue();

    printf("Введите шаг интервала: ");
    const double step = GetValue();

    Limit(start, end, step);
    Result(start, end, step);

    return 0;
}

double GetValue(void)
{
    double value = 0.0;

    if (scanf("%lf", &value) != 1) {
        printf("Ошибка: неверный ввод\n");
        exit(EXIT_FAILURE);
    }

    return value;
}

double Y(const double x)
{
    return x + cos(pow(x, 0.52) + 2.0);
}

void Limit(const double start, const double end, const double step)
{
    if (step <= 0.0 || start > end) {
        printf("Ошибка: неверный шаг или интервал\n");
        exit(EXIT_FAILURE);
    }
}

void Result(const double start, const double end, const double step)
{
    const double epsilon =
        DBL_EPSILON * fmax(1.0, fmax(fabs(start), fabs(end)));

    for (double x = start; x <= end + epsilon; x += step) {
        if (x < 0.0) {
            printf("x = %.2f, функция не определена\n", x);
        } else {
            printf("x = %.2f y = %.2f\n", x, Y(x));
        }
    }
}
