#include "s21_string.h"

struct flag {
  int plus;
  int minus;
  int space;
  int u;
  int L_error;
  int lc;
  int ls;
} flag;

void s21_one_options() {
  flag.plus = 0;
  flag.minus = 0;
  flag.space = 0;
  flag.u = 0;
  flag.lc = 0;
  flag.ls = 0;
}

int s21_sprintf(char *str, char *format, ...) {
  int ArrLength = sizeof(*str) / sizeof(char);
  for (int j = 0; ArrLength > 0; str[j] = '\0', j++, ArrLength--)
    ;

  int result = 0;
  flag.L_error = 0;
  va_list arg_ptr;
  va_start(arg_ptr, format);

  s21_processFormatString(str, format, &arg_ptr);

  va_end(arg_ptr);

  for (int k = 0; str[k] != '\0'; result++, k++)
    ;

  if (flag.L_error) result = -1;

  return result;
}

void s21_processFormatString(char *str, char *format, va_list *arg_ptr) {
  for (int Index = 0; format[Index] && flag.L_error == 0; Index++) {
    int Precision = -1;
    int Width = 0;
    int *ptrIndex = &Index;

    if (!(format[Index] == '%'))
      s21_function_AddToStr(str, format, Index);
    else if (format[Index] == '%') {
      s21_one_options();
      Index++;

      if (format[Index] == '-' || format[Index] == '+' || format[Index] == ' ')
        s21_function_Prefix(format, ptrIndex);

      if (format[Index] >= 48 && format[Index] <= 57)
        Width = s21_function_Width(format, ptrIndex);

      if (format[Index] == '.') Precision = s21_function_Dot(format, ptrIndex);

      if (format[Index] == 'f')
        s21_function_FltType(str, arg_ptr, Precision, Width);

      if (format[Index] == 'd' || format[Index] == 'u' ||
          format[Index] == 'h' || format[Index] == 'l') {
        int Type = s21_function_IntTypeDef(format, ptrIndex);
        if (flag.lc) s21_function_CharType(str, arg_ptr, Width);
        if (flag.ls) s21_function_StrType(str, arg_ptr, Precision, Width);
        if (!flag.lc && !flag.ls)
          s21_function_IntType(str, arg_ptr, Precision, Type, Width);
      }

      if (format[Index] == 's' && !flag.ls)
        s21_function_StrType(str, arg_ptr, Precision, Width);

      if (format[Index] == 'c' && !flag.lc)
        s21_function_CharType(str, arg_ptr, Width);
    }
  }
}

void s21_function_AddToStr(char *str, char *format, int INDEX) {
  char buffer0[2] = "\0";
  buffer0[0] = format[INDEX];
  s21_strcat(buffer0, str);
}

int s21_function_Dot(char *format, int *ptrINDEX) {
  int Precision = 0;
  (*ptrINDEX)++;
  for (; format[*ptrINDEX] >= 48 && format[*ptrINDEX] <= 57; (*ptrINDEX)++) {
    Precision *= 10;
    Precision += ((int)format[*ptrINDEX] - 48);
  }

  return Precision;
}

int s21_function_Width(char *format, int *ptrINDEX) {
  int Width = 0;
  for (; format[*ptrINDEX] >= 48 && format[*ptrINDEX] <= 57; (*ptrINDEX)++) {
    Width *= 10;
    Width += ((int)format[*ptrINDEX] - 48);
  }

  return Width;
}

int s21_function_IntTypeDef(char *format, int *ptrINDEX) {
  int Type = 0;

  if (format[*ptrINDEX] == 'd') {
    Type = 1;
  }
  if (format[*ptrINDEX] == 'u') {
    Type = 2;
    flag.u = 1;
  }

  if (format[*ptrINDEX] == 'h') {
    (*ptrINDEX)++;
    if (format[*ptrINDEX] == 'd') Type = 3;
    if (format[*ptrINDEX] == 'u') {
      Type = 4;
      flag.u = 1;
    }
  }

  if (format[*ptrINDEX] == 'l') {
    (*ptrINDEX)++;
    if (format[*ptrINDEX] == 'd') Type = 5;
    if (format[*ptrINDEX] == 'u') {
      Type = 6;
      flag.u = 1;
    }
    if (format[*ptrINDEX] == 'c') {
      flag.lc = 1;
    }
    if (format[*ptrINDEX] == 's') {
      flag.ls = 1;
    }
  }

  return Type;
}

void s21_function_FltType(char *str, va_list *arg_ptr, int Precision,
                          int Width) {
  char buffer[8024] = "\0";
  int length = 0;
  int SIGN = 0;
  double number = va_arg(*arg_ptr, double);

  int nanval = S21_IS_NAN(number);
  int infval = S21_IS_INF(number);
  if (number < 0) SIGN = 1;
  if (nanval == 0 && infval == 0)
    s21_function_FltToStr(number, buffer, Precision);
  else
    s21_function_FltNan(buffer, nanval, infval, SIGN);

  for (int i = 0; buffer[i] != '\0' && nanval == 0; i++, length++)
    ;

  if (!flag.plus && flag.space && nanval == 0 && !SIGN) {
    s21_strcat(" ", str);
    length++;
  }

  for (; (Width - (length + flag.plus)) > 0 && nanval == 0 && !flag.minus;
       Width--)
    s21_strcat(" ", str);
  if (flag.plus && !SIGN && nanval == 0) {
    s21_strcat("+", str);
  }

  s21_strcat(buffer, str);
  for (; (Width - (length + flag.plus)) > 0 && nanval == 0 && flag.minus;
       Width--)
    s21_strcat(" ", str);
}

void s21_function_IntType(char *str, va_list *arg_ptr, int Precision, int Type,
                          int Width) {
  char buffer0[8024] = "\0";
  char buffer[8024] = "\0";
  int length = 0;
  int SIGN = 0;

  long long int number = va_arg(*arg_ptr, long long int);
  s21_function_IntToStr(number, buffer0, Type);
  if (buffer0[0] == '-') {
    SIGN = 1;
    for (int i = 1; buffer0[i] != '\0'; buffer[i - 1] = buffer0[i], i++)
      ;
  } else
    s21_strcat(buffer0, buffer);

  if (Precision == 0 && buffer[0] == '0') buffer[0] = '\0';

  for (int i = 0; buffer[i] != '\0'; i++, length++)
    ;
  if ((flag.plus && !flag.u) || SIGN) Width--;

  int WrittenSymbNum = length;
  if ((Precision - length) > 0) WrittenSymbNum = Precision;

  for (; !flag.minus && (Width - WrittenSymbNum) > 0;
       Width--, s21_strcat(" ", str))
    ;

  if (flag.plus && !SIGN && !flag.u) s21_strcat("+", str);
  if (!flag.plus && !SIGN && flag.space && !flag.u) s21_strcat(" ", str);

  if (SIGN) s21_strcat("-", str);

  for (; (Precision - length) > 0; Precision--, s21_strcat("0", str))
    ;

  s21_strcat(buffer, str);
  for (; flag.minus && (Width - WrittenSymbNum) > 0;
       Width--, s21_strcat(" ", str))
    ;
}

void s21_function_StrType(char *str, va_list *arg_ptr, int Precision,
                          int Width) {
  char buffer0[2] = "\0";
  char L_buffer[8024] = "\0";
  char *string;
  wchar_t *L_string;
  int wchar_len = 0;
  int L_buffer_len = 0;

  if (flag.ls) {
    L_string = va_arg(*arg_ptr, wchar_t *);
    for (; L_string[wchar_len]; wchar_len++)
      ;
    s21_function_WchartToStr(L_buffer, L_string);
    for (; L_buffer[L_buffer_len]; L_buffer_len++)
      ;
    if (L_buffer_len == wchar_len)
      string = L_buffer;
    else
      flag.L_error = 1;
  } else
    string = va_arg(*arg_ptr, char *);

  char *start = string;
  int length = 0;
  for (; !flag.L_error && *string != '\0'; string++, length++)
    ;
  string = start;

  if (Precision == -1) Precision = length;
  if (Precision <= length) length = Precision;
  if (flag.L_error) Width = 0;

  for (; !flag.minus && (Width - length) > 0; s21_strcat(" ", str), Width--)
    ;
  for (int i = 0; i != length;
       buffer0[0] = string[i], s21_strcat(buffer0, str), i++)
    ;
  for (; flag.minus && (Width - length) > 0; s21_strcat(" ", str), Width--)
    ;
}

void s21_function_CharType(char *str, va_list *arg_ptr, int Width) {
  char buffer[2] = "\0";
  int character = va_arg(*arg_ptr, int);
  buffer[0] = (char)character;
  for (; !flag.minus && (Width - 1) > 0; s21_strcat(" ", str), Width--)
    ;
  s21_strcat(buffer, str);
  for (; flag.minus && (Width - 1) > 0; s21_strcat(" ", str), Width--)
    ;
}

void s21_function_FltToStr(double d_number, char *buffer, int Precision) {
  char buffer0[8024] = "\0";
  char buffer1[8024] = "\0";
  char buffer2[8024] = "\0";
  int IntDigits = 0;
  int FltDigits = 0;
  long long int POW_FLT = 1;
  int Range = 17;
  int SIGN = 0;

  if (Precision == -1) Precision = 6;
  if (d_number < 0) {
    SIGN = 1;
    d_number = -d_number;
  }
  double number_reduced = d_number;

  for (double A = d_number; A >= 1.0; A /= 10.0, IntDigits++)
    ;
  for (int B = IntDigits; B > Range; number_reduced /= 10.0, B--)
    ;
  for (int t = -(IntDigits - Range); t > 0; t--, POW_FLT *= 10, FltDigits++)
    ;

  long long int IntPart = (long long int)number_reduced;
  double FltPart = (number_reduced * POW_FLT) - IntPart * POW_FLT;
  long long int IntFltPart = (long long int)FltPart;
  s21_function_IntToStr(IntPart, buffer0, 0);
  s21_function_IntToStr(IntFltPart, buffer1, 0);

  if (IntFltPart == 0) FltDigits = 0;
  if (IntDigits >= Range) {
    for (int i = 0; i < Precision; i++) buffer1[i] = '0';
    for (int i = Range; i < (IntDigits); i++) buffer0[i] = '0';
  } else {
    if (Precision >= FltDigits)
      for (int i = FltDigits; i < Precision; buffer1[i] = '0', i++)
        ;  // {buffer1[i]='0'; }}
    if (Precision < FltDigits) {
      if (buffer1[Precision] > 52) buffer1[Precision - 1] += 1;
      buffer1[Precision] = '\0';
    }
  }

  if (SIGN) s21_strcat("-", buffer2);
  s21_strcat(buffer0, buffer2);
  if (Precision != 0) {
    s21_strcat(".", buffer2);
    s21_strcat(buffer1, buffer2);
  }

  s21_strcat(buffer2, buffer);
}

void s21_function_IntToStr(long long int number, char *str, int type) {
  char local_buffer[8024] = "\0";
  int k = 0;
  int SIGN = 0;
  long long int Check = number;

  if (type == 0) Check = Check;
  if (type == 1) Check = (int)Check;
  if (type == 2) Check = (unsigned int)Check;
  if (type == 3) Check = (short int)Check;
  if (type == 4) Check = (unsigned short int)Check;
  if (type == 5) Check = (long int)Check;
  if (type == 6) Check = (unsigned long int)Check;

  if (Check < 0) {
    SIGN = 1;
    Check = -Check;
  }
  long long int C = Check;
  for (int i = 0; C != 0; i++, k++) {
    long long int A = C / 10;
    long long int B = C - A * 10;
    C = A;
    local_buffer[i] = B + '0';
  }

  if (Check == 0) {
    local_buffer[0] = '0';
    k++;
  }

  k -= 1;
  int j = 0;
  if (SIGN) {
    str[0] = '-';
    j++;
  }
  for (; k != -1; k--, j++) {
    str[j] = local_buffer[k];
  }
  str[j] = '\0';
}

void s21_function_Prefix(char *format, int *ptrINDEX) {
  for (; (format[*ptrINDEX] == '-' || format[*ptrINDEX] == '+' ||
          format[*ptrINDEX] == ' ');
       (*ptrINDEX)++) {
    if (format[*ptrINDEX] == '-') flag.minus = 1;
    if (format[*ptrINDEX] == '+') flag.plus = 1;
    if (format[*ptrINDEX] == ' ') flag.space = 1;
  }
}

void s21_function_FltNan(char *buffer, int nanval, int infval, int SIGN) {
  char buf0[4] = "nan\0";
  char buf1[5] = "-nan\0";
  char buf2[4] = "inf\0";
  char buf3[5] = "-inf\0";

  if (nanval && !SIGN) s21_strcat(buf0, buffer);
  if (nanval && SIGN) s21_strcat(buf1, buffer);
  if (infval && !SIGN) s21_strcat(buf2, buffer);
  if (infval && SIGN) s21_strcat(buf3, buffer);
}

void s21_function_WchartToStr(char *buf, const wchar_t *tmp) {
  int i = 0;
  while (tmp[i]) {
    buf[i] = tmp[i];
    i++;
  }
  buf[i] = '\0';
}
