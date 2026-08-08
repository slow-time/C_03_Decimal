#include <assert.h>
#include <float.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define S21_OK 0
#define S21_OVERFLOW 1
#define S21_UNDERFLOW 2
#define S21_DIV_ZERO 3

#define FLOAT_MAX 7.9228162514264337593543950335e+28
#define DECIMAL_MIN 1e-28
#define S21_OK 0
#define S21_ERROR_CODE_1 1

#define MAX INT_MAX
#define MIN INT_MIN
#define MAX_EXPONENT 28
#define MIN_EXPONENT -28

typedef struct {
  long bits[4];
} s21_decimal;

long getBit(long value, int check_bit);
long changeBit(long *value, int shift_bit, int set_bit);
bool isPlus(s21_decimal value);
int compare(long value_1, long value_2);
int compare_int_decimal(s21_decimal value_1, s21_decimal value_2);
void sub_digital(long number_1, long number_2, long *result);
void set_sign(s21_decimal *result, int sign);
int get_sign(s21_decimal value);
int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int add_decimal(s21_decimal *value_1, s21_decimal *value_2,
                s21_decimal *result);
void invert_bit(long *value, int bit);
long align_exponents(s21_decimal *value_1, s21_decimal *value_2);

void set_exponent(s21_decimal *value, int exponent);
long get_exponent(s21_decimal value);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
void mul_exponent(s21_decimal value_1, s21_decimal value_2,
                  s21_decimal *result);
void delete_null(s21_decimal *value);

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
void get_length(s21_decimal value, int *length);
void shift_decimal_on_one_bit(s21_decimal *sub_digital_1);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
void sub_decimal_main(s21_decimal *value_1, s21_decimal *value_2,
                      s21_decimal *result);
void sub_result(s21_decimal *change_value_1, s21_decimal change_value_2,
                s21_decimal *result, int *i, int j);
int mul_exp_for_sub_and_div(s21_decimal *value, long *exponent_difference);
void banking_round(s21_decimal value, s21_decimal *result);
void delete_exp_for_null(s21_decimal *value);

void cut_digital_for_sub(int length_result, s21_decimal *sub_digital_1,
                         s21_decimal value_1);
void change_last_bit_decimal(s21_decimal *sub_digital_1, s21_decimal value_1,
                             int length);
s21_decimal div_integer(s21_decimal value_1, s21_decimal value_2,
                        s21_decimal *result);
void div_decimal_fraction(s21_decimal *value_1, s21_decimal *value_2,
                          s21_decimal *result);
int div_remainder(s21_decimal *remainder, s21_decimal *value_2,
                  s21_decimal *result);

void sub_decimal_fraction(s21_decimal *value_1, s21_decimal *value_2,
                          s21_decimal *result);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int is_equel_or_not(s21_decimal value_1, s21_decimal value_2);
int s21_is_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2);
s21_decimal change_decimal_int(s21_decimal value, int decimal_fraction);
int compare_decimal(s21_decimal value_1, s21_decimal value_2);
int compare_sign(s21_decimal value_1, s21_decimal value_2);
void compare_decimal_fraction(s21_decimal value_1, s21_decimal value_2,
                              s21_decimal *decimal_fraction_1,
                              s21_decimal *decimal_fraction_2,
                              s21_decimal int_value_1, s21_decimal int_value_2,
                              long exponent_value_1, long exponent_value_2);
int s21_is_less(s21_decimal value_1, s21_decimal value_2);
int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater(s21_decimal value_1, s21_decimal value_2);
int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2);

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);