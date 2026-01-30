#include "./utils.h"

//definign the value of an exponent
int get_exp(my_decimal value){
    uint32_t exp = (value.bits[3] & 0x00FF0000) >> 16;
    return exp;
}

//setting value of an exponent
void set_exp(my_decimal *value, int exp){
    uint32_t sign = value->bits[3] & 0x80000000;
    value->bits[3] = sign | ((exp & 0xFF) << 16);
}