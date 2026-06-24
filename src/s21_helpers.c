#include "s21_string.h"

void s21_reverse(char *str, int len) {
  int left = 0;
  int right = len - 1;
  while (left < right) {
    char tmp = str[left];
    str[left] = str[right];
    str[right] = tmp;
    left++;
    right--;
  }
}

int s21_write_char(char **dst, char c) {
  **dst = c;
  (*dst)++;
  return 1;
}

int s21_write_repeat(char **dst, char c, int count) {
  int written = 0;
  while (written < count) {
    written += s21_write_char(dst, c);
  }
  return written;
}

int s21_write_string(char **dst, const char *src, int len) {
  int written = 0;
  while (written < len) {
    written += s21_write_char(dst, src[written]);
  }
  return written;
}

int s21_utoa(unsigned long value, char *buffer) {
  int len = 0;
  if (value == 0) {
    buffer[len++] = '0';
  }
  while (value > 0) {
    buffer[len++] = (char)('0' + value % 10UL);
    value /= 10UL;
  }
  s21_reverse(buffer, len);
  buffer[len] = '\0';
  return len;
}

long double s21_pow10_int(int power) {
  long double result = 1.0L;
  int i = 0;
  while (i < power) {
    result *= 10.0L;
    i++;
  }
  return result;
}

static unsigned long long s21_round_scaled(long double value,
                                           unsigned long long scale) {
  long double scaled = value * (long double)scale;
  unsigned long long whole = (unsigned long long)scaled;
  long double fraction = scaled - (long double)whole;
  long double eps = 1e-12L;
  int round_up = fraction > 0.5L + eps;
  if (fraction > 0.5L - eps && fraction < 0.5L + eps) {
    round_up = whole % 2U != 0U;
  }
  if (round_up) whole++;
  return whole;
}

long double s21_round_to_precision(long double value, int precision) {
  unsigned long long scale = (unsigned long long)s21_pow10_int(precision);
  unsigned long long rounded = s21_round_scaled(value, scale);
  return (long double)rounded / (long double)scale;
}

static int s21_write_fraction(char *buffer, unsigned long long fraction,
                              int precision) {
  int len = 0;
  char digits[64];
  while (len < precision) {
    digits[len++] = (char)('0' + fraction % 10U);
    fraction /= 10U;
  }
  s21_reverse(digits, len);
  for (int i = 0; i < len; i++) {
    buffer[i] = digits[i];
  }
  return len;
}

int s21_ftoa_fixed(double value, char *buffer, int precision) {
  int len = 0;
  if (precision < 0) {
    precision = 6;
  }
  unsigned long long scale = (unsigned long long)s21_pow10_int(precision);
  unsigned long long scaled = s21_round_scaled(value, scale);
  unsigned long long integer = scaled / scale;
  unsigned long long fraction = scaled % scale;
  len = s21_utoa((unsigned long)integer, buffer);
  if (precision > 0) {
    buffer[len++] = '.';
    len += s21_write_fraction(buffer + len, fraction, precision);
  }
  buffer[len] = '\0';
  return len;
}
