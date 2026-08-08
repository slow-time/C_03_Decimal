#include "../s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  result->bits[0] = result->bits[1] = result->bits[2] = result->bits[3] = 0;
  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  long max_exp = align_exponents(&value_1, &value_2);
  memset(result, 0, sizeof(s21_decimal));
  int ret = S21_OK;
  s21_decimal temp_val1 = value_1;
  s21_decimal temp_val2 = value_2;
  if (sign1 == sign2) {
    ret = add_decimal(&temp_val1, &temp_val2, result);
    set_sign(result, sign1);
  } else {
    int cmp = compare_int_decimal(temp_val1, temp_val2);
    if (cmp == 1) {
      sub_decimal_main(&temp_val1, &temp_val2, result);
      set_sign(result, sign1);
    } else if (cmp == 2) {
      sub_decimal_main(&temp_val2, &temp_val1, result);
      set_sign(result, sign2);
    }
  }

  set_exponent(result, max_exp);
  delete_exp_for_null(result);
  return ret;
}

long align_exponents(s21_decimal *value_1, s21_decimal *value_2) {
  int exp1 = get_exponent(*value_1);
  int exp2 = get_exponent(*value_2);
  long max_exp = (exp1 > exp2) ? exp1 : exp2;
  long diff_exp = abs(exp1 - exp2);
  if (exp1 > exp2) {
    mul_exp_for_sub_and_div(value_2, &diff_exp);
  } else if (exp1 < exp2) {
    mul_exp_for_sub_and_div(value_1, &diff_exp);
  }
  return max_exp;
}

int add_decimal(s21_decimal *value_1, s21_decimal *value_2,
                s21_decimal *result) {
  long carry = 0;
  int ret = 0;
  for (int i = 0; i < 3; i++) {
    unsigned int temp_sum = value_1->bits[i] + value_2->bits[i] + carry;
    result->bits[i] = temp_sum;
    carry = (temp_sum < value_1->bits[i]) ? 1 : 0;
    if (carry && i == 2) {
      memset(result, 0, sizeof(s21_decimal));
      if ((get_sign(*value_1) && get_sign(*value_1)) == 0) {
        ret = S21_OVERFLOW;
      } else if ((get_sign(*value_1) && get_sign(*value_1)) == 1) {
        ret = S21_UNDERFLOW;
      }
    }
  }
  return ret;
}
