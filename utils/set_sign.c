#include "./utils.h"

void set_sign(my_decimal *value, int bit){
    set_bit_at(127, bit, value);   
}