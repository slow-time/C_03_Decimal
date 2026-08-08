#include "../s21_decimal.h"

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int ret = S21_OK;
  if (dst == NULL) {
    ret = S21_ERROR_CODE_1;
  } else if (isinf(src) || fabs(src) > FLT_MAX) {
    ret = S21_ERROR_CODE_1;
  } else {
    for (int i = 0; i < 4; i++) {
      dst->bits[i] = 0;
    }
    if (fabs(src) < DECIMAL_MIN) {
      ret = S21_ERROR_CODE_1;
    } else {
      int sign = src < 0 ? 1 : 0;
      src = fabs(src);
      char string[100] = "0";
      snprintf(string, sizeof(string), "%E", src);
      long long number = (string[0] - 48) * 1000000 +
                         (string[2] - 48) * 100000 + (string[3] - 48) * 10000 +
                         (string[4] - 48) * 1000 + (string[5] - 48) * 100 +
                         (string[6] - 48) * 10 + (string[7] - 48);
      int tmp_exp = ((string[10] - 48) * 10 + (string[11] - 48));
      int exponent_decimal = 6;
      bool is_fill = 0;
      if (string[9] == '-') {
        exponent_decimal += tmp_exp;
        while (exponent_decimal > 28) {
          number /= 10;
          exponent_decimal--;
        }
      } else if (tmp_exp != 0) {
        exponent_decimal = tmp_exp - exponent_decimal;
        if (exponent_decimal < 0) {
          exponent_decimal = -exponent_decimal;
        } else if (exponent_decimal > 0) {
          s21_decimal tmp = {{0, 0, 0, 0}};
          s21_decimal ten = {{10, 0, 0, 0}};
          tmp.bits[0] = (unsigned int)(number & 0xFFFFFFFF);
          is_fill = 1;
          while (exponent_decimal > 0 && ret == S21_OK) {
            ret = s21_mul(tmp, ten, dst);  // x 10
            tmp.bits[0] = dst->bits[0];
            tmp.bits[1] = dst->bits[1];
            tmp.bits[2] = dst->bits[2];
            exponent_decimal--;
          }
        }
      }
      if (is_fill == 0) {
        dst->bits[0] = (unsigned int)(number & 0xFFFFFFFF);
        dst->bits[1] = (unsigned int)((number >> 32) & 0xFFFFFFFF);
        dst->bits[2] = 0;
      }
      dst->bits[3] = exponent_decimal << 16;
      set_sign(dst, sign);
    }
  }
  return ret;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int ret = S21_OK;
  int exp = get_exponent(src);
  if (exp) {
    s21_truncate(src, &src);
  }
  if (dst == NULL || src.bits[1] != 0 || src.bits[2] != 0) {
    ret = S21_ERROR_CODE_1;
  }
  if (ret == S21_OK && (src.bits[0] & 0x8000000) != 0) {
    if (src.bits[0] == 0x80000000) {
      *dst = MIN;
    } else
      ret = S21_ERROR_CODE_1;
  } else if (ret == S21_OK) {
    if (src.bits[0] > MAX) {
      ret = S21_ERROR_CODE_1;
    } else {
      *dst = 0;
      for (int i = 0; i < 31; i++) {
        long temp = getBit(src.bits[0], i);
        int power = (1U << i) * (int)temp;
        *dst += power;
      }
      int sign = get_sign(src);
      if (sign) {
        *dst *= -1;
      }
    }
  }
  return ret;
}

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int ret = S21_OK;
  if (dst == NULL) {
    ret = 1;
  }
  for (int i = 0; i < 4; i++) {
    dst->bits[i] = 0;
  }
  if (src < 0) dst->bits[3] = changeBit(&dst->bits[3], 31, 1);
  dst->bits[0] = abs(src);
  return ret;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int ret = S21_OK;
  if (src.bits[0] > FLT_MAX) ret = 1;
  int sign = 0;
  if (get_sign(src)) {
    src.bits[3] = changeBit(&src.bits[3], 31, 0);
    sign = 1;
  }
  int exponent = get_exponent(src);
  s21_decimal int_src = src;
  s21_decimal float_src = {{0, 0, 0, 0}};
  s21_decimal tmp = {{0, 0, 0, 0}};
  s21_decimal ten = {{10, 0, 0, 0}};
  int_src.bits[3] = 0;
  while (exponent) {
    div_integer(int_src, ten, &tmp);
    int_src = tmp;
    exponent--;
  }
  *dst = (int)int_src.bits[0];
  s21_sub(src, int_src, &float_src);
  exponent = get_exponent(src);
  double res_tmp = 1;
  double result = 0;
  while (exponent) {
    res_tmp *= 10;
    exponent--;
  }
  res_tmp = float_src.bits[0] / res_tmp;
  result = *dst + res_tmp;
  *dst = result;
  if (sign) *dst = *dst - *dst - *dst;
  return ret;
}