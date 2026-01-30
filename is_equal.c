#include "my_decimal.h"

int is_equal(my_decimal value_1, my_decimal value_2){
    return !(is_greater(value_1, value_2)) ||
            is_greater(value_2,value_1);
}