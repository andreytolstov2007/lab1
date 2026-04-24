#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>
#include "functions_user.h"

#define MAX_SIZE_INT_ARRAY 11
#define MAX_SIZE_UINT_ARRAY 11

void Helper() {
    printf("Индексация многочленов начинается с 1!\n");
    printf("Если ввести слишком много значений через пробел, то они будут автоматически удалены.\n");
    printf("Ввод type - показывает, какие есть типы данных.\n");
    printf("Ввод test - программа проводит тест и завершает работу программы!\n");
    printf("Ввод 1 - добавление многочлена.\n");
    printf("Ввод 2 - показывает многочлен, номер которого будет указан.\n");
    printf("Ввод 3 - показывает все многочлены.\n");
    printf("Ввод 4 - удаляет многочлен, номер которого будет указан.\n");
    printf("Ввод 5 - удаляет все многочлены.\n");
    printf("Ввод 6 - складывает соответствующие координаты двух многочленов, создавая новый.\n");
    printf("Ввод 7 - умножает два многочлена, создавая новый.\n");
    printf("Ввод 8 - умножает каждый коэффициент многочлена на скаляр, создавая новый многочлен.\n");
    printf("Ввод 9 - выводит значение для заданного значения аргумента.\n");
    printf("Ввод 10 - применяет композицию к двум многоочленам, номера которых будет указаны.\n");
    printf("Ввод 0 - завершение работы программы.\n");
}

void Help_type() {
    printf("Ввод Q - вещественный тип данных.\n");
    printf("Ввод Z - целочисленный тип данных.\n");
}

static my_error_type Test_on_unsigned_int(const char string_user[]) {
    int index_string_user = 0;
    char test_all_digit = '1', test_for_size = '1';

    const short max_size_uint = 10;
    const char max_uint[MAX_SIZE_UINT_ARRAY] = "4294967296";

    while (string_user[index_string_user] != '\0' && index_string_user <= max_size_uint) {
        if (isdigit(string_user[index_string_user]) == 0) {
            test_all_digit = '0';
            break;
        }
        if (test_for_size == '1' && string_user[index_string_user] > max_uint[index_string_user]) {
            test_for_size = '0';
        }
        if (test_for_size == '1' && string_user[index_string_user] < max_uint[index_string_user]) {
            test_for_size = '2';
        }
        index_string_user ++;
    }
    if (index_string_user == max_size_uint && test_for_size != '2') {
        printf("Вы ввели слишком большое число.\n");
        return 0;
    }
    else if (test_all_digit == '0') {
        printf("Либо вы ввели не число, либо вы его ввели некорректно.\n");
        return 0;
    }
    else if (index_string_user > max_size_uint) {
        printf("Вы ввели слишком большое число.\n");
        return 0;
    }
    else {
        return 1;
    }
}

my_error_type Assignment_U_int_with_test(unsigned int *number) {
    char str_from_enter[12];
    scanf(" %11s", str_from_enter);
    if ((Test_on_unsigned_int(str_from_enter)) == 0) {
        printf("Попробуйте ещë раз ввести команду.\n");
        return 0;
    }
    *number = (unsigned int)strtoul(str_from_enter, NULL, 10);
    return 1;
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

my_error_type Assignment_int_with_test(int *number) {
    char str_from_enter[12];
    scanf(" %11s", str_from_enter);
    if ((Test_on_int(str_from_enter)) == 0) {
        printf("Попробуйте ещë раз ввести команду.\n");
        return 0;
    }
    *number = (int)strtoul(str_from_enter, NULL, 10);
    return 1;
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

my_error_type Assignment_double_with_test(double *number) {
    char str_from_enter[324];
    scanf(" %323s", str_from_enter);
    if ((Test_on_double(str_from_enter)) == 0) {
        printf("Попробуйте ещë раз ввести команду.\n");
        return 0;
    }
    *number = strtod(str_from_enter, NULL);
    return 1;
} 