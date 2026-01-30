#include "./utils.h"


int get_bit_from(int index, my_decimal value){
    int i = index / 32; //index of an element of massive bits
    int pos = index % 32; //position of byte in current element
    return ((value.bits[i]) & (1 << pos)) ? 1 : 0;
}

/*
decimal 96 bit mantics bit[1] bit[2]
32 service data bit[3]
in total 128 0-127 

*/

// set bit by index 
void set_bit_at(int index, int bit, my_decimal *value){
    int i = index / 32;
    int pos = index % 32;
    if (bit == 1)
        value->bits[i] |= (1 << pos);
    else 
        value->bits[i] &= ~(1 << pos);
}

void copy_bits(my_decimal src, my_decimal *dst){
    for (int i = 0; i < 4; i++){
        dst->bits[i] = src.bits[i];
    }
}

bool is_zero(my_decimal value){
    for (int i = 0 ; i < 3; i++){
        if(value.bits[i] != 0){
            return false;
        }
    }
    return true;
}

// shift of sign to the left
int shift_left(my_decimal *value, int position) {
    my_decimal shifted;
    zero_initialize(&shifted);
    int flag = 0;
    if (position != 0 && !is_zero(*value)){
        for (int i = 96 - position; i < 96; i++){
            if (get_bit_from(i, *value)){
                flag = 1;
            }
        }
        if (!flag){
            for (int i = 0; i < 96 - position; i++){
                int bit = get_bit_from(i, *value);
                set_bit_at(i + position, bit, &shifted);
            }
            copy_bits(shifted, value);
        }
    }
    return flag;
}



int shift_right(my_decimal *number, int position){
    my_decimal shifted;
    zero_initialize(&shifted);
    if (position != 0 && !is_zero(*number)){
        for (int i = 95; i >= position; i--){
            int bit = get_bit_from(i, *number);
            set_bit_at(i - position, bit, &shifted);
        }
    }
    copy_bits(shifted, number);
    return 0;
}

int real_bits_amount(my_decimal value){
    int real_bits = 96;
    while(real_bits > 0 && get_bit_from(real_bits -1, value) == 0){
        real_bits--;
    }
    return real_bits;
}