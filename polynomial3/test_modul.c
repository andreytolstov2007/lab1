#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "polynomial.h"
#include "type_int.h"
#include "type_double.h"
#include "functions_user.h"

#define ADDRESS_ARITHMETIC(arg, i) \
((char *)(arg).data + (i) * (arg).type -> type_size)

static void Test_Assignment_U_int_with_test(const int y) {
    unsigned int x;
    assert(Assignment_U_int_with_test(&x) == y);
}

static void Test_Assignment_int_with_test(const int y) {
    int x;
    assert(Assignment_int_with_test(&x) == y);
}

static void Test_Assignment_double_with_test(const int y) {
    double x;
    assert(Assignment_double_with_test(&x) == y);
}

static void Test_Print_P_1(const unsigned int number_P, const unsigned int last_number_P, const  polynomial *m) {
    FILE *temp = tmpfile();
    FILE *old_stdout = stdout;

    stdout = temp;

    Print_P(number_P, last_number_P, m);

    stdout = old_stdout;

    fseek(temp, 0, SEEK_SET);
    char buffer[100];
    fgets(buffer, sizeof(buffer), temp);
    assert(strcmp(buffer, "5 4 3 \n") == 0);
    fclose(temp);
}

static void Test_Create_polynomial(const unsigned int degree, unsigned int *i, const type_info *type, polynomial **m, unsigned int *len_m) {
    if (Create_polynomial(degree, i, type, m, len_m) == 0) {
        return;
    }

    for (int j = 0; j < degree; j++) {
        assert(((int *)(*m)[*i - 1].data)[j] == 0);
    }
}

static void Test_coefficients_int(const unsigned int degree, unsigned int i, const polynomial *m, const int result[]) {
    for (int j = 0; j <= degree; j++) {
        memcpy(ADDRESS_ARITHMETIC(m[i - 1], j), result + j, m[i - 1].type -> type_size);
    }
    for (int j = 0; j <= degree; j++) {
        assert(((int *)(m)[i - 1].data)[j] == result[j]);
    }
}

static void Test_coefficients_double(const unsigned int degree, unsigned int i, const polynomial *m, const double result[]) {
    for (int j = 0; j <= degree; j++) {
        memcpy(ADDRESS_ARITHMETIC(m[i - 1], j), result + j, m[i - 1].type -> type_size);
    }

    for (int j = 0; j <= degree; j++) {
        assert(((double *)(m)[i - 1].data)[j] == result[j]);
    }
}

static void Test_Sum_two_P(const unsigned int number_1, const unsigned int number_2, unsigned int *last_number_P, polynomial **m, unsigned int *len_m, const void *result) {
    Sum_two_P(number_1, number_2, last_number_P , m, len_m);

    for (int j = 0; j < (*m)[*last_number_P - 1].degree; j++) {
        assert(((*m)[*last_number_P - 1].type -> equality_test(ADDRESS_ARITHMETIC((*m)[*last_number_P - 1], j), result + j * ((*m)[*last_number_P - 1].type -> type_size))) == 1);
    }
}

static void Test_Sum_two_P_error(const unsigned int number_1, const unsigned int number_2, unsigned int *last_number_P, polynomial **m, unsigned int *len_m) {
    assert(Sum_two_P(number_1, number_2, last_number_P , m, len_m) == 0);
}

static void Test_Multiplication_two_P(const unsigned int number_1, const unsigned int number_2, unsigned int *last_number_P , polynomial **m, unsigned int *len_m, const void *result) {
    Multiplication_two_P(number_1, number_2, last_number_P, m, len_m);

    for (int j = 0; j < (*m)[*last_number_P - 1].degree; j++) {
        assert(((*m)[*last_number_P - 1].type -> equality_test(ADDRESS_ARITHMETIC((*m)[*last_number_P - 1], j), result + j * ((*m)[*last_number_P - 1].type -> type_size))) == 1);
    }
}

static void Test_Multiplication_two_P_error(const unsigned int number_1, const unsigned int number_2, unsigned int *last_number_P , polynomial **m, unsigned int *len_m) {
    assert(Multiplication_two_P(number_1, number_2, last_number_P, m, len_m) == 0);
}

static void Test_Multiplication_by_scalar(const unsigned int number_1, unsigned int *last_number_P , polynomial **m, unsigned int *len_m, const void *result) {
    Multiplication_by_scalar(number_1, last_number_P, m, len_m);

    for (int j = 0; j < (*m)[*last_number_P - 1].degree; j++) {
        assert(((*m)[*last_number_P - 1].type -> equality_test(ADDRESS_ARITHMETIC((*m)[*last_number_P - 1], j), result + j * ((*m)[*last_number_P - 1].type -> type_size))) == 1);
    }
}

static void Test_Multiplication_by_scalar_error(const unsigned int number_1, unsigned int *last_number_P , polynomial **m, unsigned int *len_m) {
    assert(Multiplication_by_scalar(number_1, last_number_P, m, len_m) == 0);
}

static void Test_Composition_two_P(const unsigned int number_1, const unsigned int number_2, unsigned int *last_number_P , polynomial **m, unsigned int *len_m, const void *result) {
    Composition_two_P(number_1, number_2, last_number_P, m, len_m);

    for (int j = 0; j < (*m)[*last_number_P - 1].degree; j++) {
        assert(((*m)[*last_number_P - 1].type -> equality_test(ADDRESS_ARITHMETIC((*m)[*last_number_P - 1], j), result + j * ((*m)[*last_number_P - 1].type -> type_size))) == 1);
    }
}

static void Test_Composition_two_P_error(const unsigned int number_1, const unsigned int number_2, unsigned int *last_number_P , polynomial **m, unsigned int *len_m) {
    assert(Composition_two_P(number_1, number_2, last_number_P, m, len_m) == 0);
}

static void Test_Value_at_point_P(const unsigned int number_1, const unsigned int *last_number_P, const polynomial *m, void **digit, const void *result) {
    Value_at_point_P(number_1, last_number_P, m, digit);

    assert((m[*last_number_P - 1].type -> equality_test(*digit, result)) == 1);
}

static void Test_Value_at_point_P_error(const unsigned int number_1, const unsigned int *last_number_P, const polynomial *m, void **digit) {
    assert(Value_at_point_P(number_1, last_number_P, m, digit) == 0);
}

int Test() {
    freopen("test_input.txt", "r", stdin);

    unsigned int number_P = 0; //послеедний номер многочлена на данный момент
    unsigned int len_m = 2; // длина массива m
    polynomial *m = (polynomial *)malloc(len_m * sizeof(polynomial));

    for (int i = 0; i < 2; i++)  {
        Test_Assignment_U_int_with_test(1);
    }
    for (int i = 0; i < 4; i++)  {
        Test_Assignment_U_int_with_test(0);
    }

    for (int i = 0; i < 3; i++)  {
        Test_Assignment_int_with_test(1);
    }
    for (int i = 0; i < 3; i++)  {
        Test_Assignment_int_with_test(0);
    }

    for (int i = 0; i < 3; i++)  {
        Test_Assignment_double_with_test(1);
    }
    for (int i = 0; i < 2; i++)  {
        Test_Assignment_double_with_test(0);
    }

    Print_all_P(number_P, m);
    int numbers1[] = {5, 4, 3};
    Test_Create_polynomial(2, &number_P, Get_type_int(), &m, &len_m);
    Test_coefficients_int(2, number_P, m, numbers1);

    int numbers2[] = {1, -2, 3, 5};
    Test_Create_polynomial(3, &number_P, Get_type_int(), &m, &len_m);
    Test_coefficients_int(3, number_P, m, numbers2);

    double numbers3[] = {1, -2.5, 3.2, 5.4};
    Test_Create_polynomial(3, &number_P, Get_type_double(), &m, &len_m);
    Test_coefficients_double(3, number_P, m, numbers3);
    
    double numbers4[] = {1, 3.5};
    Test_Create_polynomial(1, &number_P, Get_type_double(), &m, &len_m);
    Test_coefficients_double(1, number_P, m, numbers4);
    
    int numbers5[] = {1, 3, 7, 8};
    Test_Sum_two_P(0, 1, &number_P, &m, &len_m, numbers5);

    double numbers6[] = {1, -2.5, 4.2, 8.9};
    Test_Sum_two_P(2, 3, &number_P, &m, &len_m, numbers6);

    int numbers7[] = {5, -6, 10, 31, 29, 15};
    Test_Multiplication_two_P(0, 1, &number_P , &m, &len_m, numbers7);

    double numbers8[] = {1, 1, -5.55, 16.6, 18.9};
    Test_Multiplication_two_P(2, 3, &number_P , &m, &len_m, numbers8);

    int numbers9[] = {10, 8, 6};
    Test_Multiplication_by_scalar(0, &number_P , &m, &len_m, numbers9);

    double numbers10[] = {2, -5, 6.4, 10.8};
    Test_Multiplication_by_scalar(2, &number_P , &m, &len_m, numbers10);

    int numbers11[] = {125, 300, 415, 344, 202, 72, 23};
    Test_Composition_two_P(1, 0, &number_P , &m, &len_m, numbers11);

    double numbers12[] = {1, 8, 22.45, 28.85};
    Test_Composition_two_P(2, 3, &number_P , &m, &len_m, numbers12);

    void *digit1;
    int *result1;
    *result1 = 12;
    Test_Value_at_point_P(0, &number_P, m, &digit1, result1);
    free(digit1);

    void *digit2;
    double *result2;
    *result2 = 7.5;
    Test_Value_at_point_P(3, &number_P, m, &digit2, result2);
    free(digit2);

    Test_Print_P_1(0, number_P, m);

    Test_Sum_two_P_error(100, 1, &number_P, &m, &len_m);
    Test_Sum_two_P_error(-9, 0, &number_P, &m, &len_m);
    Test_Sum_two_P_error(100, 0, &number_P, &m, &len_m);
    Test_Sum_two_P_error(1, 3, &number_P, &m, &len_m);

    Test_Multiplication_two_P_error(100, 1, &number_P, &m, &len_m);
    Test_Multiplication_two_P_error(-9, 0, &number_P, &m, &len_m);
    Test_Multiplication_two_P_error(100, 0, &number_P, &m, &len_m);
    Test_Multiplication_two_P_error(1, 3, &number_P, &m, &len_m);

    fclose(stdin);
    Delete_all_P(&number_P, m);
    free(m);

    return 0;
}