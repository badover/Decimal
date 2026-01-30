#include "my_decimal.h"

my_decimal simple_div(my_decimal value_1, my_decimal value_2, my_decimal *result){
    zero_initialize(result);
    int is_negative_result = get_sign(value_1) ^ get_sign(value_2);
    set_positive(&value_1);
    set_positive(&value_2);
    set_exp(&value_1, 0);
    set_exp(&value_2, 0);
    my_decimal remainder = value_1;
    if(!is_zero(value_1)){
        int old_real_bits = real_bits_amount(value_2);
    
        shift_left(&value_2, 96 - old_real_bits);
        while (real_bits_amount(*result) < 96){
            shift_left(result, 1);
            if (is_greater_or_equal(remainder, value_2)){
                set_bit_at(0, 1, result);
                sub(remainder, value_2, &remainder);
            }
        }
    }
    if (is_negative_result) set_negative(result);
    return remainder;
}

//division by 10
int div_10(my_decimal *value){
    my_decimal ten = {{10, 0, 0, 0}};
    my_decimal remainder = simple_div(*value, ten, value);
    return remainder.bits[0];
}
