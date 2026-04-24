#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include "type_info.h"
#include "type_int.h"

#define MAX_SIZE_INT_ARRAY 11

static void Sum_int(const void *arg1, const void *arg2, void *result) {
    int *res = (int *)result;
	const int *a = (const int *)arg1;
	const int *b = (const int *)arg2;

    *res = (*a) + (*b);
}

static void Sum_assignment_int(const void *arg1, const void *arg2, void *result) {
    int *res = (int *)result;
	const int *a = (const int *)arg1;
	const int *b = (const int *)arg2;

    *res += (*a) + (*b);
}

static void Multiplication_int(const void *arg1, const void *arg2, void *result) {
    int *res = (int *)result;
	const int *a = (const int *)arg1;
	const int *b = (const int *)arg2;

    *res = (*a) * (*b);
}

static void Multiplication_assignment_int(const void *arg1, const void *arg2, void *result) {
    int *res = (int *)result;
	const int *a = (const int *)arg1;
	const int *b = (const int *)arg2;

    *res += (*a) * (*b); 
}

static void Zero_int(void *result) {
    int *res = (int *)result;

    *res = 0;
}

static void One_int(void *result) {
    int *res = (int *)result;

    *res = 1;
}

static void Assignmant_int(const void *arg1, void *result) {
    int *res = (int *)result;
	const int *a = (const int *)arg1;

    *res = (*a);
}

static void Print_int(const void *result) {
    int *res = (int *)result;

    printf("%d ", *res);
}

static my_error_type Test_on_int(const char string_user[]) {
	int index_string_user = 0;
    bool presence_minus_sign = 0;
	char test_all_digit = '1', test_for_size = '1';

    const short max_size_int = 10;
    const char max_int[MAX_SIZE_INT_ARRAY] = "2147483648";

	if (string_user[0] == '-') {
		presence_minus_sign ++;
	}
	index_string_user += presence_minus_sign;

	while (string_user[index_string_user] != '\0' && index_string_user <= (max_size_int + presence_minus_sign)) {
		if (isdigit(string_user[index_string_user]) == 0) {
			test_all_digit = '0';
			break;
		}
		if (test_for_size == '1' && string_user[index_string_user] > max_int[index_string_user - presence_minus_sign]) {
			test_for_size = '0';
		}
		if (test_for_size == '1' && string_user[index_string_user] < max_int[index_string_user - presence_minus_sign]) {
			test_for_size = '2';
		}
		index_string_user ++;
	}
    
	if (index_string_user == (max_size_int + presence_minus_sign) && test_for_size != '2') {
		printf("Вы ввели слишком большое число.\n");
		return 0;
	}
	else if (test_all_digit == '0') {
		printf("Вы ввели не число, либо вы ввели его некорректно.\n");
		return 0;
	}
	else if (index_string_user > (max_size_int + presence_minus_sign)) {
		printf("Вы ввели слишком большое число.\n");
		return 0;
	}
	else {
		return 1;
	}    
} //Test_on_int

static my_error_type Input_int(void *arg) {
    int *number = (int *)arg;
    char str_from_enter[12];

    printf("Введите число, принадлежащий множеству целых чисел: ");
    scanf(" %11s", str_from_enter);
    if ((Test_on_int(str_from_enter)) == 0) {
        printf("Попробуйте ещë раз ввести команду.\n");
        return 0;
    }

    *number = (int)strtoul(str_from_enter, NULL, 10);

    return 1;
}

static my_error_type Equality_test_int(const void *arg1, const void *arg2) {
	const int *a = (const int *)arg1;
	const int *b = (const int *)arg2;

    if (*a == *b) {
        return 1;
    }
    else {
        return 0;
    }
}

static type_info TYPE_OF_INT = {
    .type_size = sizeof(int),
    .assignmant = Assignmant_int,
    .zero = Zero_int,
    .one = One_int,
    .print = Print_int,
    .input = Input_int,
    .sum = Sum_int,
    .sum_assignment = Sum_assignment_int,
    .multiplication = Multiplication_int,
    .multiplication_assignment = Multiplication_assignment_int,
    .equality_test = Equality_test_int,
};

const type_info *Get_type_int() {
    return &TYPE_OF_INT;
}