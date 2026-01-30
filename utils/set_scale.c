#include "./utils.h"

void set_scale(my_decimal *num, int scale){
    if (scale < 0) scale = 0;
    if (scale > 28) scale = 28;

    num->bits[3] &= ~(0xFF << 16); // Clear current scale bits

    num->bits[3] |= (scale & 0xFF) << 16; // Set new scale bits
}