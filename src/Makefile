CC = gcc
FLAGS = -Wall -Wextra -Werror -std=c11

all: s21_decimal.a 

clean:
	rm -rf *.a *.o
	rm -rf s21_test
	rm -rf logs

s21_decimal.a:
	$(CC) $(FLAGS) -c arithmetic/s21_add.c arithmetic/s21_div.c arithmetic/s21_mul.c arithmetic/s21_sub.c comparsion/comparsion.c convertor/convertor.c other/other.c common.c
	ar rcs s21_decimal.a *.o
	ranlib s21_decimal.a
	rm *.o

test: s21_decimal.a
	$(CC) $(FLAGS) test_unit.c -L. s21_decimal.a -lcheck -lm -lpthread -lsubunit -o s21_test
	./s21_test

gcov_report: s21_decimal.a
	mkdir logs
	$(CC) $(FLAGS) -fprofile-arcs -ftest-coverage test_unit.c arithmetic/s21_add.c arithmetic/s21_div.c arithmetic/s21_mul.c arithmetic/s21_sub.c comparsion/comparsion.c convertor/convertor.c other/other.c common.c -o logs/gcov -lcheck -lm -lsubunit
	./logs/gcov
	gcovr --html-details -o logs/index.html --exclude test_unit.c
	rm logs/*.gcda logs/*.gcno logs/gcov

rebuild: clean s21_decimal.a 

check_style:
	cp ../materials/linters/.clang-format .
	clang-format -n *.c *.h arithmetic/*.c comparsion/*.c convertor/*.c other/*.c
