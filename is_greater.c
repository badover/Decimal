#include "my_decimal.h"


int is_greater(my_decimal value_1, my_decimal value_2){
    int result = FALSE;

    int is_val1_negative = get_sign(value_1);
    int is_val2_negative = get_sign(value_2);

    if ((is_zero(value_1) && is_zero(value_2)) ||
        (is_val1_negative && !is_val2_negative)) {
            result = FALSE;
        } else if(!is_val1_negative && is_val2_negative){
            result = TRUE;
        }else {
            normalization(&value_1, &value_2);
            for (int i = 2; i >= 0; i--){
                if (value_1.bits[i] > value_2.bits[i]){
                    result = is_val1_negative ? FALSE : TRUE;
                    break;
                } else if (value_1.bits[i] < value_2.bits[i]){
                    result = is_val1_negative ? TRUE : FALSE;
                    break;
                }
            }
        }
        return result;
}
