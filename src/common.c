#include "s21_decimal.h"

long getBit(long value, int shift_bit) {
  long check_value = 1;
  check_value = check_value << shift_bit;
  long result = value & check_value;
  return result >> shift_bit == 1 ? 1 : 0;
}

long changeBit(long *value, int shift_bit, int set_bit) {
  long change_bit = 0b00000000000000000000000000000001;
  change_bit = change_bit << shift_bit;
  if (set_bit == 1) {
    change_bit = change_bit | *value;
  } else if (set_bit == 0)
    change_bit = (~change_bit) & *value;
  return change_bit;
}

bool isPlus(s21_decimal value) {
  return getBit(value.bits[3], 31) == 0 ? true : false;
}

int get_sign(s21_decimal value) { return (value.bits[3] >> 31) & 1; }

void set_sign(s21_decimal *result, int sign) {
  if (sign) {
    result->bits[3] = changeBit(&result->bits[3], 31, 1);
  } else {
    result->bits[3] = changeBit(&result->bits[3], 31, 0);
  }
}

int compare_int_decimal(s21_decimal value_1, s21_decimal value_2) {
  bool one = false;
  bool two = false;
  for (int i = 2; i >= 0; i--) {
    for (int j = 31; j >= 0; j--) {
      if (getBit(value_1.bits[i], j) == 1 && getBit(value_2.bits[i], j) == 0 &&
          !two)
        one = true;
      if (getBit(value_1.bits[i], j) == 0 && getBit(value_2.bits[i], j) == 1 &&
          !one)
        two = true;
    }
  }
  return !one && !two ? 0 : one ? 1 : 2;
}

void invert_bit(long *value, int bit) { *value ^= (1 << bit); }

void set_exponent(s21_decimal *value, int exponent) {
  if (exponent >= 0 && exponent <= 28) {
    value->bits[3] &= 0xFF00FFFF;
    value->bits[3] |= (exponent << 16);
  }
}

long get_exponent(s21_decimal value) { return (value.bits[3] >> 16) & 0xFF; }

int mul_exp_for_sub_and_div(s21_decimal *value, long *exponent_difference) {
  int ret = S21_OK;
  s21_decimal ten_decimal = {{10, 0, 0, 0}};
  value->bits[3] = 0;
  s21_decimal value_min_for_mul = *value;
  while (*exponent_difference) {
    s21_decimal tmp = {{0, 0, 0, 0}};
    ret = s21_mul(value_min_for_mul, ten_decimal, &tmp);
    *value = tmp;
    value_min_for_mul = tmp;
    (*exponent_difference)--;
  }
  return ret;
}

void get_length(s21_decimal value, int *length) {
  *length = 95;
  int counter_index = 2;
  int counter_bits = 31;
  while (getBit(value.bits[counter_index], counter_bits) == 0 &&
         counter_index != -1) {
    counter_bits--;
    (*length)--;
    if (counter_bits == -1) {
      counter_bits = 31;
      counter_index--;
    }
  }
}

void shift_decimal_on_one_bit(s21_decimal *sub_digital_1) {
  sub_digital_1->bits[2] = changeBit(&sub_digital_1->bits[2], 31, 0);
  sub_digital_1->bits[2] = sub_digital_1->bits[2] << 1;
  if (getBit(sub_digital_1->bits[1], 31)) {
    sub_digital_1->bits[2] = changeBit(&sub_digital_1->bits[2], 0, 1);
    sub_digital_1->bits[1] = changeBit(&sub_digital_1->bits[1], 31, 0);
  }
  sub_digital_1->bits[1] = sub_digital_1->bits[1] << 1;
  if (getBit(sub_digital_1->bits[0], 31)) {
    sub_digital_1->bits[1] = changeBit(&sub_digital_1->bits[1], 0, 1);
    sub_digital_1->bits[0] = changeBit(&sub_digital_1->bits[0], 31, 0);
  }
  sub_digital_1->bits[0] = sub_digital_1->bits[0] << 1;
}

void delete_exp_for_null(s21_decimal *value) {
  if (value->bits[0] == 0 && value->bits[1] == 0 && value->bits[2] == 0) {
    set_exponent(value, 0);
    set_sign(value, 0);
  }
}