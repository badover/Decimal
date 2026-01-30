#include "./utils.h"

void set_positive(my_decimal *num) {num->bits[3] &= !(0x0000000);}