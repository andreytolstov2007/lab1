#ifndef TYPE_INFO_H
#define TYPE_INFO_H

#include <stddef.h>
#include "my_error_type.h"

typedef void(*binary_operation)(const void *arg1, const void *arg2, void *result);
typedef void(*neutral_element)(void *result);

typedef struct type_info {
    size_t type_size;
    void (*assignmant)(const void *arg1, void *result);
    neutral_element zero;
    neutral_element one;
    void (*print)(const void *arg);
    my_error_type (*input)(void *arg); 
    binary_operation sum;
    binary_operation sum_assignment;
    binary_operation multiplication;
    binary_operation multiplication_assignment;
    my_error_type (*equality_test)(const void *arg1, const void *arg2);
} type_info;

#endif //TYPE_INFO_H