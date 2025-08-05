#include "s21_string.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  unsigned char *massiv = (unsigned char *)str;
  unsigned char *result = s21_NULL;

  for (s21_size_t i = 0; i < n; i++) {
    if (massiv[i] == c) {
      result = &massiv[i];
      i = n + 1;
    }
  }
  return result;
}

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  unsigned char *massiv1 = (unsigned char *)str1;
  unsigned char *massiv2 = (unsigned char *)str2;
  int result = 0;

  for (s21_size_t i = 0; i < n; i++) {
    if (*massiv1 != *massiv2) {
      result = *massiv1 - *massiv2;
      i = n;
    }
    massiv1++;
    massiv2++;
  }
  return result;
}

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  unsigned char *massiv1 = (unsigned char *)dest;
  unsigned char *massiv2 = (unsigned char *)src;

  for (s21_size_t i = 0; i < n; i++) {
    massiv1[i] = massiv2[i];
  }
  return massiv1;
}

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *mem_ptr = (unsigned char *)str;
  while (n--) *mem_ptr++ = (unsigned char)c;
  return str;
}

char *s21_strncat(char *dest, const char *src, s21_size_t n) {
  char *dest_start = dest;
  while (*dest != '\0') {
    dest++;
  }

  while (n > 0 && *src != '\0') {
    *dest = *src;
    dest++;
    src++;
    n--;
  }
  *dest = '\0';
  return dest_start;
}

char *s21_strchr(const char *str, int c) {
  const char *result = s21_NULL;
  int x = s21_strlen(str) + 1;
  int stop = 0;
  for (int i = 0; i < x && !stop; i++) {
    if (str[i] == c) {
      result = (str + i);
      stop = 1;
      ;
    }
  }
  return (char *)result;
}

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  int res;

  if (n == 0)
    res = 0;
  else {
    for (long unsigned int k = 1; *str1 && *str1 == *str2 && k < n;
         k++, str1++, str2++)
      ;

    res = (int)*str1 - (int)*str2;
  }

  return res;
}

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  return (char *)s21_memcpy(dest, src, n);
}

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  const char *str2_start = str2;
  int FLAG = 1;
  int res = 0;

  for (int i = 0; *str1 && FLAG; str1++, i++) {
    for (int j = 0; *str2 && FLAG; str2++, j++) {
      if (*str1 == *str2) FLAG = 0;
    }
    str2 = str2_start;

    if (FLAG)
      res = i + 1;
    else
      res = i;
  }
  return res;
}

s21_size_t s21_strlen(const char *str) {
  s21_size_t len = 0;
  if (str == s21_NULL) {
    len = 0;
  } else {
    for (; str[len] != '\0'; len++)
      ;
  }
  return len;
}

char *s21_strpbrk(const char *str1, const char *str2) {
  for (int i = 0; str1[i] != '\0'; i++) {
    for (int j = 0; str2[j] != '\0'; j++) {
      if (str1[i] == str2[j]) {
        return (char *)(str1 + i);
      }
    }
  }
  return s21_NULL;
}

char *s21_strrchr(const char *str, int c) {
  const char *ptr = s21_NULL;
  if (str != s21_NULL) {
    while (*str != '\0') {
      if (*str == (char)c) {
        ptr = str;
      }
      str++;
    }
  }
  return (char *)ptr;
}

char *s21_strstr(const char *haystack, const char *needle) {
  if (*needle == '\0') {
    return (char *)haystack;
  }

  const char *result = s21_NULL;
  const char *n1;
  const char *n2;
  const char *n1_advance = haystack;

  for (n2 = &needle[1]; *n2; ++n2) {
    n1_advance++;
  }

  for (n1 = haystack; *n1_advance; n1_advance++, n1++) {
    const char *temp_result = n1;
    for (n2 = needle; *n2 && *n1 == *n2; n1++, n2++) {
    }
    if (*n2 == '\0') {
      result = temp_result;
      return (char *)result;
    }
    n1 = temp_result;
  }
  return (char *)result;
}

char *s21_strtok(char *str, const char *delim) {
  static char *lastToken = s21_NULL;

  if (str != s21_NULL) {
    lastToken = str;
  } else {
    if (lastToken == s21_NULL) {
      return s21_NULL;
    }
    str = lastToken;
  }

  char *token = str;
  while (*str) {
    if (s21_strchr(delim, *str) != s21_NULL) {
      if (token != str) {
        *str = '\0';
        lastToken = str + 1;
        return token;
      } else {
        token = str + 1;
      }
    }
    str++;
  }
  lastToken = s21_NULL;
  if (token == str) {
    return s21_NULL;
  } else {
    return token;
  }
}

// BONUS_Part5

void *s21_to_upper(const char *str) {
  char *result = s21_NULL;

  if (str != s21_NULL) {
    result = calloc(s21_strlen(str) + 1, 1);

    for (s21_size_t i = 0; i < s21_strlen(str); i++) {
      char res_temp = str[i];

      if (res_temp >= 'a' && res_temp <= 'z') {
        res_temp -= 32;
      }
      result[i] = res_temp;
    }
  }

  return (void *)result;
}

void *s21_to_lower(const char *str) {
  char *result = s21_NULL;

  if (str != s21_NULL) {
    result = calloc(s21_strlen(str) + 1, 1);

    for (s21_size_t i = 0; i < s21_strlen(str); i++) {
      char res_temp = str[i];

      if (res_temp >= 'A' && res_temp <= 'Z') {
        res_temp += 32;
      }
      result[i] = res_temp;
    }
  }
  return (void *)result;
}

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  s21_size_t src_len = 0;
  s21_size_t str_len = 0;
  char *result = s21_NULL;

  if (src != s21_NULL) {
    src_len = s21_strlen(src);
  }

  if (str != s21_NULL) {
    str_len = s21_strlen(str);
  }

  if (start_index <= src_len) {
    result = (char *)calloc(src_len + str_len + 1, sizeof(char));

    s21_memcpy(result, src, start_index);
    s21_memcpy(result + start_index, str, str_len);
    s21_memcpy(result + start_index + str_len, src + start_index,
               src_len - start_index);

    result[src_len + str_len] = '\0';
  }

  return (void *)result;
}

void *s21_trim(const char *src, const char *trim_chars) {
  s21_size_t src_len = 0;
  char *result = s21_NULL;

  if (src != s21_NULL) {
    src_len = s21_strlen(src);
  }

  result = (char *)calloc(src_len + 1, sizeof(char));

  s21_size_t start_index = 0;
  while (start_index < src_len && s21_strchr(trim_chars, src[start_index])) {
    start_index++;
  }

  s21_size_t end_index = src_len;
  while (end_index > start_index &&
         s21_strchr(trim_chars, src[end_index - 1])) {
    end_index--;
  }

  for (s21_size_t i = start_index; i < end_index; i++) {
    result[i - start_index] = src[i];
  }

  result[end_index - start_index] = '\0';

  return (void *)result;
}

#ifdef __APPLE__
char *errlist[107] = {"Undefined error: 0",
                      "Operation not permitted",
                      "No such file or directory",
                      "No such process",
                      "Interrupted system call",
                      "Input/output error",
                      "Device not configured",
                      "Argument list too long",
                      "Exec format error",
                      "Bad file descriptor",
                      "No child processes",
                      "Resource deadlock avoided",
                      "Cannot allocate memory",
                      "Permission denied",
                      "Bad address",
                      "Block device required",
                      "Resource busy",
                      "File exists",
                      "Cross-device link",
                      "Operation not supported by device",
                      "Not a directory",
                      "Is a directory",
                      "Invalid argument",
                      "Too many open files in system",
                      "Too many open files",
                      "Inappropriate ioctl for device",
                      "Text file busy",
                      "File too large",
                      "No space left on device",
                      "Illegal seek",
                      "Read-only file system",
                      "Too many links",
                      "Broken pipe",
                      "Numerical argument out of domain",
                      "Result too large",
                      "Resource temporarily unavailable",
                      "Operation now in progress",
                      "Operation already in progress",
                      "Socket operation on non-socket",
                      "Destination address required",
                      "Message too long",
                      "Protocol wrong type for socket",
                      "Protocol not available",
                      "Protocol not supported",
                      "Socket type not supported",
                      "Operation not supported",
                      "Protocol family not supported",
                      "Address family not supported by protocol family",
                      "Address already in use",
                      "Can't assign requested address",
                      "Network is down",
                      "Network is unreachable",
                      "Network dropped connection on reset",
                      "Software caused connection abort",
                      "Connection reset by peer",
                      "No buffer space available",
                      "Socket is already connected",
                      "Socket is not connected",
                      "Can't send after socket shutdown",
                      "Too many references: can't splice",
                      "Operation timed out",
                      "Connection refused",
                      "Too many levels of symbolic links",
                      "File name too long",
                      "Host is down",
                      "No route to host",
                      "Directory not empty",
                      "Too many processes",
                      "Too many users",
                      "Disc quota exceeded",
                      "Stale NFS file handle",
                      "Too many levels of remote in path",
                      "RPC struct is bad",
                      "RPC version wrong",
                      "RPC prog. not avail",
                      "Program version wrong",
                      "Bad procedure for program",
                      "No locks available",
                      "Function not implemented",
                      "Inappropriate file type or format",
                      "Authentication error",
                      "Need authenticator",
                      "Device power is off",
                      "Device error",
                      "Value too large to be stored in data type",
                      "Bad executable (or shared library)",
                      "Bad CPU type in executable",
                      "Shared library version mismatch",
                      "Malformed Mach-o file",
                      "Operation canceled",
                      "Identifier removed",
                      "No message of desired type",
                      "Illegal byte sequence",
                      "Attribute not found",
                      "Bad message",
                      "EMULTIHOP (Reserved)",
                      "No message available on STREAM",
                      "ENOLINK (Reserved)",
                      "No STREAM resources",
                      "Not a STREAM",
                      "Protocol error",
                      "STREAM ioctl timeout",
                      "Operation not supported on socket",
                      "Policy not found",
                      "State not recoverable",
                      "Previous owner died",
                      "Interface output queue is full"};
#endif

#ifdef __linux
char *errlist[134] = {"Success",
                      "Operation not permitted",
                      "No such file or directory",
                      "No such process",
                      "Interrupted system call",
                      "Input/output error",
                      "No such device or address",
                      "Argument list too long",
                      "Exec format error",
                      "Bad file descriptor",
                      "No child processes",
                      "Resource temporarily unavailable",
                      "Cannot allocate memory",
                      "Permission denied",
                      "Bad address",
                      "Block device required",
                      "Device or resource busy",
                      "File exists",
                      "Invalid cross-device link",
                      "No such device",
                      "Not a directory",
                      "Is a directory",
                      "Invalid argument",
                      "Too many open files in system",
                      "Too many open files",
                      "Inappropriate ioctl for device",
                      "Text file busy",
                      "File too large",
                      "No space left on device",
                      "Illegal seek",
                      "Read-only file system",
                      "Too many links",
                      "Broken pipe",
                      "Numerical argument out of domain",
                      "Numerical result out of range",
                      "Resource deadlock avoided",
                      "File name too long",
                      "No locks available",
                      "Function not implemented",
                      "Directory not empty",
                      "Too many levels of symbolic links",
                      "Unknown error 41",
                      "No message of desired type",
                      "Identifier removed",
                      "Channel number out of range",
                      "Level 2 not synchronized",
                      "Level 3 halted",
                      "Level 3 reset",
                      "Link number out of range",
                      "Protocol driver not attached",
                      "No CSI structure available",
                      "Level 2 halted",
                      "Invalid exchange",
                      "Invalid request descriptor",
                      "Exchange full",
                      "No anode",
                      "Invalid request code",
                      "Invalid slot",
                      "Unknown error 58",
                      "Bad font file format",
                      "Device not a stream",
                      "No data available",
                      "Timer expired",
                      "Out of streams resources",
                      "Machine is not on the network",
                      "Package not installed",
                      "Object is remote",
                      "Link has been severed",
                      "Advertise error",
                      "Srmount error",
                      "Communication error on send",
                      "Protocol error",
                      "Multihop attempted",
                      "RFS specific error",
                      "Bad message",
                      "Value too large for defined data type",
                      "Name not unique on network",
                      "File descriptor in bad state",
                      "Remote address changed",
                      "Can not access a needed shared library",
                      "Accessing a corrupted shared library",
                      ".lib section in a.out corrupted",
                      "Attempting to link in too many shared libraries",
                      "Cannot exec a shared library directly",
                      "Invalid or incomplete multibyte or wide character",
                      "Interrupted system call should be restarted",
                      "Streams pipe error",
                      "Too many users",
                      "Socket operation on non-socket",
                      "Destination address required",
                      "Message too long",
                      "Protocol wrong type for socket",
                      "Protocol not available",
                      "Protocol not supported",
                      "Socket type not supported",
                      "Operation not supported",
                      "Protocol family not supported",
                      "Address family not supported by protocol",
                      "Address already in use",
                      "Cannot assign requested address",
                      "Network is down",
                      "Network is unreachable",
                      "Network dropped connection on reset",
                      "Software caused connection abort",
                      "Connection reset by peer",
                      "No buffer space available",
                      "Transport endpoint is already connected",
                      "Transport endpoint is not connected",
                      "Cannot send after transport endpoint shutdown",
                      "Too many references: cannot splice",
                      "Connection timed out",
                      "Connection refused",
                      "Host is down",
                      "No route to host",
                      "Operation already in progress",
                      "Operation now in progress",
                      "Stale file handle",
                      "Structure needs cleaning",
                      "Not a XENIX named type file",
                      "No XENIX semaphores available",
                      "Is a named type file",
                      "Remote I/O error",
                      "Disk quota exceeded",
                      "No medium found",
                      "Wrong medium type",
                      "Operation canceled",
                      "Required key not available",
                      "Key has expired",
                      "Key has been revoked",
                      "Key was rejected by service",
                      "Owner died",
                      "State not recoverable",
                      "Operation not possible due to RF-kill",
                      "Memory page has hardware error"};
#endif

void s21_int_to_str(int num, char *str) {
  int i = 0;
  int j = 0;
  int FLAG = 0;
  char buff[8024] = "\0";

  if (num < 0) {
    buff[i] = '-';
    i++;
    str[j] = '-';
    j++;
    num = -num;
    FLAG = 1;
  }

  while (num != 0) {
    int A = num / 10;
    int B = num - A * 10;
    buff[i] = B + '0';
    i++;
    num = A;
  }
  i--;

  if (FLAG) {
    for (; buff[i] != '-'; j++, i--) {
      str[j] = buff[i];
    }
  }

  else {
    for (; i != -1; j++, i--) {
      str[j] = buff[i];
    }
  }
}

void s21_strcat(char *buff, char *str) {
  int i = 0;
  int j = 0;
  for (; str[i]; i++)
    ;
  for (; buff[j]; j++) {
    str[j + i] = buff[j];
  }

  str[i + j] = '\0';
}

char *s21_strerror(int errnum) {
  char *err = "\0";
  char str[8024] = "\0";
  char buff[8024] = "\0";

  if (errnum >= 0 && errnum < ERR_MAX) {
    err = errlist[errnum];
  }

  else {
    s21_int_to_str(errnum, str);
    s21_strcat(ERROR, buff);
    s21_strcat(str, buff);
    err = buff;
  }

  return err;
}