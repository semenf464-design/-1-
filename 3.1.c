#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>



/**Вычисляемая формула */
typedef enum {
    FACE_AREA = 1, /**< площадь грани*/
    SURFACE_AREA = 2, /**< площадь полной поверхности*/
    VOLUME_AREA = 3 /**< объем*/
} Formula;

/**
 * @brief Запрвшивает у пользователя номер функции.
 * 
 * Если введено не число, выводит сообщение об ошибке и запрашивает программу.
 * 
 * @return Выбранная формула.
 */
Formula GetFormula();

/**
 * @brief Запрашивает у пользователя длинну ребра куба.
 * 
 * Если введено не число или число не положительно, 
 * выводит сообщение об ошибке и запрашивает программу.
 * 
 * @return Корректное введенное значение (длинна ребра > 0).
 */
double GetValiedValue();

/**
 * @brief Вычисляет значение выбранной формулы.
 * 
 * Если формула не существует, выводит сообщение об ошибке
 * и запрашивает программу.
 * 
 * @param formula Выбранная формула.
 * @param a Длинна ребра куба.
 * @return Результат вычисления выбранной формулы.
 */
double calculate(const Formula formula, const double a);

/**
 * @brief Вычисляет площадь грани куба.
 * 
 * Формула: a^2.
 * 
 * @param a Длинна ребра куба.
 * @return Площадь одной грани куба.
 */
double face_area(const double a);

/**
 * @brief Вычисляет площадь полной поверхности куба.
 * 
 * Формула: 6 * a^2.
 * 
 * @param a Длинна ребра куба.
 * @return  Площадь полной поверхности куба.
 */

 double surface_area(const double a);

 /**
  * @brief Вычисляет объем куба.
  * 
  * Формула: a^3.
  * 
  * @param a Длинна ребра куба.
  * @result Объем куба.
  */
 double volume(const double a);

 /**
  * @brief Точка входа в программу.
  * 
  * Считывает номер формулы и длину ребра куба, вычисляет выбранную 
  * величину и выводит результат.
  * 
  * @return 0 При успешном завершении.
  */
 int main(){
    SetConsoleOutputCP(CP_UTF8);
    printf("Выберите формулу:\n");
    printf("%d - площадь грани\n", FACE_AREA);
    printf("%d - площадь полной поверхности\n", SURFACE_AREA);
    printf("%d - объем\n", VOLUME_AREA);
    printf("Ващ выбор: ");
    const Formula Formula = GetFormula();

    printf("Введите длину ребра куба: ");
    const double a = GetValiedValue();

    printf("Результат: %.6f\n", calculate(Formula, a));

    return 0;
 }

 Formula GetFormula(){
    int choice = 0;

    /* scanf возвращает количество успешно считанных значений*/
    if (scanf("%d", &choice) !=1){
        printf("Ошибка: нужно ввести номер формулы.\n");
        exit(1);
    }

    return(Formula)choice;
 }

 double GetValiedValue(){
    double value = 0.0;

    if(scanf("%lf", &value) != 1){
        printf("Ошибка: нужно ввести число.\n");
        exit(1);
    }

    if(value <= 0.0){
        printf("Ошибка: длина ребра должна быть положительной.\n");
        exit(1);
    }

    return value;
 }

 double calculate(const Formula formula, const double a){
    switch (formula){
        case FACE_AREA:
            return face_area(a);
        case SURFACE_AREA:
            return surface_area(a);
        case VOLUME_AREA:
            return volume(a);
        default:
            printf("Ошибка: такой формулы нет.\n");
            exit(1);
    }
 }

 double face_area(const double a){
    return pow(a,2);
 }
 double surface_area(const double a){
    return 6.0 * pow(a,2);
 }
 double volume(const double a){
    return pow(a,3);
 }
