#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "polynomial.h"
#include "type_int.h"
#include "type_double.h"
#include "functions_user.h"
#include "test_modul.h"

//В данном коде P = polynomial, U = unsigned
#define ADDRESS_ARITHMETIC(arg, i) \
((char *)(arg).data + (i) * (arg).type -> type_size)

#define SKIP_AND_RETURN(arg) \
    if (arg == 0) { \
        continue; \
    } \
    else if (arg == -1) { \
        return -1; \
    }

#define SKIP(arg) \
    if (arg == 0) { \
        while ((c = getchar()) != '\n' && c != EOF); \
        continue; \
    }

void Filling_int_coefficients(int number, unsigned int *last_number_P, polynomial *m, signed char error, char c);
void Filling_double_coefficients(double number, unsigned int *last_number_P, polynomial *m, signed char error, char c);
    

int main() {
    char str[10] = "" ; //Для команд
    char c; //Для удаления символов из буфера ввода (из stdin).
    unsigned int number_P = 0; //послеедний номер многочлена на данный момент
    unsigned int len_m = 1; // длина массива m
    char type_from_enter; //для выбора типа пользователем
    unsigned int degree_from_enter; //сама степень после проверки на unsigned int
    unsigned int number_1, number_2; //для выбора пользователем номера многочлена
    int int_number_for_P;
    double double_number_for_P;
    signed char error;
    
    printf("Привет, пользователь. Я программа, работающая с многочленами. Чтобы понять, что я умею, введи help\n");
 
    polynomial *m = (polynomial *)malloc(len_m * sizeof(polynomial));

    if (!m) {
        printf("Извините, произошла ошибка. Возможно, проблемы с оперотивной памятью. Попробуйте снова запустить программу.\n");
        return -1;
    }
    while (strcmp(str, "0") != 0) {
        printf("Введите команду: ");
        scanf("%9s", str);
        //printf("%s\n", str);
        if (strcmp(str, "0") == 0) {
            Delete_all_P(&number_P, m);
            free(m);
            printf("Программа завершена.\n");
            break;
        }
        else if (strcmp(str, "type") == 0) {
            Help_type();
        }
        else if (strcmp(str, "help") == 0) {
            Helper();
        }
        else if (strcmp(str, "test") == 0) {
            Test();
        }
        else if (strcmp(str, "1") == 0) {
            printf("Укажите степень многочлена и тип элементов многочлена через пробел: ");
            SKIP(Assignment_U_int_with_test(&degree_from_enter));
            scanf(" %c", &type_from_enter);

            if (type_from_enter == 'Z') {
                printf("Отлично. Теперь введите коэффиценты многочлена (старший -> младший коэффициент): ");
                if ((Create_polynomial(degree_from_enter, &number_P, Get_type_int(), &m, &len_m)) == -1) {
                	return -1;
                }

                Filling_int_coefficients(int_number_for_P, &number_P, m, error, c);
            }
            else if(type_from_enter == 'Q') {
                printf("Отлично. Теперь введите коэффиценты многочлена (старший -> младший коэффициент): ");
                if ((Create_polynomial(degree_from_enter, &number_P, Get_type_double(), &m, &len_m)) == -1) {
                	return -1;
                }

                Filling_double_coefficients(double_number_for_P, &number_P, m, error, c);
            }
            else {
                printf("Такого типа данных не существует! Введите команду \"type\", чтобы посмотреть, какие типы существуют.\n");
                while ((c = getchar()) != '\n' && c != EOF);
                continue;
            }

        }  //else if (strcmp(str, "1") == 0)
        else if (strcmp(str, "2") == 0) {
            printf("Введите номер многочлена: ");
            SKIP(Assignment_U_int_with_test(&number_1));

            SKIP(Print_P(number_1 - 1, number_P, m));
        }
        else if (strcmp(str, "3") == 0) {
            Print_all_P(number_P, m);
        }
        else if (strcmp(str, "4") == 0) {
            printf("Введите номер многочлена: ");
            SKIP(Assignment_U_int_with_test(&number_1));

            SKIP(Delete_P(number_1 - 1, &number_P, m));
        }
        else if (strcmp(str, "5") == 0) {
            Delete_all_P(&number_P, m);
        }
        else if (strcmp(str, "6") == 0) {
            printf("Введите номера многочленов через пробел, которые вы хотите сложить: ");
            SKIP(Assignment_U_int_with_test(&number_1));

            SKIP(Assignment_U_int_with_test(&number_2));

            error = Sum_two_P(number_1 - 1, number_2 - 1, &number_P, &m, &len_m);
            SKIP_AND_RETURN(error);
            printf("Многочлен успешно создан.\n");
        }
        else if (strcmp(str, "7") == 0) {
            printf("Введите номера многочленов через пробел, которые вы хотите перемножить: ");

            SKIP(Assignment_U_int_with_test(&number_1));

            SKIP(Assignment_U_int_with_test(&number_2));

            error = Multiplication_two_P(number_1 - 1, number_2 - 1, &number_P, &m, &len_m);
            SKIP_AND_RETURN(error);
        }
        else if (strcmp(str, "8") == 0) {
            printf("Введите номер многочлена: ");
            SKIP(Assignment_U_int_with_test(&number_1));

            error = Multiplication_by_scalar(number_1 - 1, &number_P, &m, &len_m);
            SKIP_AND_RETURN(error);
        }
        else if (strcmp(str, "9") == 0) {
            printf("Введите номер многочлена: ");
            SKIP(Assignment_U_int_with_test(&number_1));

            void *digit;
            SKIP(Value_at_point_P(number_1 - 1, &number_P, m, &digit));

            m[number_1 - 1].type ->print(digit);
            printf("\n");
            free(digit);
        }
        else if (strcmp(str, "10") == 0) {
            printf("Введите номера многочленов через пробел, к которым вы хотите применить композицию: ");
            SKIP(Assignment_U_int_with_test(&number_1))

            SKIP(Assignment_U_int_with_test(&number_2))

            error = Composition_two_P(number_1 - 1, number_2 - 1, &number_P, &m, &len_m);
            SKIP_AND_RETURN(error)
        }
        else {
            printf("Такой команды не существует!\n");
        }
        while ((c = getchar()) != '\n' && c != EOF);
    } //while
    return 0;
} //main

void Filling_int_coefficients(int number, unsigned int *last_number_P, polynomial *m, signed char error, char c) {
    for (int i = 0; i <= m[*last_number_P - 1].degree; i ++) {
        error = Assignment_int_with_test(&number);
        if (error == 0) {
            Delete_P(*last_number_P - 1, last_number_P, m);
            break;
        }
        m[*last_number_P - 1].type -> assignmant(&number, ADDRESS_ARITHMETIC(m[*last_number_P - 1], i));
    }
}

void Filling_double_coefficients(double number, unsigned int *last_number_P, polynomial *m, signed char error, char c) {
    for (int i = 0; i <= m[*last_number_P - 1].degree; i ++) {
        error = Assignment_double_with_test(&number);
        if (error == 0) {
            Delete_P(*last_number_P - 1, last_number_P, m);
            break;
        }
        m[*last_number_P - 1].type -> assignmant(&number, ADDRESS_ARITHMETIC(m[*last_number_P - 1], i));
    }
}

/* проблемы:
1. что делать, если a*b уже больше,чем int, например.
2. что делать, если в двух файлах нужен static функция? 2 раза писать код в двух файлах?*/
//4. в define не нужен do-while? -> не нужен. Это бред. + do_while не пользоваться.

