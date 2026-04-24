#ifndef MY_ERROR_TYPE_H
#define MY_ERROR_TYPE_H

typedef enum {
    module_success = 1,
    module_error_due_to_user = 0,
    module_error_due_to_insuffient_memory = -1,
} my_error_type;

#endif //MY_ERROR_TYPE_H