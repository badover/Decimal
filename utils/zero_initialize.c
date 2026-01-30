#include "./utils.h"

//initiliazing with zeros
void zero_initialize(my_decimal *value){
    for (int i =0; i < 4; ++i) value->bits[i] = 0;
}