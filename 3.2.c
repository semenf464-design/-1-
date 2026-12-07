#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

/**
 * @brief Считывает целое неотрицательное число
 *        и проверяет корректность ввода
 *
 * @return Считанное целое число
 */
int GetValue(void);

/**
 * @brief Считывает положительное вещественное число
 *        и проверяет корректность ввода
 *
 * @return Считанное вещественное число
 */
double GetDouble(void);

/**
 * @brief Находит количество трехзначных чисел,
 *        сумма цифр которых равна A,
 *        а последняя цифра равна B
 *
 * @param a заданная сумма цифр
 * @param b последняя цифра числа
 */
void ResultA(const int a, const int b);

/**
 * @brief Вычисляет сумму первых n членов ряда
 *
 * @param n количество членов ряда
 */
void ResultB(const int n);

/**
 * @brief Вычисляет сумму членов ряда,
 *        пока модуль очередного члена
 *        не станет меньше заданного числа e
 *
 * @param e точность вычисления
 */
void ResultC(const double e);

/**
 * @brief Вычисляет коэффициент перехода
 *        от текущего члена ряда к следующему
 *
 * @param k номер текущего члена ряда
 *
 * @return коэффициент перехода
 */
double GetCoef(const int k);

/**
 * @brief Точка входа в программу
 *
 * @return 0, если программа выполнена корректно
 */
int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    printf("Программа 1\n");

    printf("Введите сумму цифр A: ");
    int a = GetValue();

    printf("Введите последнюю цифру B: ");
    int b = GetValue();

    if (a > 27 || b > 9) {
        printf("Ошибка: некорректные значения A или B\n");
        return 1;
    }

    ResultA(a, b);

    printf("\nПрограмма 2\n");

    printf("Введите количество членов ряда n: ");
    int n = GetValue();

    if (n <= 0) {
        printf("Ошибка: n должно быть положительным\n");
        return 1;
    }

    ResultB(n);

    printf("\nПрограмма 3\n");

    printf("Введите точность e: ");
    double e = GetDouble();

    ResultC(e);

    return 0;
}

int GetValue(void)
{
    int value = 0;

    if (scanf("%d", &value) != 1 || value < 0) {
        printf("Ошибка: неверный ввод\n");
        exit(1);
    }

    return value;
}

double GetDouble(void)
{
    double value = 0;

    if (scanf("%lf", &value) != 1 || value <= 0) {
        printf("Ошибка: неверный ввод\n");
        exit(1);
    }

    return value;
}

void ResultA(const int a, const int b)
{
    int count = 0;

    for (int number = 100; number <= 999; number++) {
        int hundreds = number / 100;
        int tens = (number / 10) % 10;
        int units = number % 10;

        int sum = hundreds + tens + units;

        if (sum == a && units == b) {
            count++;
        }
    }

    printf("Количество подходящих чисел: %d\n", count);
}

void ResultB(const int n)
{
    double term = -8.0;
    double sum = 0.0;

    for (int k = 1; k <= n; k++) {
        sum += term;
        term *= GetCoef(k);
    }

    printf("Сумма первых %d членов ряда: %g\n", n, sum);
}

void ResultC(const double e)
{
    double term = -8.0;
    double sum = 0.0;
    int k = 1;

    while (fabs(term) >= e) {
        sum += term;
        term *= GetCoef(k);
        k++;
    }

    printf("Сумма членов ряда: %g\n", sum);
}

double GetCoef(const int k)
{
    /*
     * Общий член ряда:
     *
     * term(k) = (-1)^k * (k + 1)^3 / k!
     *
     * Коэффициент перехода:
     *
     * term(k + 1) / term(k) =
     * -(k + 2)^3 / (k + 1)^4
     */

    return -pow(k + 2.0, 3.0) / pow(k + 1.0, 4.0);
}
