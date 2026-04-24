#include <stdio.h>     
#include <stdlib.h>
#include <string.h>
#include "polynomial.h"

#define ADDRESS(arg, i) \
((arg).data + (i) * (arg).type -> type_size)

#define MAX(u,v) (u)>(v)?(u):(v)
#define MIN(u,v) (u)<(v)?(u):(v)

static my_error_type Test_for_existence(const unsigned int a, const unsigned int b) {
    if (a >= b) {
        printf("Такого номера в многочлене пока нет. Попробуйте ещë раз.\n");
        return 0;
    }
    return 1;
}

static void Zero_P(polynomial a) {
    for (unsigned int index_a = 0; index_a <= (a.degree); index_a ++) {
        a.type -> zero(ADDRESS(a, index_a));
    }
}

my_error_type Create_polynomial(const uint degree_from_user, uint *last_number_P, const type_info *type_from_user, polynomial **m, uint *len_m) { 
    if (*last_number_P == *len_m) {
        polynomial *new_m = (polynomial *)malloc(2 * (*len_m) * sizeof(polynomial));
        if (!new_m) {
            printf("Ошибка перераспределения памяти.\n");
            return -1;
        }
        memcpy(new_m, *m, (*len_m) * sizeof(polynomial));
        (*len_m) *= 2;
        free(*m);
        *m = new_m;
    }

    (*m)[*last_number_P].degree = degree_from_user;
    (*m)[*last_number_P].type = type_from_user;
    (*m)[*last_number_P].data = malloc((degree_from_user + 1) * ((*m)[*last_number_P].type -> type_size));
    if (!((*m)[*last_number_P].data)) {
    	printf("Извините, произошла ошибка. Возможно, проблемы с оперотивной памятью. Попробуйте снова запустить программу.\n");
        return -1;
    }
    Zero_P((*m)[*last_number_P]);

    (*last_number_P) ++;
    return 1;
} //Create_polynomial

my_error_type Print_P(const uint number_P, const uint last_number_P, const polynomial *m) {
    if ((Test_for_existence(number_P, last_number_P)) == 0) {
        return 0;
    }

    polynomial a = m[number_P];

    for(unsigned int index_a = 0; index_a <= (a.degree); index_a ++) {
        a.type -> print(ADDRESS(a, index_a));
    }
    printf("\n");
    return 1;
}

void Print_all_P(const uint last_number_P, const polynomial *m) {
    for(unsigned int number_P = 0; number_P < last_number_P; number_P ++) {
        for(unsigned int index_number_P = 0; index_number_P <= (m[number_P].degree); index_number_P ++) {
            m[number_P].type -> print(ADDRESS(m[number_P], index_number_P));
        } 
        printf("\n");
    }
}

my_error_type Delete_P(const uint number_P, uint *last_number_P, polynomial *m) {
    if ((Test_for_existence(number_P, *last_number_P)) == 0) {
        return 0;
    }
    free(m[number_P].data);
    m[number_P].degree = 0;
    m[number_P].type = NULL;
    for (unsigned int index_number_P = number_P; index_number_P < *last_number_P - 1; index_number_P ++) {
        m[index_number_P] = m[index_number_P + 1];
    }
    (*last_number_P) --;
    return 1;
}

void Delete_all_P(uint *last_number_P, polynomial *m) {
    for (unsigned int index_last_number_P = 0; index_last_number_P < *last_number_P; index_last_number_P ++) {
        free(m[index_last_number_P].data);
    }
    *last_number_P = 0;
}

my_error_type Sum_two_P(const uint number1, const uint number2, uint *last_number_P , polynomial **m, uint *len_m) {
    if ((Test_for_existence(number1, *last_number_P)) == 0) {
        return 0;
    }
    if ((Test_for_existence(number2, *last_number_P)) == 0) {
        return 0;
    }

    polynomial a = (*m)[number1];
    polynomial b = (*m)[number2];

    if (((*m)[number1].degree) <= ((*m)[number2].degree)) {
        b = (*m)[number1];
        a = (*m)[number2];
    }
    

    if (a.type != b.type) {
        printf("Ошибка. Эти два многочлена складывать нельзя! У них разные типы данных.\n");
        return 0;
    }

    const unsigned int min_degree = MIN(a.degree, b.degree);
    const unsigned int max_degree = MAX(a.degree, b.degree);

    if ((Create_polynomial(max_degree, last_number_P, a.type, m, len_m)) == -1) {
    	return -1;
    }

    for (unsigned int i_new_P = 0; i_new_P < (max_degree - min_degree); i_new_P ++) { // i = index
        a.type -> assignmant(ADDRESS(a, i_new_P), ADDRESS((*m)[*last_number_P - 1], i_new_P));
    }
    for (unsigned int i_new_P = (max_degree - min_degree); i_new_P <= max_degree; i_new_P ++) {
        a.type -> sum(ADDRESS(a, i_new_P), ADDRESS(b, i_new_P - (max_degree - min_degree)), ADDRESS((*m)[*last_number_P - 1], i_new_P));
    }
    return 1;
} //Sum_two_P

my_error_type Multiplication_two_P(const uint number1, const uint number2, uint *last_number_P , polynomial **m, uint *len_m) {
    if ((Test_for_existence(number1, *last_number_P)) == 0) {
        return 0;
    }
    if ((Test_for_existence(number2, *last_number_P)) == 0) {
        return 0;
    }

    const polynomial a = (*m)[number1];
    const polynomial b = (*m)[number2];

    if (a.type != b.type) {
        printf("Ошибка. Эти два многочлена умножать нельзя! У них разные типы данных.\n");
        return 0;
    }

    unsigned int new_degree = (a.degree) + (b.degree);

    if ((Create_polynomial(new_degree, last_number_P, a.type, m, len_m)) == -1) {
    	return -1;
    }
    
    for (unsigned int i_a = 0; i_a <= (a.degree); i_a ++) { // i = index
        for (unsigned int i_b = 0; i_b <= (b.degree); i_b ++) {
            a.type -> multiplication_assignment(ADDRESS(a, i_a), ADDRESS(b, i_b), ADDRESS((*m)[*last_number_P - 1], i_a + i_b));
        }
    }

    return 1;
} //Multiplication_two_P

my_error_type Multiplication_by_scalar(const uint number1, uint *last_number_P , polynomial **m, uint *len_m) {
    if ((Test_for_existence(number1, *last_number_P)) == 0) {
        return 0;
    }

    const polynomial a = (*m)[number1];
    void *scalar_from_enter = malloc(a.type -> type_size);

    printf("Введите множитель, то есть \n");
    if (!(a.type -> input(scalar_from_enter))) {
        return 0;
    }

    if ((Create_polynomial(a.degree, last_number_P, a.type, m, len_m)) == -1) {
    	return -1;
    }
    
    for (unsigned int index_a = 0; index_a <= (a.degree); index_a ++) {
        a.type -> multiplication(ADDRESS(a, index_a), scalar_from_enter, ADDRESS((*m)[*last_number_P - 1], index_a));

    }
    free(scalar_from_enter);
    return 1;
}

my_error_type Value_at_point_P(const uint number1, const uint *last_number_P, const polynomial *m, void **output) {
    if ((Test_for_existence(number1, *last_number_P)) == 0) {
        return 0;
    }

    const polynomial a = m[number1];
    void *x = malloc(a.type -> type_size); // P(x)
    void *result = malloc(a.type -> type_size);
    void *number_from_enter = malloc(a.type -> type_size);

    printf("Введите аргумент, то есть \n");
    if ((a.type -> input(number_from_enter)) == 0) {
        return 0;
    }

    a.type -> one(x);
    a.type -> zero(result);
	
	for (unsigned int index_a = 0; index_a <= (a.degree); index_a ++) {
        a.type -> multiplication_assignment(ADDRESS(a, (a.degree) - index_a), x, result);
        a.type -> multiplication(number_from_enter, x, x);
    }

    *output = result;
    free(x);
    free(number_from_enter);
    return 1;
}

my_error_type Composition_two_P(const uint number1, const uint number2, uint *last_number_P , polynomial **m, uint *len_m) {
    if ((Test_for_existence(number1, *last_number_P)) == 0) {
        return 0;
    }
    if ((Test_for_existence(number2, *last_number_P)) == 0) {
        return 0;
    }

    const polynomial a = (*m)[number1];
    const polynomial b = (*m)[number2];

    if (a.type != b.type) {
        printf("Ошибка. К этим двум многочленам нельзя применять композицию! У них разные типы данных.\n");
        return 0;
    }

    unsigned int new_degree = (a.degree) * (b.degree);

    if ((Create_polynomial(new_degree, last_number_P, a.type, m, len_m)) == -1) {
    	return -1;
    }
    if (!(Create_polynomial(new_degree, last_number_P, a.type, m, len_m)) == -1) {
    	return -1;
    }
    
    a.type -> sum(ADDRESS(a, a.degree), ADDRESS((*m)[*last_number_P - 2], new_degree), ADDRESS((*m)[*last_number_P - 2], new_degree));    
    
    if ((a.degree) >= 1) {
    	if ((Sum_two_P(number2, *last_number_P - 1, last_number_P , m, len_m)) == -1) {
    		return -1;
    	}

    	for (unsigned int i_b = 0; i_b <= (b.degree); i_b ++) { // i = index
            a.type -> multiplication_assignment(ADDRESS((*m)[*last_number_P - 1], (new_degree - i_b)), ADDRESS(a, (a.degree - 1)), ADDRESS((*m)[*last_number_P - 3], (new_degree - i_b)));
    	}

    	for (unsigned int i_b = 0; i_b <= (b.degree); i_b ++) {
            a.type -> assignmant(ADDRESS((*m)[*last_number_P - 1], new_degree - i_b), ADDRESS((*m)[*last_number_P - 2], new_degree - i_b));
        }

        Zero_P((*m)[*last_number_P - 1]);
    }

    for (unsigned int i_a = 2; i_a <= (a.degree); i_a ++) { // i = index
        for (unsigned int i_new_P = 0; i_new_P <= ((i_a - 1) * (b.degree)); i_new_P ++) {
            for (unsigned int i_b = 0; i_b <= (b.degree); i_b ++) {
                a.type -> multiplication_assignment(ADDRESS((*m)[*last_number_P - 2], new_degree - i_new_P), ADDRESS(b, (b.degree) - i_b), ADDRESS((*m)[*last_number_P - 1], new_degree - (i_b + i_new_P)));
            }
        }

        for (unsigned int i_new_P = 0; i_new_P <= (i_a * (b.degree)); i_new_P ++) {
            a.type -> multiplication_assignment(ADDRESS((*m)[*last_number_P - 1], new_degree - i_new_P), ADDRESS(a, (a.degree) - i_a), ADDRESS((*m)[*last_number_P - 3], new_degree - i_new_P));

    	}

        for (unsigned int i_new_P = 0; i_new_P <= (i_a * (b.degree)); i_new_P ++) {
            a.type -> assignmant(ADDRESS((*m)[*last_number_P - 1], new_degree - i_new_P), ADDRESS((*m)[*last_number_P - 2], new_degree - i_new_P));
        }

    	Zero_P((*m)[*last_number_P - 1]);
    }

    Delete_P(*last_number_P - 1, last_number_P, *m);
    Delete_P(*last_number_P - 1, last_number_P, *m);
} //Composition_for_int