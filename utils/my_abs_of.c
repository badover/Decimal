#include "./utils.h"

my_decimal my_abs_of(my_decimal value){
    my_decimal abs_value = value;
    set_positive(&abs_value);
    return abs_value;
}