#include "s21_string.h"

void s21_init_format(s21_format *params) {
  params->minus = 0;
  params->plus = 0;
  params->space = 0;
  params->width = 0;
  params->precision = 0;
  params->precision_set = 0;
  params->length = '\0';
  params->spec = '\0';
}

int s21_is_digit(char c) { return c >= '0' && c <= '9'; }

int s21_is_specifier(char c) {
  const char *specs = "cdfsu%";
  int result = 0;
  int i = 0;
  while (specs[i] != '\0' && result == 0) {
    if (specs[i] == c) {
      result = 1;
    }
    i++;
  }
  return result;
}

static int s21_parse_number(const char **format) {
  int number = 0;
  while (s21_is_digit(**format)) {
    number = number * 10 + (**format - '0');
    (*format)++;
  }
  return number;
}

static void s21_apply_flag(s21_format *params, char flag) {
  if (flag == '-') {
    params->minus = 1;
  }
  if (flag == '+') {
    params->plus = 1;
  }
  if (flag == ' ') {
    params->space = 1;
  }
}

static void s21_parse_flags(const char **format, s21_format *params) {
  int is_flag = 1;
  while (is_flag) {
    is_flag = **format == '-' || **format == '+' || **format == ' ';
    if (is_flag) {
      s21_apply_flag(params, **format);
      (*format)++;
    }
  }
}

static void s21_parse_width(const char **format, s21_format *params) {
  params->width = s21_parse_number(format);
}

static void s21_parse_precision(const char **format, s21_format *params) {
  if (**format == '.') {
    params->precision_set = 1;
    (*format)++;
    params->precision = s21_parse_number(format);
  }
}

static void s21_parse_length(const char **format, s21_format *params) {
  if (**format == 'h' || **format == 'l') {
    params->length = **format;
    (*format)++;
  }
}

const char *s21_parse_format(const char *format, s21_format *params,
                             va_list *args) {
  (void)args;
  s21_init_format(params);
  s21_parse_flags(&format, params);
  s21_parse_width(&format, params);
  s21_parse_precision(&format, params);
  s21_parse_length(&format, params);
  if (s21_is_specifier(*format)) {
    params->spec = *format;
    format++;
  }
  if (params->plus) {
    params->space = 0;
  }
  return format;
}
