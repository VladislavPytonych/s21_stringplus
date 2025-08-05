CC=gcc
CFLAGS=-std=c11 -Wall -Wextra -Werror -c

TESTFLAGS := -lcheck -lpthread -pthread

ifeq ($(shell uname -s),Linux)
	TESTFLAGS += -lsubunit -lm -lrt
endif

GCOVFLAGS = -fprofile-arcs -ftest-coverage

HEADER_file=s21_string.h 
SOURCE_file= s21_string.c s21_sprintf.c
OBJECT=$(SOURCE_file:.c=.o)
TEST_SOURCE=s21_check_test.c

GCDA_FILE=*.gcda
GCNO_FILE=*.gcno
GCOV_FILE=*.gcov

FILES_TO_CHECK=$(SOURCE_file) $(HEADER_file) $(TEST_SOURCE)


all: s21_string.a

%.out: %.o $(OBJECT)
	$(CC) $^ -o $@
	
%.o: %.c
	$(CC) $(CFLAGS) $^ -o $@ 

s21_string.a:  $(OBJECT)
	ar rcs s21_string.a $^
	ranlib s21_string.a

test_s21_string.a: all_functions
	ar rcs s21_string.a *.o
	ranlib s21_string.a	

test: test_s21_string.a
	$(CC) $(TEST_SOURCE) $(TESTFLAGS) $(GCOVFLAGS) -L. s21_string.a -o test.out
	./test.out	

gcov_report: test
	lcov -t test.out -o test.info -c -d .
	genhtml -o report test.info
	open report/index.html

report_nolcov:
	gcov *gcno > coverage.txt
	open coverage.txt

all_functions: $(SOURCE_file)
	$(CC) $(CFLAGS) $^ $(GCOVFLAGS) -g

rebuild: clean all

clean: 
	@rm -rf  $(OBJECT) $(GCDA_FILE) $(GCNO_FILE) $(GCOV_FILE) 
	@rm -rf report/ *.a *.out *.info *.o *.txt
	
stylecheck: 
	@clang-format -n --style=Google $(FILES_TO_CHECK)
	
fmt:
	@clang-format -i --style=Google $(FILES_TO_CHECK)

cppcheck:
	cppcheck --enable=all --suppress=missingIncludeSystem $(FILES_TO_CHECK)
