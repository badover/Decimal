#include "./utils.h"

void set_negative(my_decimal *num){
    num->bits[3] |= (unsigned int)0x80000000;
}