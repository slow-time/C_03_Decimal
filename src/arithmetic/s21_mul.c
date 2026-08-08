#include "../s21_decimal.h"

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int ret = S21_OK;
  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  s21_decimal change_result = {{0, 0, 0, 0}};
  int counter = 0;
  int length_tmp;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 32; j++) {
      if (getBit(value_2.bits[i], j)) {
        s21_decimal tmp_result = {{0, 0, 0, 0}};
        tmp_result = value_1;
        get_length(tmp_result, &length_tmp);
        if (length_tmp + 1 + counter > 96) ret = 5;
        for (int mul = counter; mul > 0; mul--) {
          shift_decimal_on_one_bit(&tmp_result);
        }
        add_decimal(&change_result, &tmp_result, result);
        change_result = *result;
      }
      counter++;
    }
  }
  mul_exponent(value_1, value_2, result);
  if (sign1 == sign2) {
    set_sign(result, 0);
  } else {
    set_sign(result, 1);
  }
  if (ret == 5) {
    if (get_sign(*result))
      ret = S21_UNDERFLOW;
    else
      ret = S21_OVERFLOW;
    for (int i = 0; i < 4; i++) result->bits[i] = 0;
  }
  delete_exp_for_null(result);
  return ret;
}

void mul_exponent(s21_decimal value_1, s21_decimal value_2,
                  s21_decimal *result) {
  int new_exponent = get_exponent(value_1) + get_exponent(value_2);
  while (new_exponent > 28) {
    s21_decimal tmp = {{0, 0, 0, 0}};
    s21_decimal ten = {{10, 0, 0, 0}};
    div_integer(*result, ten, &tmp);
    *result = tmp;
    new_exponent--;
  }
  set_exponent(result, new_exponent);
}
