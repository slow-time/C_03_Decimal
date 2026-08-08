#include "../s21_decimal.h"

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  return is_equel_or_not(value_1, value_2);
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return is_equel_or_not(value_1, value_2) ? 0 : 1;
}

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int result = compare_decimal(value_1, value_2);
  return result == 2 ? 1 : 0;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = compare_decimal(value_1, value_2);
  return result == 2 || result == 0 ? 1 : 0;
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  int result = compare_decimal(value_1, value_2);
  return result == 1 ? 1 : 0;
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = compare_decimal(value_1, value_2);
  return (result == 1 || result == 0) ? 1 : 0;
}

int compare_decimal(s21_decimal value_1, s21_decimal value_2) {
  int result = 0;
  long exponent_value_1 = get_exponent(value_1);
  long exponent_value_2 = get_exponent(value_2);
  s21_decimal int_value_1 = change_decimal_int(value_1, exponent_value_1);
  s21_decimal int_value_2 = change_decimal_int(value_2, exponent_value_2);
  if (s21_is_not_equal(int_value_1, int_value_2)) {
    result = compare_sign(int_value_1, int_value_2);
  } else {
    s21_decimal decimal_fraction_1 = {{0, 0, 0, 0}};
    s21_decimal decimal_fraction_2 = {{0, 0, 0, 0}};
    compare_decimal_fraction(value_1, value_2, &decimal_fraction_1,
                             &decimal_fraction_2, int_value_1, int_value_2,
                             exponent_value_1, exponent_value_2);
    result = compare_sign(decimal_fraction_1, decimal_fraction_2);
  }
  return result;
}

void compare_decimal_fraction(s21_decimal value_1, s21_decimal value_2,
                              s21_decimal *decimal_fraction_1,
                              s21_decimal *decimal_fraction_2,
                              s21_decimal int_value_1, s21_decimal int_value_2,
                              long exponent_value_1, long exponent_value_2) {
  s21_decimal change_value_1 = value_1;
  s21_decimal change_value_2 = value_2;
  long exp_difference = 0;
  if (get_sign(value_1)) set_sign(&change_value_1, 0);
  if (get_sign(value_2)) set_sign(&change_value_2, 0);
  sub_decimal_main(&change_value_1, &int_value_1, decimal_fraction_1);
  sub_decimal_main(&change_value_2, &int_value_2, decimal_fraction_2);
  if (exponent_value_1 > exponent_value_2) {
    exp_difference = exponent_value_1 - exponent_value_2;
    mul_exp_for_sub_and_div(decimal_fraction_2, &exp_difference);
    if (get_sign(value_2)) set_sign(decimal_fraction_2, 1);
  } else if (exponent_value_1 < exponent_value_2) {
    exp_difference = exponent_value_2 - exponent_value_1;
    mul_exp_for_sub_and_div(decimal_fraction_1, &exp_difference);
    if (get_sign(value_1)) set_sign(decimal_fraction_1, 1);
  }
}

int compare_sign(s21_decimal value_1, s21_decimal value_2) {
  int result;
  if (isPlus(value_1) && !isPlus(value_2))
    result = 1;
  else if (!isPlus(value_1) && isPlus(value_2))
    result = 2;
  else
    result = compare_int_decimal(value_1, value_2);
  if (!isPlus(value_1) && !isPlus(value_2)) {
    if (result == 2)
      result = 1;
    else if (result == 1)
      result = 2;
  }
  return result;
}

s21_decimal change_decimal_int(s21_decimal value, int decimal_fraction) {
  s21_decimal result = {0};
  s21_decimal change_value = value;
  s21_decimal ten = {{10, 0, 0, 0}};
  int exponent = decimal_fraction;
  change_value.bits[3] &= 0b10000000000000000000000000000000;
  while (exponent) {
    div_integer(change_value, ten, &result);
    exponent--;
    change_value = result;
  }
  if (get_sign(value)) set_sign(&result, 1);
  return result;
}

int is_equel_or_not(s21_decimal value_1, s21_decimal value_2) {
  int is_equal = 1;
  for (int i = 0; i < 4; i++) {
    for (int bit = 0; bit < 32; bit++) {
      if ((getBit(value_1.bits[i], bit) && !getBit(value_2.bits[i], bit)) ||
          (!getBit(value_1.bits[i], bit) && getBit(value_2.bits[i], bit))) {
        is_equal = 0;
      }
    }
  }
  return is_equal;
}