#ifndef POLYNOMIAL_H
#define POLYNOMIAL_H

#include "type_info.h"
#include "my_error_type.h"

typedef struct polynomial {
    unsigned int degree;
    const type_info *type;
    void *data;
} polynomial;

typedef unsigned int uint;

my_error_type Create_polynomial(const uint degree_from_user, uint *last_number_P, const type_info *type_from_user, polynomial **m, uint *len_m);
my_error_type Print_P(const uint number_P, const uint last_number_P, const polynomial *m);
void Print_all_P(const uint number_P, const polynomial *m);
my_error_type Delete_P(const uint number_P, uint *last_number_P, polynomial *m);
void Delete_all_P(uint *last_number_P, polynomial *m);
my_error_type Sum_two_P(const uint arg1, const uint arg2,  uint *last_number_P , polynomial **m, uint *len_m);
my_error_type Multiplication_two_P(const uint arg1, const uint arg2,  uint *last_number_P , polynomial **m, uint *len_m);
my_error_type Multiplication_by_scalar(const uint number_1, uint *last_number_P , polynomial **m, uint *len_m);
my_error_type Value_at_point_P(const uint number_1, const uint *last_number_P, const polynomial *m, void **output);
my_error_type Composition_two_P(const uint arg1, const uint arg2, uint *last_number_P, polynomial **m, uint *len_m);

#endif //POLYNOMIAL_H