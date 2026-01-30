#include "./utils.h"

int get_sign(my_decimal num){
    return (num.bits[3] & 0x80000000) ? 1 : 0;
}

bool is_negative(my_decimal num){
    return get_sign(num) == 1;
}

bool is_positive(my_decimal num){
    return get_sign(num) == 0;
}