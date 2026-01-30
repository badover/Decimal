#include "my_decimal.h"

int is_greater_or_equal(my_decimal value_1, my_decimal value_2){
    return is_greater(value_1, value_2) || is_equal(value_1, value_2);
}