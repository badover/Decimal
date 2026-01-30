#include "my_decimal.h"

int sub(my_decimal value_1, my_decimal value_2, my_decimal *result){
	value_2.bits[3] ^= 0x80000000u;
	return my_add(value_1, value_2, result);
}


void simple_decimal_sub(my_decimal value_1, my_decimal value_2, my_decimal *result){
	zero_initialize(result);
	int borrow = 0; // for stroing the borrowing
	for (int i = 0; i < 3; i++){
		if ((value_1.bits[i] - borrow) < value_2.bits[i]){
			result->bits[i] = pow(2, 32) + value_1.bits[i] - borrow - value_2.bits[i];
			borrow = 1;
		} else {
			result->bits[i] = value_1.bits[i] - borrow - value_2.bits[i];
			borrow = 0;
		}
	}
}