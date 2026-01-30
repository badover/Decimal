#include "./utils.h"

void normalization(my_decimal *value_1, my_decimal *value_2) {
	int exp_1 = get_exp(*value_1);
	int exp_2 = get_exp(*value_2);
	if (exp_1 != exp_2) {
		int min_exp, max_exp;
		my_decimal *to_increase;
		my_decimal *to_decrease;

		if (exp_1 < exp_2){
            min_exp = exp_1;
            max_exp = exp_2;
            to_increase = value_1; 
            to_decrease = value_2;
        } else {
            min_exp = exp_2;
            max_exp = exp_1;
            to_increase = value_2; 
            to_decrease = value_1;
        }
        set_exp(to_increase, 0);
        set_exp(to_decrease, 0);

        while(min_exp < max_exp) {
            // multiply to_increase by 10
            to_increase->bits[0] *= 10;
            min_exp++;
        }

	}

}