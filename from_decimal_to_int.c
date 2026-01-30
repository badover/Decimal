#include <stdio.h>
#include <math.h>

#include "my_decimal.h"

int from_decimal_to_int(my_decimal src, int *dst){
    *dst = 0;
    int exp = get_exp(src);
    set_exp(&src, 0);
    for (int i = 0; i < exp; i++){
        div_10(&src);
    }
    *dst = src.bits[0];
    return DECIMAL_OK;
}

