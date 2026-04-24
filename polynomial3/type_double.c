#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "type_info.h"
#include "my_error_type.h"
#include "type_double.h"

static void Sum_double(const void *arg1, const void *arg2, void *result) {
    double *res = (double *)result;
	const double *a = (const double *)arg1;
	const double *b = (const double *)arg2;

    *res = (*a) + (*b);
}

static void Sum_assignment_double(const void *arg1, const void *arg2, void *result) {
    double *res = (double *)result;
	const double *a = (const double *)arg1;
	const double *b = (const double *)arg2;

    *res += (*a) + (*b);
}

static void Multiplication_double(const void *arg1, const void *arg2, void *result) {
    double *res = (double *)result;
	const double *a = (const double *)arg1;
	const double *b = (const double *)arg2;

    *res = (*a) * (*b);
}

static void Multiplication_assignment_double(const void *arg1, const void *arg2, void *result) {
    double *res = (double *)result;
	const double *a = (const double *)arg1;
	const double *b = (const double *)arg2;

    *res += (*a) * (*b);
}

static void Zero_double(void *result) {
    double *res = (double *)result;

    *res = 0;
}

static void One_double(void *result) {
    double *res = (double *)result;

    *res = 1;
}

static void Assignmant_double(const void *arg1, void *result) {
    double *res = (double *)result;
	const double *a = (const double *)arg1;

    *res = (*a);
}

static void Print_double(const void *result) {
    double *res = (double *)result;

    printf("%lf ", *res);
}

static my_error_type Test_on_double(const char string_user[]) {
    short accuracy = 0;
    const short max_accuracy = 16;
    char test_amount_point = '1';
    const int max_size_double = 324;

    int index_string_user = 0;
    if (string_user[0] == '-') {
        index_string_user ++;
    }

    while (string_user[index_string_user] != '\0') {
        if (index_string_user == max_size_double) {
            printf("Вы ввели слишком большое число.\n");
            return 0;
        }
        
        if (test_amount_point == '0') {
            accuracy ++;
            if (accuracy == max_accuracy) {
                printf("Вы ввели слишком много знаков после запятой (максимальное число равно 15).\n");
                return 0;
            }
        }

        if (string_user[index_string_user] == '.') {
            if (test_amount_point == '1') {
                test_amount_point = '0';
            }
            else if (test_amount_point == '0') {
                printf("Вы ввели не число.\n");
                return 0;
            }
        }
        else {
            if (isdigit(string_user[index_string_user]) == 0) {
                printf("Вы ввели не число.\n");
                return 0;
            }
        }
        index_string_user ++;
    }
    return 1;
} //Test_on_double

static my_error_type Input_double(void *arg) {
    double *number = (double *)arg;
    char str_from_enter[324];
    
    printf("Введите число, принадлежащий множеству вещественных чисел: ");
    scanf(" %323s", str_from_enter);
    if ((Test_on_double(str_from_enter)) == 0) {
        printf("Попробуйте ещë раз ввести команду.\n");
        return 0;
    }

    *number = strtod(str_from_enter, NULL);
    return 1;
}

static my_error_type Equality_test_double(const void *arg1, const void *arg2) {
	const double *a = (const double *)arg1;
	const double *b = (const double *)arg2;

    if (*a == *b) {
        return 1;
    }
    else {
        return 0;
    }
}

static type_info TYPE_OF_DOUBLE = {
    .type_size = sizeof(double),
    .assignmant = Assignmant_double,
    .zero = Zero_double,
    .one = One_double,
    .input = Input_double,
    .print = Print_double,
    .sum = Sum_double,
    .sum_assignment = Sum_assignment_double,
    .multiplication = Multiplication_double,
    .multiplication_assignment = Multiplication_assignment_double,
    .equality_test = Equality_test_double,
};

const type_info *Get_type_double() {
    return &TYPE_OF_DOUBLE;
}