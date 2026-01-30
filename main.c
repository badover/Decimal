#include "stdio.h"
#include "my_decimal.h"

int main(){
    my_decimal a = {{10, 0, 0, 0}};
    my_decimal b = {{20, 0, 0, 0}};

    set_scale(&a, 2); //a 10 * 10^2-2 = 0.10
    set_scale(&b, 2); //b 20 * 10^2-2 = 0.20

    my_decimal result;
    int status = my_add(a, b, &result); // result = a + b

    if (status == 0) {
        int exp = get_exp(result);
        printf("bits[0]: %d, exp: %d\n", result.bits[0], exp);
        double value = (double)result.bits[0] / pow(10, exp);
        printf("sum: %.2f\n", value);
    } else {
        printf("Error in addition, status code: %d\n", status);
    }

    return 0;
}