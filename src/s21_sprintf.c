#include "s21_string.h"

static int s21_is_signed_spec(char spec) { return spec == 'd' || spec == 'f'; }

static long s21_get_signed_arg(s21_format params, va_list *args) {
  long value = 0;
  if (params.length == 'l') {
    value = va_arg(*args, long);
  } else {
    value = va_arg(*args, int);
    if (params.length == 'h') {
      value = (short)value;
    }
  }
  return value;
}

static unsigned long s21_get_unsigned_arg(s21_format params, va_list *args) {
  unsigned long value = 0;
  if (params.length == 'l') {
    value = va_arg(*args, unsigned long);
  } else {
    value = va_arg(*args, unsigned int);
    if (params.length == 'h') {
      value = (unsigned short)value;
    }
  }
  return value;
}

static int s21_emit_field(char **dst, const char *text, int len,
                          s21_format params) {
  int written = 0;
  int padding = params.width > len ? params.width - len : 0;
  if (!params.minus) {
    written += s21_write_repeat(dst, ' ', padding);
  }
  written += s21_write_string(dst, text, len);
  if (params.minus) {
    written += s21_write_repeat(dst, ' ', padding);
  }
  return written;
}

static int s21_add_sign(char *field, s21_format params, int negative) {
  int len = 0;
  if (negative) {
    field[len++] = '-';
  }
  if (!negative && params.plus && s21_is_signed_spec(params.spec)) {
    field[len++] = '+';
  }
  if (!negative && params.space && s21_is_signed_spec(params.spec)) {
    field[len++] = ' ';
  }
  return len;
}

static int s21_format_integer(char **dst, s21_format params, va_list *args) {
  char digits[64];
  char field[96];
  int negative = 0;
  unsigned long value = 0;
  if (params.spec == 'd') {
    long signed_value = s21_get_signed_arg(params, args);
    negative = signed_value < 0;
    value =
        negative ? (unsigned long)(-signed_value) : (unsigned long)signed_value;
  } else {
    value = s21_get_unsigned_arg(params, args);
  }
  int digit_len = s21_utoa(value, digits);
  if (params.precision_set && params.precision == 0 && value == 0) {
    digit_len = 0;
  }
  int zeroes = params.precision > digit_len ? params.precision - digit_len : 0;
  int len = s21_add_sign(field, params, negative);
  for (int i = 0; i < zeroes; i++) {
    field[len++] = '0';
  }
  for (int i = 0; i < digit_len; i++) {
    field[len++] = digits[i];
  }
  return s21_emit_field(dst, field, len, params);
}

static int s21_format_string(char **dst, s21_format params, va_list *args) {
  const char *value = va_arg(*args, const char *);
  int len = 0;
  if (value == S21_NULL) {
    value = "(null)";
  }
  while (value[len] != '\0' &&
         (!params.precision_set || len < params.precision)) {
    len++;
  }
  return s21_emit_field(dst, value, len, params);
}

static int s21_format_char(char **dst, s21_format params, va_list *args) {
  char value = (char)va_arg(*args, int);
  return s21_emit_field(dst, &value, 1, params);
}

static int s21_format_percent(char **dst, s21_format params) {
  char value = '%';
  return s21_emit_field(dst, &value, 1, params);
}

static int s21_format_float(char **dst, s21_format params, va_list *args) {
  char digits[256];
  char field[288];
  double value = va_arg(*args, double);
  int negative = value < 0.0;
  int precision = params.precision_set ? params.precision : 6;
  int len = 0;
  if (negative) {
    value = -value;
  }
  int digit_len = s21_ftoa_fixed(value, digits, precision);
  len = s21_add_sign(field, params, negative);
  for (int i = 0; i < digit_len; i++) {
    field[len++] = digits[i];
  }
  return s21_emit_field(dst, field, len, params);
}

static int s21_dispatch(char **dst, s21_format params, va_list *args) {
  int written = 0;
  if (params.spec == 'd' || params.spec == 'u') {
    written = s21_format_integer(dst, params, args);
  } else if (params.spec == 's') {
    written = s21_format_string(dst, params, args);
  } else if (params.spec == 'c') {
    written = s21_format_char(dst, params, args);
  } else if (params.spec == '%') {
    written = s21_format_percent(dst, params);
  } else if (params.spec == 'f') {
    written = s21_format_float(dst, params, args);
  }
  return written;
}

int s21_sprintf(char *str, const char *format, ...) {
  if (str == S21_NULL || format == S21_NULL) {
    return -1;
  }
  char *dst = str;
  char *start = str;
  va_list args;
  va_start(args, format);
  while (*format != '\0') {
    if (*format == '%') {
      s21_format params;
      format = s21_parse_format(format + 1, &params, &args);
      s21_dispatch(&dst, params, &args);
    } else {
      s21_write_char(&dst, *format);
      format++;
    }
  }
  *dst = '\0';
  va_end(args);
  return (int)(dst - start);
}
