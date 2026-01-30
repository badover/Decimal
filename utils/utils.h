#ifndef UTILS_H
#define UTILS_H

#include "../my_decimal.h"

void set_positive(my_decimal *num);
void set_negative(my_decimal *num);

bool is_zero(my_decimal value);

// function of simplification
int get_exp(my_decimal value);
void normalization(my_decimal *value_1, my_decimal *value_2);
int real_bits_amount(my_decimal value);
int shift_left(my_decimal *value, int position);
int shift_right(my_decimal *number, int position);

my_decimal my_abs_of(my_decimal value);
void simple_decimal_sub(my_decimal value_1, my_decimal value_2, my_decimal *result);
void set_scale(my_decimal *num, int scale);

int get_sign(my_decimal num);
bool is_negative(my_decimal num);
bool is_positive(my_decimal num);

int get_bit_from(int index, my_decimal value);
void set_bit_at(int index, int bit, my_decimal *value);
void copy_bits(my_decimal src, my_decimal *dst);

void zero_initialize(my_decimal *value);

void set_sign(my_decimal *value, int bit);

// int get_exp(my_decimal *value);
void set_exp(my_decimal *value, int exp);

int div_10(my_decimal *value);

#endif