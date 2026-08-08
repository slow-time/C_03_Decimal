#include "../s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int ret = S21_OK;
  int exp = get_exponent(value);
  ret = s21_truncate(value, result);
  if (exp && ret == S21_OK && value.bits[3] >> 31) {
    s21_decimal temp = {{1, 0, 0, 1 << 31}};
    s21_add(*result, temp, result);
  }
  return ret;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  int result_round = S21_OK;
  s21_decimal change_value = value;
  if (get_sign(change_value))
    change_value.bits[3] = changeBit(&change_value.bits[3], 31, 0);
  if (get_exponent(change_value) > 28) result_round = 0;
  if (get_exponent(change_value) != 0 && get_exponent(change_value) <= 28) {
    int exponent = get_exponent(change_value);
    s21_decimal ten = {{10, 0, 0, 0}};
    change_value.bits[3] = 0;
    while (exponent) {
      s21_decimal tmp = {{0, 0, 0, 0}};
      div_integer(change_value, ten, &tmp);
      if (exponent == 1) {
        s21_decimal remainder = {{0, 0, 0, 0}};
        s21_decimal x_ten = {{0, 0, 0, 0}};
        s21_mul(tmp, ten, &x_ten);
        s21_sub(change_value, x_ten, &remainder);
        if (remainder.bits[0] >= 5) {
          s21_decimal one = {{1, 0, 0, 0}};
          s21_add(tmp, one, result);
          tmp = *result;
        }
      }
      change_value = tmp;
      exponent--;
    }
    *result = change_value;
  }
  if (get_sign(value)) result->bits[3] = changeBit(&result->bits[3], 31, 1);

  return result_round;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int ret = S21_OK;
  int exp = get_exponent(value);

  if (exp > 28) {
    ret = S21_OVERFLOW;
  } else if (exp == 0) {
    *result = value;
  } else {
    for (int i = 0; i < 4; i++) result->bits[i] = value.bits[i];

    for (int i = 0; i < exp; i++) {
      s21_decimal divisor;
      divisor.bits[0] = 10;
      divisor.bits[1] = 0;
      divisor.bits[2] = 0;
      divisor.bits[3] = 0;

      div_integer(value, divisor, &value);
    }

    *result = value;

    set_exponent(result, 0);
  }
  return ret;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  int ret = S21_OK;
  int exp = get_exponent(value);
  s21_decimal temp = {{1, 0, 0, 1 << 31}};

  for (int i = 0; i < 4; i++) result->bits[i] = value.bits[i];
  ret = s21_mul(value, temp, result);
  if (!result || exp > 28) ret = S21_OVERFLOW;
  return ret;
}
