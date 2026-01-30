#include "my_decimal.h"

int simple_decimal_add(my_decimal value_1, my_decimal value_2, my_decimal *result){
    zero_initialize(result);
    int ret = 0;
    int carry = 0;
    for (int i = 0; i < 3; i++) {
        long long sm = (long long)value_1.bits[i] + (long long)value_2.bits[i] + (long long)carry;
        if (sm > (pow(2, 32) -1 )){
            carry = 1;
            sm = sm - (pow(2, 32));
        } else {
            carry = 0;
        }
        result->bits[i] = (unsigned int)sm;
    }
    int exp = get_exp(value_1);
    if (carry == 1 && exp == 0){
        ret = DECIMAL_CALC_ERROR;
    } else if (carry == 1 && exp > 0){
        // TODO: handle carry with exponent
        ret = DECIMAL_CALC_ERROR;
    }
    return ret;
}

int my_add(my_decimal value_1, my_decimal value_2, my_decimal *result){
    int original_exp = (get_exp(value_1) > get_exp(value_2)) ? get_exp(value_1) : get_exp(value_2);
    normalization(&value_1, &value_2);


    zero_initialize(result);
    int ret = 0;

    if (get_sign(value_1) == get_sign(value_2)){
        if (simple_decimal_add(value_1, value_2, result) == 1){
            if (is_negative(value_1)){
                ret = DECIMAL_INF_NEG;
            } else {
                ret = DECIMAL_INF;
            }
        } else {
            //setiing the sign of result
            if (is_negative(value_1)){
                set_negative(result);
            }
            set_exp(result, original_exp);
        }
    } else {
        // if signs are diffrent, we'll make subtraction
        if (is_greater(my_abs_of(value_1), my_abs_of(value_2))){
            simple_decimal_sub(my_abs_of(value_1), my_abs_of(value_2), result);
            if (is_negative(value_1)){
                set_negative(result);
            }
        } else{
            simple_decimal_sub(my_abs_of(value_2), my_abs_of(value_1), result);
            if (is_negative(value_2)){
                set_negative(result);
            }
        }
        set_exp(result, original_exp);
    }
    //if flag was not set:
    if (ret != DECIMAL_OK) zero_initialize(result);
    
    return ret;
}
