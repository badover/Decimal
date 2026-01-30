#ifndef SRC_DECIMAL_H
#define SRC_DECIMAL_H
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    unsigned int bits[4];
} my_decimal;

/*
bit[0] bit[1] bit[2]
bit[3]
0-15 not used, elder == 0
16-23 showing the degree from 0-28
24-30 not used == 0
31 0 == +, 1 == -
         
*/

#include "utils/utils.h"

//Arithmetic operations
int my_add(my_decimal value_1, my_decimal value_2, my_decimal *result);
int sub(my_decimal value_1, my_decimal value_2, my_decimal *result);
int mul(my_decimal value_1, my_decimal value_2, my_decimal *result);
int div(my_decimal value_1, my_decimal value_2, my_decimal *result);

int is_greater_or_equal(my_decimal value_1, my_decimal value_2);
int is_greater(my_decimal value_1, my_decimal value_2);
int is_equal(my_decimal value_1, my_decimal value_2);

//Arithemtic operation constants
#define DECIMAL_OK 0
#define DECIMAL_INF 1
#define DECIMAL_INF_NEG 2
#define DECIMAL_ZERO_DIV 3

//other functions constants
#define DECIMAL_CALC_ERROR 1
#define TRUE 1
#define FALSE 0

//convertors and parsers constants
#define DECIMAL_VONVERT_ERROR 1

#endif // DECIMAL_H