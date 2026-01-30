#!/bin/bash
gcc main.c add.c sub.c div.c is_greater.c is_greater_or_equal.c is_equal.c from_decimal_to_int.c utils/*.c -o main -lm -lncurses && ./main
