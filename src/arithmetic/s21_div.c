#include "../s21_decimal.h"

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int ret = S21_OK;
  if (value_2.bits[0] == 0 && value_2.bits[1] == 0 && value_2.bits[2] == 0 &&
      (value_2.bits[3] << 1) == 0)
    ret = 3;
  else {
    s21_decimal change_value_1 = value_1;
    s21_decimal change_value_2 = value_2;
    if (get_sign(value_1)) set_sign(&change_value_1, 0);
    if (get_sign(value_2)) set_sign(&change_value_2, 0);
    div_decimal_fraction(&change_value_1, &change_value_2, result);

    s21_decimal remainder = div_integer(change_value_1, change_value_2, result);

    int exponent = 0;
    exponent += get_exponent(*result);

    while ((remainder.bits[0] != 0 || remainder.bits[1] != 0 ||
            remainder.bits[2] != 0) &&
           exponent < 28 && ret == S21_OK) {
      ret = div_remainder(&remainder, &change_value_2, result);
      s21_decimal result_fraction;
      s21_decimal tmp =
          div_integer(remainder, change_value_2, &result_fraction);
      remainder = tmp;
      tmp = *result;
      if (ret == S21_OK) ret = add_decimal(&tmp, &result_fraction, result);
      exponent++;
    }
    set_exponent(result, exponent);
    if ((get_sign(value_1) && get_sign(value_2)) ||
        (!get_sign(value_1) && !get_sign(value_2)))
      set_sign(result, 0);
    else
      set_sign(result, 1);
    if (ret != S21_OK) {
      if (get_sign(*result))
        ret = S21_UNDERFLOW;
      else
        ret = S21_OVERFLOW;
    }
  }
  if (ret != S21_OK)
    for (int i = 0; i < 4; i++) result->bits[i] = 0;
  delete_exp_for_null(result);
  return ret;
}

int div_remainder(s21_decimal *remainder, s21_decimal *value_2,
                  s21_decimal *result) {
  int ret = S21_OK;
  while (s21_is_less(*remainder, *value_2)) {
    long one = 1;
    mul_exp_for_sub_and_div(remainder, &one);
    one = 1;
    ret = mul_exp_for_sub_and_div(result, &one);
  }
  return ret;
}

void div_decimal_fraction(s21_decimal *value_1, s21_decimal *value_2,
                          s21_decimal *result) {
  result->bits[3] = 0;
  long exponent;
  long exponent_1 = get_exponent(*value_1);
  long exponent_2 = get_exponent(*value_2);

  if (exponent_2 >= exponent_1) {
    exponent = exponent_2 - exponent_1;
    mul_exp_for_sub_and_div(value_1, &exponent);

  } else {
    exponent = exponent_1 - exponent_2;
    result->bits[3] = exponent << 16;
  }
}

s21_decimal div_integer(s21_decimal value_1, s21_decimal value_2,
                        s21_decimal *result) {
  for (int i = 0; i < 3; i++) {
    result->bits[i] = 0;
  }
  int length_digital_1;
  s21_decimal sub_digital_1 = {{0, 0, 0, 0}};
  get_length(value_1, &length_digital_1);
  while (length_digital_1 != -1) {
    shift_decimal_on_one_bit(&sub_digital_1);
    change_last_bit_decimal(&sub_digital_1, value_1, length_digital_1);
    length_digital_1--;
    if (compare_int_decimal(sub_digital_1, value_2) == 1 ||
        compare_int_decimal(sub_digital_1, value_2) == 0) {
      s21_decimal tmp = {{0, 0, 0, 0}};
      s21_sub(sub_digital_1, value_2, &tmp);
      sub_digital_1 = tmp;
      shift_decimal_on_one_bit(result);
      result->bits[0] = changeBit(&result->bits[0], 0, 1);
    } else if (compare_int_decimal(sub_digital_1, value_2) == 2) {
      shift_decimal_on_one_bit(result);
    }
  }

  return sub_digital_1;
}

void change_last_bit_decimal(s21_decimal *sub_digital_1, s21_decimal value_1,
                             int length) {
  int index;
  if (length > 63)
    index = 2;
  else if (length > 31)
    index = 1;
  else
    index = 0;
  int bit = length - 32 * index;
  if (getBit(value_1.bits[index], bit))
    sub_digital_1->bits[0] = changeBit(&sub_digital_1->bits[0], 0, 1);
}
