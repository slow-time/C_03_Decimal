#include <check.h>

#include "s21_decimal.h"

START_TEST(test_s21_add_sub) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0, 0, 0x80000000}};
  s21_decimal value_2 = {{1, 0, 0, 0x00000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11111111111111111111111111111110, 0, 0, 0x80000000}};
  s21_add(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_add_sub2) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0, 0, 0x00000000}};
  s21_decimal value_2 = {{1, 0, 0, 0x80000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11111111111111111111111111111110, 0, 0, 0x00000000}};
  s21_add(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_add_sub3) {
  s21_decimal value_1 = {{1, 0, 0, 0x80000000}};
  s21_decimal value_2 = {{0xFFFFFFFF, 0, 0, 0x00000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11111111111111111111111111111110, 0, 0, 0x00000000}};
  s21_add(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_add_sub4) {
  s21_decimal value_1 = {{1, 0, 0, 0x00000000}};
  s21_decimal value_2 = {{0xFFFFFFFF, 0, 0, 0x80000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11111111111111111111111111111110, 0, 0, 0x80000000}};
  s21_add(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_add_1) {
  s21_decimal value_1 = {{0b01001110110010000000000000000000,
                          0b11011110000010110110101100111, 0,
                          0}};  // 2000000000000000000
  s21_decimal value_2 = {{0b11011001001010000000000000000000,
                          0b11100001000000000011101100101000, 0b100,
                          0}};  // 90000000000000000000
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0b00100111111100000000000000000000,
                              0b11111100110000011010100010010000, 0b100,
                              0}};  // 92000000000000000000
  s21_add(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_add_overflow) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_decimal value_2 = {{0x1, 0x0, 0x1, 0x0}};
  s21_decimal result;
  int ret = s21_add(value_1, value_2, &result);
  ck_assert_int_eq(ret, S21_OVERFLOW);
}
END_TEST

START_TEST(test_s21_add_underflow) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal value_2 = {{0x1, 0x0, 0x1, 0x80000000}};
  s21_decimal result;
  int ret = s21_add(value_1, value_2, &result);
  ck_assert_int_eq(ret, S21_UNDERFLOW);
}
END_TEST

START_TEST(test_s21_sub_1) {
  s21_decimal value_1 = {{543534, 0, 0, 0}};
  s21_decimal value_2 = {{534, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{543000, 0, 0}};
  s21_sub(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_2) {
  s21_decimal value_1 = {{0, 0, 0b00000000000000000000010000000000, 0}};
  s21_decimal value_2 = {{0b100, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0b11111111111111111111111111111100,
                              0b11111111111111111111111111111111,
                              0b00000000000000000000001111111111, 0}};
  s21_sub(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_3) {
  s21_decimal value_1 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b100000000000000000}};  // 56700000000000000.72
  s21_decimal value_2 = {{0b00111111100000110000000000010101,
                          0b1001010011000101000101110011, 0,
                          0b100000000000000000}};  // 6700000000000000.21
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0b01000100111101000000000000110011,
                              0b1000101011000111001000110000010, 0b0,
                              0b100000000000000000}};  // 50000000000000000.51
  s21_sub(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_4) {
  s21_decimal value_1 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b00000000000000010000000000000000}};  // 980000000000.7
  s21_decimal value_2 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11000010000001111010000001000101, 0b101000111011010, 0,
       0b00000000000000100000000000000000}};  // 900000000000.69
  s21_sub(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_5) {
  s21_decimal value_1 = {{500, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{600, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{100, 0, 0, 0b10000000000000000000000000000000}};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_6) {
  s21_decimal value_1 = {
      {235, 0, 432432423, 0b00000000000000010000000000000000}};
  s21_decimal value_2 = {
      {236, 0, 432432423, 0b00000000000000010000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{1, 0, 0, 0b10000000000000010000000000000000}};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_7) {
  s21_decimal value_1 = {{555, 0, 999, 0b10000000000000000000000000000000}};
  s21_decimal value_2 = {{544, 0, 999, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{11, 0, 0, 0b10000000000000000000000000000000}};
  s21_sub(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_8) {
  s21_decimal value_1 = {{544, 0, 999, 0b10000000000000000000000000000000}};
  s21_decimal value_2 = {{555, 0, 999, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{11, 0, 0, 0b00000000000000000000000000000000}};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_sub_9) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  s21_decimal value_2 = {{1, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11111111111111111111111111111110, 0b11111111111111111111111111111111,
       0b11111111111111111111111111111111, 0b00000000000000000000000000000000}};
  ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

// START_TEST(test_s21_sub_10) {
//   s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
//   0b00000000000000000000000000000000}}; s21_decimal value_2 = {{2, 0, 0,
//   0b00000000000000000000000000000000}}; s21_decimal result = {{0, 0, 0, 0}};
//   s21_decimal true_result = {
//       {11111111111111111111111111111101,
//       0b11111111111111111111111111111111,
//        0b11111111111111111111111111111111,
//        0b00000000000000000000000000000000}};
//   ck_assert_int_eq(s21_sub(value_1, value_2, &result), 0);
//   ck_assert_int_eq(result.bits[0], true_result.bits[0]);
//   ck_assert_int_eq(result.bits[1], true_result.bits[1]);
//   ck_assert_int_eq(result.bits[2], true_result.bits[2]);
//   ck_assert_int_eq(result.bits[3], true_result.bits[3]);
// }
// END_TEST

START_TEST(test_s21_mul_1) {
  s21_decimal value_1 = {{1000, 0, 0b0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{3, 0b0, 0b0, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{3000, 0, 0, 0b10000000000000000000000000000000}};
  s21_mul(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_mul_2) {
  s21_decimal value_1 = {
      {0b10100101001010001000000000000000, 0b11101000110, 0b0,
       0b00000000000000010000000000000000}};  // 800000000000.0
  s21_decimal value_2 = {
      {0b11010100101001010001000000000000, 0b11101000, 0b0,
       0b00000000000000100000000000000000}};  // 10000000000.00
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b00001000000000000000000000000000, 0b11011110011101100110011101101101,
       0b1101001111000010000,
       0b00000000000000110000000000000000}};  // 8000000000000000000000.000
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_mul_3) {
  s21_decimal value_1 = {
      {11, 0, 0, 0b10000000000011110000000000000000}};  // exp = 15
  s21_decimal value_2 = {
      {11, 0, 0, 0b10000000000011110000000000000000}};  // exp = 15
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {1, 0, 0, 0b00000000000111000000000000000000}};  // exp = 28
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_mul_4) {
  s21_decimal value_1 = {{11, 0, 432432, 0}};
  s21_decimal value_2 = {{11, 0, 43, 0}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 1);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_mul_5) {
  s21_decimal value_1 = {{11, 0, 432432, 0}};
  s21_decimal value_2 = {{11, 0, 43, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 2);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_mul_6) {
  s21_decimal value_1 = {
      {0b10111000000000000000000000000000, 0b11011001100000011000100001010011,
       0b1110001000101110101001001001001, 0}};  // 35000000000000000000000000000
  s21_decimal value_2 = {{2, 0, 0, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b01110000000000000000000000000000, 0b10110011000000110001000010100111,
       0b11100010001011101010010010010011,
       0b10000000000000000000000000000000}};  // 70000000000000000000000000000
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_mul_7) {
  s21_decimal value_1 = {{0b01000000000000000000000000000000,
                          0b11111000100101000000100110000100,
                          0b10000001001111110011100101111000,
                          0}};  // 40000000000000000000000000000
  s21_decimal value_2 = {{2, 0, 0, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_mul(value_1, value_2, &result), 2);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_1) {
  s21_decimal value_1 = {

      {0b11000101010110000000000000000000, 0b11001011011100011111010100011111,
       0b11, 0b00000000000000000000000000000000}};  // 70000000000000000000
  s21_decimal value_2 = {{0b111, 0, 0000, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b10001001111010000000000000000000, 0b10001010110001110010001100000100,
       0, 0b10000000000000000000000000000000}};  // 10000000000000000000
  s21_div(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_2) {
  s21_decimal value_1 = {
      {0b11100010100001000000000000000000, 0b01111100111001100110110001010000,
       0b0, 0b00000000000000000000000000000000}};  // 9000000000000000000
  s21_decimal value_2 = {
      {0b101110111000, 0, 0000, 0b00000000000000000000000000000000}};  // 3000
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11101110010100111000000000000000, 0b10101010100001111011, 0,
       0b00000000000000000000000000000000}};  // 3000000000000000
  s21_div(value_1, value_2, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_3) {
  s21_decimal value_1 = {
      {0b11100010100001000000000000000000, 0b01111100111001100110110001010000,
       0b0, 0b10000000000000000000000000000000}};  // -9000000000000000000
  s21_decimal value_2 = {
      {0b101110111000, 0, 0000, 0b10000000000000000000000000000000}};  // -3000
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b11101110010100111000000000000000, 0b10101010100001111011, 0,
       0b00000000000000000000000000000000}};  // 3000000000000000
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_4) {
  s21_decimal value_1 = {
      {0b11100010100001000000000000000000, 0b01111100111001100110110001010000,
       0b0, 0b10000000000000000000000000000000}};  // 9000000000000000000
  s21_decimal value_2 = {{0, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0b00000000000000000000000000000000}};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 3);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_5) {
  s21_decimal value_1 = {{4, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{5, 0, 0, 0}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{8, 0, 0, 0b00000000000000010000000000000000}};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_6) {
  s21_decimal value_1 = {{2, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{8, 0, 0, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{25, 0, 0, 0b10000000000000100000000000000000}};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_7) {
  s21_decimal value_1 = {{5, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{9, 0, 0, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {
      {0b10110011100011100011100011100011, 0b00100010100001100101011010100111,
       0b10001111100110111001010100110,
       0b10000000000111000000000000000000}};  // 0.55... exp: 28
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 0);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_8) {
  s21_decimal value_1 = {{50000, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{9, 0, 0, 0b10000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 2);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_div_9) {
  s21_decimal value_1 = {{50000, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal value_2 = {{9, 0, 0, 0b00000000000000000000000000000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_div(value_1, value_2, &result), 1);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_truncate_1) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x800F0000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0xBE7B9D58, 0x480E, 0x0, 0x80000000}};
  s21_truncate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_truncate_2) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x100000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0xACA5F622, 0x734, 0x0, 0x0}};
  s21_truncate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_truncate_3) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80110000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x77AA3236, 0xB8, 0x0, 0x80000000}};
  s21_truncate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_truncate_4) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1A0000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x318, 0x0, 0x0, 0x0}};
  s21_truncate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_is_equal_1) {
  s21_decimal value_1 = {
      {0b11000101010110000000000000000000, 0b11001011011100011111010100011111,
       0b11, 0b00000000000000000000000000000000}};  // 70000000000000000000
  s21_decimal value_2 = {{0b111, 0, 0000, 0b00000000000000000000000000000000}};
  ck_assert_int_eq(s21_is_equal(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_equal_2) {
  s21_decimal value_1 = {
      {0b11000101010110000000000000000000, 0b11001011011100011111010100011111,
       0b11, 0b00000000000000000000000000000000}};  // 70000000000000000000
  s21_decimal value_2 = {
      {0b11000101010110000000000000000000, 0b11001011011100011111010100011111,
       0b11, 0b00000000000000000000000000000000}};  // 70000000000000000000
  ck_assert_int_eq(s21_is_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_equal_3) {
  s21_decimal value_1 = {
      {0b11000101010110000000000000000000, 0b11001011011100011111010100011111,
       0b11, 0b00000000000000000000000000000000}};  // 70000000000000000000
  s21_decimal value_2 = {
      {0b11000101010110000000000000000000, 0b11001011011100011111010100011111,
       0b11, 0b10000000000000000000000000000000}};  // -70000000000000000000
  ck_assert_int_eq(s21_is_equal(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_not_equal_1) {
  s21_decimal value_1 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b100000000000000000}};  // 56700000000000000.72
  s21_decimal value_2 = {{0b00111111100000110000000000010101,
                          0b1001010011000101000101110011, 0,
                          0b100000000000000000}};  // 6700000000000000.21
  ck_assert_int_eq(s21_is_not_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_not_equal_2) {
  s21_decimal value_1 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b100000000000000000}};  // 56700000000000000.72
  s21_decimal value_2 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b100000000000000000}};  // 56700000000000000.72
  ck_assert_int_eq(s21_is_not_equal(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_not_equal_3) {
  s21_decimal value_1 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b100000000000000000}};  // 56700000000000000.72
  s21_decimal value_2 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b110000000000000000}};  // 5670000000000000.072
  ck_assert_int_eq(s21_is_not_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_less_1) {
  s21_decimal value_1 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b100000000000000000}};  // 56700000000000000.72
  s21_decimal value_2 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b110000000000000000}};  // 5670000000000000.072
  ck_assert_int_eq(s21_is_less(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_less_2) {
  s21_decimal value_1 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b00000000000000010000000000000000}};  // 980000000000.7
  ck_assert_int_eq(s21_is_less(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_less_3) {
  s21_decimal value_1 = {{0b10000100011101110000000001001000,
                          0b1001110101011111110001011110101, 0b0,
                          0b110000000000000000}};  // 5670000000000000.072
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b00000000000000010000000000000000}};  // 980000000000.7
  ck_assert_int_eq(s21_is_less(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_less_4) {
  s21_decimal value_1 = {{9000555, 0, 0b0, 0b110000000000000000}};  // 9000.555
  s21_decimal value_2 = {{90007, 0, 0, 0b10000000000000000}};       // 9000.7
  ck_assert_int_eq(s21_is_less(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_less_5) {
  s21_decimal value_1 = {{90007, 0, 0, 0b10000000000000000}};       // 9000.7
  s21_decimal value_2 = {{9000555, 0, 0b0, 0b110000000000000000}};  // 9000.555
  ck_assert_int_eq(s21_is_less(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_less_or_equal_1) {
  s21_decimal value_1 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b00000000000000010000000000000000}};  // 980000000000.7
  ck_assert_int_eq(s21_is_less_or_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_less_or_equal_2) {
  s21_decimal value_1 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b10000000000000010000000000000000}};  // -980000000000.7
  ck_assert_int_eq(s21_is_less_or_equal(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_less_or_equal_3) {
  s21_decimal value_1 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b10000000000000010000000000000000}};  // -980000000000.7
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b10000000000000010000000000000000}};  // -980000000000.7
  ck_assert_int_eq(s21_is_less_or_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_1) {
  s21_decimal value_1 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b10000000000000010000000000000000}};  // -980000000000.7
  ck_assert_int_eq(s21_is_greater(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_2) {
  s21_decimal value_1 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  s21_decimal value_2 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b00000000000000010000000000000000}};  // 980000000000.7
  ck_assert_int_eq(s21_is_greater(value_1, value_2), 0);
}
END_TEST

START_TEST(test_s21_is_greater_3) {
  s21_decimal value_1 = {
      {0b10111101100001001101000000000111, 0b100011101001, 0b0,
       0b00000000000000010000000000000000}};  // 980000000000.7
  s21_decimal value_2 = {
      {0b10100101001010001000000000000001, 0b11101000110, 0b0,
       0b00000000000000100000000000000000}};  //  80000000000.01
  ck_assert_int_eq(s21_is_greater(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_4) {
  s21_decimal value_1 = {
      {0b11101100001000000000000000000111, 0b01000010010100100000110101011111,
       0b1000010011,
       0b00000000000000010000000000000000}};  // 980000000000000000000.7
  s21_decimal value_2 = {
      {0b11101100001000000000000000000110, 0b01000010010100100000110101011111,
       0b1000010011,
       0b00000000000000100000000000000000}};  // 980000000000000000000.6
  ck_assert_int_eq(s21_is_greater(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_or_equal_1) {
  s21_decimal value_1 = {{100, 0, 0, 0}};
  s21_decimal value_2 = {{2, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater_or_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_or_equal_2) {
  s21_decimal value_1 = {
      {0b11101100001000000000000000000110, 0b01000010010100100000110101011111,
       0b1000010011,
       0b10000000000000100000000000000000}};  // -980000000000000000000.6
  s21_decimal value_2 = {
      {0b11101100001000000000000000000110, 0b01000010010100100000110101011111,
       0b1000010011,
       0b10000000000000100000000000000000}};  // -980000000000000000000.6
  ck_assert_int_eq(s21_is_greater_or_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_or_equal_3) {
  s21_decimal value_1 = {
      {556, 555, 555, 0b00000000000000100000000000000000}};  // .56
  s21_decimal value_2 = {
      {555, 555, 555, 0b00000000000000100000000000000000}};  // .55
  ck_assert_int_eq(s21_is_greater_or_equal(value_1, value_2), 1);
}
END_TEST

START_TEST(test_s21_is_greater_or_equal_4) {
  s21_decimal value_1 = {
      {552, 555, 555, 0b00000000000000100000000000000000}};  // .52
  s21_decimal value_2 = {
      {555, 555, 555, 0b00000000000000100000000000000000}};  // .55
  ck_assert_int_eq(s21_is_greater_or_equal(value_1, value_2), 0);
}
END_TEST

START_TEST(s21_negate_1) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x0}};
  s21_negate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_negate_2) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000}};
  s21_negate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_negate_3) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000}};
  s21_negate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_negate_4) {
  s21_decimal value_1 = {{115, 0, 0, 1 << 31}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{115, 0, 0, 0}};
  s21_negate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_negate_5) {
  s21_decimal value_1 = {{115, 0, 0, 0x80000000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{115, 0, 0, 0x0}};
  s21_negate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_negate_6) {
  s21_decimal value_1 = {{1234, 0, 0, 0x80010000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{1234, 0, 0, 0x10000}};
  s21_negate(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_floor_1) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x99999999, 0x99999999, 0x19999999, 0x0}};
  s21_floor(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_floor_2) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80020000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x28F5C290, 0xF5C28F5C, 0x28F5C28, 0x80000000}};
  s21_floor(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_floor_3) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80010000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x9999999A, 0x99999999, 0x19999999, 0x80000000}};
  s21_floor(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_floor_4) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x40000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x295E9E1B, 0xBAC710CB, 0x68DB8, 0x0}};
  s21_floor(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_floor_5) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80050000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x84230FD0, 0xAC471B47, 0xA7C5, 0x80000000}};
  s21_floor(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_floor_6) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x50000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x84230FCF, 0xAC471B47, 0xA7C5, 0x0}};
  s21_floor(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_round_1) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x10000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x9999999A, 0x99999999, 0x19999999, 0x0}};
  s21_round(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_round_2) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x20000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x28F5C28F, 0xF5C28F5C, 0x28F5C28, 0x0}};
  s21_round(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_round_3) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80020000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x28F5C28F, 0xF5C28F5C, 0x28F5C28, 0x80000000}};
  s21_round(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_round_4) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x50000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x84230FD0, 0xAC471B47, 0xA7C5, 0x0}};
  s21_round(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_round_5) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x60000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x8D36B4C8, 0xF7A0B5ED, 0x10C6, 0x0}};
  s21_round(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_round_6) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80060000}};
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x8D36B4C8, 0xF7A0B5ED, 0x10C6, 0x80000000}};
  s21_round(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_from_decimal_to_int_1) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x150000}};
  int result = 0;
  int true_result = 79228162;
  s21_from_decimal_to_int(value_1, &result);
  ck_assert_int_eq(result, true_result);
}
END_TEST

START_TEST(s21_from_decimal_to_int_2) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80160000}};
  int result = 0;
  int true_result = -7922816;
  s21_from_decimal_to_int(value_1, &result);
  ck_assert_int_eq(result, true_result);
}
END_TEST

START_TEST(s21_from_decimal_to_int_3) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x80170000}};
  int result = 0;
  int true_result = -792281;
  s21_from_decimal_to_int(value_1, &result);
  ck_assert_int_eq(result, true_result);
}
END_TEST

START_TEST(s21_from_decimal_to_int_4) {
  s21_decimal value_1 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0x1C0000}};
  int result = 0;
  int true_result = 7;
  s21_from_decimal_to_int(value_1, &result);
  ck_assert_int_eq(result, true_result);
}
END_TEST

START_TEST(s21_from_decimal_to_int_5) {
  s21_decimal value_1 = {{0xAAAAAAAA, 0xAAAAAAAA, 0x0, 0x130000}};
  int result = 0;
  int true_result = 1;
  s21_from_decimal_to_int(value_1, &result);
  ck_assert_int_eq(result, true_result);
}
END_TEST

START_TEST(s21_from_decimal_to_int_6) {
  s21_decimal value_1 = {{0x55555555, 0x0, 0x0, 0x40000}};
  int result = 0;
  int true_result = 143165;
  s21_from_decimal_to_int(value_1, &result);
  ck_assert_int_eq(result, true_result);
}
END_TEST

START_TEST(s21_int_and_decimal_error_1) {
  s21_decimal value_2 = {0};
  int *b = NULL;
  int res = s21_from_decimal_to_int(value_2, b);
  ck_assert_int_eq(res, S21_ERROR_CODE_1);

  s21_decimal value_3 = {0};
  value_3.bits[0] = -1;
  int a = 0;
  res = s21_from_decimal_to_int(value_3, &a);
  ck_assert_int_eq(res, S21_ERROR_CODE_1);
}
END_TEST

START_TEST(s21_int_and_decimal_error_2) {
  s21_decimal value_1 = {0};
  value_1.bits[0] = 2147483648;
  int a = 2147483648;
  int res = s21_from_decimal_to_int(value_1, &a);
  ck_assert_int_eq(res, S21_ERROR_CODE_1);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_1) {
  s21_decimal value_1 = {
      {1122, 0, 0, 0b00000000000000010000000000000000}};  // 112.2
  float result;
  s21_from_decimal_to_float(value_1, &result);
  ck_assert_int_eq(result, 112.200000);
  ck_assert_int_eq(s21_from_decimal_to_float(value_1, &result), 0);
}
END_TEST

START_TEST(test_s21_from_decimal_to_float_2) {
  s21_decimal value_1 = {
      {1122, 0, 0, 0b10000000000000010000000000000000}};  // 112.2
  float result;
  s21_from_decimal_to_float(value_1, &result);
  ck_assert_int_eq(result, -112.200000);
  ck_assert_int_eq(s21_from_decimal_to_float(value_1, &result), 0);
}
END_TEST

START_TEST(s21_from_int_to_decimal_1) {
  int value_1 = -214748;
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x346DC, 0x0, 0x0, 0x80000000}};
  s21_from_int_to_decimal(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_from_int_to_decimal_2) {
  int value_1 = -1000;
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x3E8, 0x0, 0x0, 0x80000000}};
  s21_from_int_to_decimal(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_from_int_to_decimal_3) {
  int value_1 = 1;
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0x1, 0x0, 0x0, 0x0}};
  s21_from_int_to_decimal(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_from_int_to_decimal_4) {
  int value_1 = 214748364;
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0xCCCCCCC, 0x0, 0x0, 0x0}};
  s21_from_int_to_decimal(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_from_int_to_decimal_5) {
  int value_1 = 0;
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{0, 0, 0, 0}};
  s21_from_int_to_decimal(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_from_int_to_decimal_6) {
  int value_1 = 2147483646;
  s21_decimal result = {{0, 0, 0, 0}};
  s21_decimal true_result = {{2147483646, 0x0, 0x0, 0x0}};
  s21_from_int_to_decimal(value_1, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_2) {
  s21_decimal result = {{0, 0, 0, 0}};
  float value = 7.9228162514264337593543950335e+29;
  int result_func = s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(result_func, 1);
}
END_TEST

START_TEST(test_s21_from_float_to_decimal_1) {
  s21_decimal result = {{0, 0, 0, 0}};
  float value = 112.2f;
  s21_decimal true_result = {
      {1122000, 0, 0, 0b00000000000001000000000000000000}};
  s21_from_float_to_decimal(value, &result);
  ck_assert_int_eq(result.bits[0], true_result.bits[0]);
  ck_assert_int_eq(result.bits[1], true_result.bits[1]);
  ck_assert_int_eq(result.bits[2], true_result.bits[2]);
  ck_assert_int_eq(result.bits[3], true_result.bits[3]);
}
END_TEST

START_TEST(s21_truncate_7) {
  s21_decimal value_1 = {{-1, 0, 0, 0x1D0000}};
  s21_decimal result;
  ck_assert_int_eq(s21_truncate(value_1, &result), 1);
}
END_TEST

START_TEST(s21_negate_7) {
  s21_decimal value_1 = {{-1, 0, 0, 0x1D0000}};
  s21_decimal result;
  ck_assert_int_eq(s21_negate(value_1, &result), 1);
}
END_TEST

int main(void) {
  Suite *s = suite_create("Core");
  TCase *tc = tcase_create("Core");
  SRunner *sr = srunner_create(s);
  int nf;
  suite_add_tcase(s, tc);
  tcase_add_test(tc, test_s21_add_1);
  tcase_add_test(tc, test_s21_add_sub);
  tcase_add_test(tc, test_s21_add_sub2);
  tcase_add_test(tc, test_s21_add_sub3);
  tcase_add_test(tc, test_s21_add_sub4);
  tcase_add_test(tc, test_s21_add_overflow);
  tcase_add_test(tc, test_s21_add_underflow);
  tcase_add_test(tc, test_s21_sub_1);
  tcase_add_test(tc, test_s21_sub_2);
  tcase_add_test(tc, test_s21_sub_3);
  tcase_add_test(tc, test_s21_sub_4);
  tcase_add_test(tc, test_s21_sub_5);
  tcase_add_test(tc, test_s21_sub_6);
  tcase_add_test(tc, test_s21_sub_7);
  tcase_add_test(tc, test_s21_sub_8);
  tcase_add_test(tc, test_s21_sub_9);
  tcase_add_test(tc, test_s21_mul_1);
  tcase_add_test(tc, test_s21_mul_2);
  tcase_add_test(tc, test_s21_mul_3);
  tcase_add_test(tc, test_s21_mul_4);
  tcase_add_test(tc, test_s21_mul_5);
  tcase_add_test(tc, test_s21_mul_6);
  tcase_add_test(tc, test_s21_mul_7);
  tcase_add_test(tc, test_s21_div_1);
  tcase_add_test(tc, test_s21_div_2);
  tcase_add_test(tc, test_s21_div_3);
  tcase_add_test(tc, test_s21_div_4);
  tcase_add_test(tc, test_s21_div_5);
  tcase_add_test(tc, test_s21_div_6);
  tcase_add_test(tc, test_s21_div_7);
  tcase_add_test(tc, test_s21_div_8);
  tcase_add_test(tc, test_s21_div_9);
  tcase_add_test(tc, s21_truncate_1);
  tcase_add_test(tc, s21_truncate_2);
  tcase_add_test(tc, s21_truncate_3);
  tcase_add_test(tc, s21_truncate_4);
  tcase_add_test(tc, s21_truncate_7);
  tcase_add_test(tc, test_s21_is_equal_1);
  tcase_add_test(tc, test_s21_is_equal_2);
  tcase_add_test(tc, test_s21_is_equal_3);
  tcase_add_test(tc, test_s21_is_not_equal_1);
  tcase_add_test(tc, test_s21_is_not_equal_2);
  tcase_add_test(tc, test_s21_is_not_equal_3);
  tcase_add_test(tc, test_s21_is_less_1);
  tcase_add_test(tc, test_s21_is_less_2);
  tcase_add_test(tc, test_s21_is_less_3);
  tcase_add_test(tc, test_s21_is_less_4);
  tcase_add_test(tc, test_s21_is_less_5);
  tcase_add_test(tc, test_s21_is_less_or_equal_1);
  tcase_add_test(tc, test_s21_is_less_or_equal_2);
  tcase_add_test(tc, test_s21_is_less_or_equal_3);
  tcase_add_test(tc, test_s21_is_greater_1);
  tcase_add_test(tc, test_s21_is_greater_2);
  tcase_add_test(tc, test_s21_is_greater_3);
  tcase_add_test(tc, test_s21_is_greater_4);
  tcase_add_test(tc, test_s21_is_greater_or_equal_1);
  tcase_add_test(tc, test_s21_is_greater_or_equal_2);
  tcase_add_test(tc, test_s21_is_greater_or_equal_3);
  tcase_add_test(tc, test_s21_is_greater_or_equal_4);
  tcase_add_test(tc, s21_negate_1);
  tcase_add_test(tc, s21_negate_2);
  tcase_add_test(tc, s21_negate_3);
  tcase_add_test(tc, s21_negate_4);
  tcase_add_test(tc, s21_negate_5);
  tcase_add_test(tc, s21_negate_6);
  tcase_add_test(tc, s21_negate_7);
  tcase_add_test(tc, s21_floor_1);
  tcase_add_test(tc, s21_floor_2);
  tcase_add_test(tc, s21_floor_3);
  tcase_add_test(tc, s21_floor_4);
  tcase_add_test(tc, s21_floor_5);
  tcase_add_test(tc, s21_floor_6);
  tcase_add_test(tc, s21_round_1);
  tcase_add_test(tc, s21_round_2);
  tcase_add_test(tc, s21_round_3);
  tcase_add_test(tc, s21_round_4);
  tcase_add_test(tc, s21_round_5);
  tcase_add_test(tc, s21_round_6);
  tcase_add_test(tc, s21_from_decimal_to_int_1);
  tcase_add_test(tc, s21_from_decimal_to_int_2);
  tcase_add_test(tc, s21_from_decimal_to_int_3);
  tcase_add_test(tc, s21_from_decimal_to_int_4);
  tcase_add_test(tc, s21_from_decimal_to_int_5);
  tcase_add_test(tc, s21_from_decimal_to_int_6);
  tcase_add_test(tc, test_s21_from_decimal_to_float_1);
  tcase_add_test(tc, test_s21_from_decimal_to_float_2);
  tcase_add_test(tc, s21_from_int_to_decimal_1);
  tcase_add_test(tc, s21_from_int_to_decimal_2);
  tcase_add_test(tc, s21_from_int_to_decimal_3);
  tcase_add_test(tc, s21_from_int_to_decimal_4);
  tcase_add_test(tc, s21_from_int_to_decimal_5);
  tcase_add_test(tc, s21_from_int_to_decimal_6);
  tcase_add_test(tc, test_s21_from_float_to_decimal_1);
  tcase_add_test(tc, test_s21_from_float_to_decimal_2);
  tcase_add_test(tc, s21_int_and_decimal_error_1);
  tcase_add_test(tc, s21_int_and_decimal_error_2);

  srunner_set_fork_status(sr, CK_NOFORK);
  srunner_run_all(sr, CK_ENV);
  nf = srunner_ntests_failed(sr);
  srunner_free(sr);

  return nf == 0 ? 0 : 1;
}
