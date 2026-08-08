#include "../s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int ret = S21_OK;
  int sign = 0;

  if (!get_sign(value_1) && get_sign(value_2)) {
    set_sign(&value_2, 0);
    ret = s21_add(value_1, value_2, result);
  } else if (get_sign(value_1) && !get_sign(value_2)) {
    set_sign(&value_2, 1);
    ret = s21_add(value_1, value_2, result);
  } else {
    s21_decimal change_value_1 = value_1;
    s21_decimal change_value_2 = value_2;
    for (int i = 0; i < 4; i++) {
      result->bits[i] = 0;
    }
    if (get_sign(value_1) && get_sign(value_2) &&
        s21_is_greater(value_1, value_2))
      sign = 1;
    else if (!get_sign(value_1) && !get_sign(value_2) &&
             s21_is_less(value_1, value_2)) {
      change_value_1 = value_2;
      change_value_2 = value_1;
      sign = 1;
    } else if (get_sign(value_1) && get_sign(value_2) &&
               s21_is_less(value_1, value_2)) {
      change_value_1 = value_2;
      change_value_2 = value_1;
    }
    s21_decimal five = {{5, 0, 0, 0b10000000000000000}};
    s21_decimal one = {{1, 0, 0, 0b0}};
    bool value_2_minus = false;
    if (get_sign(change_value_2)) {
      value_2_minus = true;
      set_sign(&change_value_2, 0);
    }
    if ((change_value_1.bits[0] == 0xFFFFFFFF &&
         change_value_1.bits[1] == 0xFFFFFFFF &&
         change_value_1.bits[2] == 0xFFFFFFFF && s21_is_less(value_2, five))) {
      change_value_2.bits[0] = 0;
      set_exponent(&change_value_2, 0);
    } else if ((change_value_1.bits[0] == 0xFFFFFFFF &&
                change_value_1.bits[1] == 0xFFFFFFFF &&
                change_value_1.bits[2] == 0xFFFFFFFF &&
                s21_is_greater_or_equal(value_2, five) &&
                s21_is_less(value_2, one))) {
      change_value_2.bits[0] = 1;
      set_exponent(&change_value_2, 0);
    }
    if (value_2_minus) set_sign(&change_value_2, 1);
    sub_decimal_main(&change_value_1, &change_value_2, result);
    if (sign) set_sign(result, 1);
    delete_exp_for_null(result);
  }
  return ret;
}

void sub_decimal_main(s21_decimal *value_1, s21_decimal *value_2,
                      s21_decimal *result) {
  sub_decimal_fraction(value_1, value_2, result);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 32; j++) {
      sub_result(value_1, *value_2, result, &i, j);
    }
  }
}

void sub_decimal_fraction(s21_decimal *value_1, s21_decimal *value_2,
                          s21_decimal *result) {
  long exponent;
  long exponent_1 = get_exponent(*value_1);
  long exponent_2 = get_exponent(*value_2);
  if (exponent_1 >= exponent_2) {
    exponent = exponent_1 - exponent_2;
    mul_exp_for_sub_and_div(value_2, &exponent);
    set_exponent(result, exponent_1);
  } else {
    exponent = exponent_2 - exponent_1;
    mul_exp_for_sub_and_div(value_1, &exponent);
    set_exponent(result, exponent_2);
  }
}

void sub_result(s21_decimal *change_value_1, s21_decimal change_value_2,
                s21_decimal *result, int *i, int j) {
  if (getBit(change_value_1->bits[*i], j) == 1 &&
      getBit(change_value_2.bits[*i], j) == 0)
    result->bits[*i] = changeBit(&result->bits[*i], j, 1);
  if (getBit(change_value_1->bits[*i], j) == 0 &&
      getBit(change_value_2.bits[*i], j) == 1) {
    int counter_null[3] = {0, 0, 0};
    int j_tmp[3] = {0, 0, 0};
    for (int count = 0; count < 3; count++) {
      if (count == *i)
        counter_null[count] = 0;
      else
        counter_null[count] = -1;
    }
    j_tmp[*i] = j;
    result->bits[*i] = changeBit(&result->bits[*i], j_tmp[*i], 1);
    while (getBit(change_value_1->bits[*i], j_tmp[*i] + counter_null[*i]) ==
           0) {
      if (j_tmp[*i] + counter_null[*i] == 31)
        (*i)++;
      else
        counter_null[*i]++;
    }
    change_value_1->bits[*i] =
        changeBit(&change_value_1->bits[*i], j_tmp[*i] + counter_null[*i], 0);
    counter_null[*i]--;
    if (counter_null[*i] == -1) (*i)--;
    while (counter_null[*i] != -1) {
      change_value_1->bits[*i] =
          changeBit(&change_value_1->bits[*i], j_tmp[*i] + counter_null[*i], 1);
      counter_null[*i]--;
      if (counter_null[*i] == -1 && *i != 0) (*i)--;
    }
  }
}
