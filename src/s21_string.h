#ifndef S21_STRING_H_
#define S21_STRING_H_

#include <stdarg.h>
#include <stddef.h>

#define S21_NULL ((void *)0)

typedef size_t s21_size_t;

typedef struct {
  int minus;
  int plus;
  int space;
  int width;
  int precision;
  int precision_set;
  char length;
  char spec;
} s21_format;

int s21_sprintf(char *str, const char *format, ...);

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
s21_size_t s21_strlen(const char *str);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strrchr(const char *str, int c);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strtok(char *str, const char *delim);

void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, s21_size_t start_index);
void *s21_trim(const char *src, const char *trim_chars);

const char *s21_parse_format(const char *format, s21_format *params,
                             va_list *args);
void s21_init_format(s21_format *params);
int s21_is_digit(char c);
int s21_is_specifier(char c);
void s21_reverse(char *str, int len);
int s21_write_char(char **dst, char c);
int s21_write_repeat(char **dst, char c, int count);
int s21_write_string(char **dst, const char *src, int len);
int s21_utoa(unsigned long value, char *buffer);
int s21_ftoa_fixed(double value, char *buffer, int precision);
long double s21_pow10_int(int power);
long double s21_round_to_precision(long double value, int precision);

#endif
