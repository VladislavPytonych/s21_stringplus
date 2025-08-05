#ifndef S21_STRING_H_
#define S21_STRING_H_

typedef unsigned long s21_size_t;
#define s21_NULL 0

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#define S21_NAN 0.0 / 0.0
#define S21_INF_POS +1.0 / 0.0
#define S21_INF_NEG -1.0 / 0.0
#define S21_IS_NAN(x) (x != x)
#define S21_IS_INF(x) (x == S21_INF_NEG || x == S21_INF_POS)

#ifdef __APPLE__
#define ERR_MAX 107
#define ERROR "Unknown error: "

#elif __linux__
#define ERR_MAX 134
#define ERROR "Unknown error "
#endif

int s21_sprintf(char *str, char *format, ...);
void s21_strcat(char *buff, char *str);
void s21_processFormatString(char *str, char *format, va_list *arg_ptr);
void s21_function_AddToStr(char *str, char *format, int INDEX);
int s21_function_Dot(char *format, int *ptrINDEX);
void s21_function_FltType(char *str, va_list *arg_ptr, int Precision,
                          int Width);
void s21_function_IntType(char *str, va_list *arg_ptr, int Precision, int Type,
                          int Width);
void s21_function_StrType(char *str, va_list *arg_ptr, int Precision,
                          int Width);
void s21_function_CharType(char *str, va_list *arg_ptr, int Width);
void s21_function_IntToStr(long long int number, char *str, int type);
void s21_function_FltToStr(double d_number, char *buffer, int Precision);
int s21_function_IntTypeDef(char *format, int *ptrINDEX);
int s21_function_Width(char *format, int *ptrINDEX);
void s21_function_Prefix(char *format, int *ptrINDEX);
void s21_function_FltNan(char *buffer, int nanval, int infval, int SIGN);
void s21_function_WchartToStr(char *buf, const wchar_t *tmp);

void *s21_memchr(const void *str, int c, s21_size_t n);
int s21_memcmp(const void *str1, const void *str2, s21_size_t n);
void *s21_memcpy(void *dest, const void *src, s21_size_t n);
void *s21_memset(void *str, int c, s21_size_t n);
char *s21_strncat(char *dest, const char *src, s21_size_t n);
char *s21_strchr(const char *str, int c);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strncpy(char *dest, const char *src, s21_size_t n);
s21_size_t s21_strcspn(const char *str1, const char *str2);
char *s21_strerror(int errnum);
void s21_int_to_str(int num, char *str);  // for error
s21_size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

// bonus
void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, s21_size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);

#endif