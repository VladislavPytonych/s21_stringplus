#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "s21_string.h"

START_TEST(test_s21_memchr) {
  char str1[] = "abcdeg123FT";
  char str2[] = "School21";
  char str3[] = "";

  ck_assert_ptr_eq(memchr(str1, 'e', 100), s21_memchr(str1, 'e', 100));
  ck_assert_ptr_eq(memchr(str1, '1', 4), s21_memchr(str1, '1', 4));
  ck_assert_ptr_eq(memchr(str2, 'o', 4), s21_memchr(str2, 'o', 4));
  ck_assert_ptr_eq(memchr(str2, 'l', 6), s21_memchr(str2, 'l', 6));
  ck_assert_ptr_eq(memchr(str3, 'A', 0), s21_memchr(str3, 'A', 0));
}
END_TEST

START_TEST(test_s21_memcmp) {
  char str1[] = "School21";
  char str2[] = "Schoo";
  char str3[] = "abc";
  char str4[] = "";
  int i = 2;
  s21_size_t n[3] = {1, 4, 10};
  while (i >= 0) {
    ck_assert_int_eq(memcmp(str1, str2, n[i]), s21_memcmp(str1, str2, n[i]));
    ck_assert_int_eq(memcmp(str3, str4, n[i]), s21_memcmp(str3, str4, n[i]));
    i--;
  }
}
END_TEST

START_TEST(test_s21_memcpy) {
  char str1[50] = "";
  char str2[50] = "School21";
  char str3[50] = "abc";
  char str4[50] = "123ab";
  int i = 2;
  s21_size_t n[3] = {1, 4, 10};
  while (i >= 0) {
    ck_assert_ptr_eq(memcpy(str1, str2, n[i]), s21_memcpy(str1, str2, n[i]));
    ck_assert_ptr_eq(memcpy(str3, str4, n[i]), s21_memcpy(str3, str4, n[i]));
    i--;
  }
}
END_TEST

START_TEST(test_s21_memset) {
  char str1[50] = "School21";
  char str2[50] = "abc";
  int c = '5';
  int b = 'R';
  int i = 2;
  s21_size_t n[3] = {1, 4, 10};
  while (i >= 0) {
    ck_assert_ptr_eq(memset(str1, c, n[i]), s21_memset(str1, c, n[i]));
    ck_assert_ptr_eq(memset(str2, b, n[i]), s21_memset(str2, b, n[i]));
    i--;
  }
}
END_TEST

START_TEST(test_s21_strncat) {
  char src[50] = "School21";
  char dest[50] = "abc";
  char src1[50] = "Hello, world";
  char dest1[50] = "amazing";
  int i = 2;
  s21_size_t n[3] = {1, 4, 10};
  while (i >= 0) {
    ck_assert_ptr_eq(strncat(src, dest, n[i]), s21_strncat(src, dest, n[i]));
    ck_assert_ptr_eq(strncat(src1, dest1, n[i]),
                     s21_strncat(src1, dest1, n[i]));
    i--;
  }
}
END_TEST

START_TEST(test_s21_strchr) {
  char str1[50] = "Hello school";
  char str2[59] = "123456";
  int c = '5';
  ck_assert_ptr_eq(strchr(str1, c), s21_strchr(str1, c));
  ck_assert_str_eq(strchr(str2, c), s21_strchr(str2, c));
}

END_TEST

START_TEST(test_s21_strncmp) {
  char src[50] = "School21";
  char dest[50] = "abcto";
  char src1[50] = "Hello, world";
  char dest1[50] = "fregyworld";
  int i = 3;
  s21_size_t n[4] = {1, 4, 10, 0};
  while (i >= 0) {
    ck_assert_int_eq(strncmp(src, dest, n[i]), s21_strncmp(src, dest, n[i]));
    ck_assert_int_eq(strncmp(src1, dest1, n[i]),
                     s21_strncmp(src1, dest1, n[i]));
    i--;
  }
}

END_TEST

START_TEST(test_s21_strncpy) {
  char str1[9] = "abc\0";
  const char str2[12] = "def\0";
  char str3[9] = "abc\0";
  s21_size_t n = 1;
  ck_assert_str_eq(strncpy(str1, str2, n), s21_strncpy(str3, str2, n));
}

START_TEST(test_s21_strcspn) {
  char src[50] = "School21";
  char dest[50] = "abcto";
  char src1[50] = "57390abc89";

  ck_assert_int_eq(strcspn(src, dest), s21_strcspn(src, dest));
  ck_assert_int_eq(strcspn(src, src1), s21_strcspn(src, src1));
}

END_TEST

START_TEST(test_s21_strerror) {
  ck_assert_str_eq(strerror(500), s21_strerror(500));
  ck_assert_str_eq(strerror(1), s21_strerror(1));
  ck_assert_str_eq(strerror(-56), s21_strerror(-56));
}

END_TEST

START_TEST(test_s21_strlen) {
  char src[50] = "School21";
  char dest[50] = "";
  char src1[50] = "57390abc89hfijksohelloworld!!!";

  ck_assert_int_eq(strlen(src), s21_strlen(src));
  ck_assert_int_eq(strlen(dest), s21_strlen(dest));
  ck_assert_int_eq(strlen(src1), s21_strlen(src1));
}

END_TEST

START_TEST(test_s21_strpbrk) {
  char src[50] = "School21!";
  char dest[50] = "21school";
  char src1[50] = "57390abc89hfijksohelloworld!!!";

  ck_assert_str_eq(strpbrk(src, dest), s21_strpbrk(src, dest));
  ck_assert_str_eq(strpbrk(src, src1), s21_strpbrk(src, src1));
  ck_assert_str_eq(strpbrk(dest, src1), s21_strpbrk(dest, src1));
  ck_assert_str_eq(strpbrk(dest, src), s21_strpbrk(dest, src));
}

END_TEST

START_TEST(test_s21_strrchr) {
  char str1[50] = "Hello school";
  char str2[50] = "123456";
  int c = '5';
  ck_assert_ptr_eq(strrchr(str1, c), s21_strrchr(str1, c));
  ck_assert_str_eq(strrchr(str2, c), s21_strrchr(str2, c));
}

END_TEST

START_TEST(test_s21_strstr) {
  char str1[100] = "12345363462345";
  char str2[100] = "1234";
  char str3[100] = "23";
  char str4[100] = "\0";
  ck_assert_str_eq(strstr(str1, str2), s21_strstr(str1, str2));
  ck_assert_str_eq(strstr(str1, str3), s21_strstr(str1, str3));
  ck_assert_str_eq(strstr(str2, str4), s21_strstr(str2, str4));
  ck_assert_ptr_eq(strstr(str2, str1), s21_strstr(str2, str1));
}

END_TEST

START_TEST(test_s21_strtok) {
  char str1[25] = "hello, amazing world";
  char str2[25] = "hello, amazing world";
  char *token1 = strtok(str1, " ");
  char *token2 = s21_strtok(str2, " ");
  while (token1 != NULL && token2 != NULL) {
    ck_assert_str_eq(token1, token2);
    token1 = strtok(NULL, " ");
    token2 = s21_strtok(NULL, " ");
  }
  ck_assert_ptr_eq(token1, token2);
}

END_TEST

START_TEST(test_s21_to_upper) {
  char *str1 = (char *)s21_to_upper("school21isthebest");
  char *str2 = "SCHOOL21ISTHEBEST";
  ck_assert_str_eq(str1, str2);
  free(str1);
  char *str3 = (char *)s21_to_upper("ARHSKO90RYF");
  char *str4 = "ARHSKO90RYF";
  ck_assert_str_eq(str3, str4);
  free(str3);
}

END_TEST

START_TEST(test_s21_to_lower) {
  char *str1 = (char *)s21_to_lower("school21isthebest");
  char *str2 = "school21isthebest";
  ck_assert_str_eq(str1, str2);
  free(str1);
  char *str3 = (char *)s21_to_lower("aabuj34ryuu");
  char *str4 = "aabuj34ryuu";
  ck_assert_str_eq(str3, str4);
  free(str3);
  char *str5 = (char *)s21_to_lower("AAAABCD");
  char *str6 = "aaaabcd";
  ck_assert_str_eq(str5, str6);
  free(str5);
}

END_TEST

START_TEST(test_s21_insert) {
  char *str1 = (char *)s21_insert("World", "yes", 2);
  char *str2 = "Woyesrld";
  ck_assert_str_eq(str1, str2);
  free(str1);
  char *str3 = (char *)s21_insert("123", "hey", 3);
  char *str4 = "123hey";
  ck_assert_str_eq(str3, str4);
  free(str3);
  char *str5 = (char *)s21_insert("help!", "999", 5);
  char *str6 = "help!999";
  ck_assert_str_eq(str5, str6);
  free(str5);
}

END_TEST

START_TEST(test_s21_trim) {
  char *str = (char *)s21_trim("####string####", "#");
  char *str2 = "string";
  ck_assert_str_eq(str, str2);
  free(str);
  char *str3 = (char *)s21_trim("amazingworld", "world");
  char *str4 = "amazing";
  ck_assert_str_eq(str3, str4);
  free(str3);
  char *str5 = (char *)s21_trim("", "999");
  char *str6 = "";
  ck_assert_str_eq(str5, str6);
  free(str5);

  char *str7 = (char *)s21_trim("156", "78*hey");
  char *str8 = "156";
  ck_assert_str_eq(str7, str8);
  free(str7);
}

END_TEST

START_TEST(test_s21_sprintf) {
  char str[5100];
  char str2[5100];
  sprintf(str, "%11c %c", 'A', 'b');
  s21_sprintf(str2, "%11c %c", 'A', 'b');
  ck_assert_str_eq(str, str2);
}

END_TEST

START_TEST(test_s21_sprintf_1) {
  char buff2[5100];
  char buff[5100];
  sprintf(buff2, "%-10.5hd %-10.5f %-10u %-10.5f %-10.2ls %-10lc %f %s", 123,
          123.232, 123, -123.23, L"123", '0', 1.0 / 0.0, "123");
  s21_sprintf(buff, "%-10.5hd %-10.5f %-10u %-10.5f %-10.2ls %-10lc %f %s", 123,
              123.232, 123, -123.23, L"123", '0', 1.0 / 0.0, "123");
  ck_assert_str_eq(buff2, buff);
}

Suite *s21_check(void) {
  Suite *s = suite_create("s21_string");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_memchr);
  tcase_add_test(tc_core, test_s21_memcmp);
  tcase_add_test(tc_core, test_s21_memcpy);
  tcase_add_test(tc_core, test_s21_memset);
  tcase_add_test(tc_core, test_s21_strncat);
  tcase_add_test(tc_core, test_s21_strchr);
  tcase_add_test(tc_core, test_s21_strncmp);
  tcase_add_test(tc_core, test_s21_strncpy);
  tcase_add_test(tc_core, test_s21_strcspn);
  tcase_add_test(tc_core, test_s21_strerror);
  tcase_add_test(tc_core, test_s21_strlen);
  tcase_add_test(tc_core, test_s21_strpbrk);
  tcase_add_test(tc_core, test_s21_strrchr);
  tcase_add_test(tc_core, test_s21_strstr);
  tcase_add_test(tc_core, test_s21_strtok);
  tcase_add_test(tc_core, test_s21_to_upper);
  tcase_add_test(tc_core, test_s21_to_lower);
  tcase_add_test(tc_core, test_s21_insert);
  tcase_add_test(tc_core, test_s21_trim);

  tcase_add_test(tc_core, test_s21_sprintf);
  tcase_add_test(tc_core, test_s21_sprintf_1);

  suite_add_tcase(s, tc_core);
  return s;
}

int main() {
  int num_failed = 0;

  Suite *s = s21_check();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  num_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (num_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}