#include "s21_string.h"

#include "s21_error_list.h"

void *s21_memchr(const void *str, int c, s21_size_t n) {
  const unsigned char *bytes = (const unsigned char *)str;
  void *result = S21_NULL;
  s21_size_t i = 0;
  while (i < n && result == S21_NULL) {
    if (bytes[i] == (unsigned char)c) {
      result = (void *)(bytes + i);
    }
    i++;
  }
  return result;
}

int s21_memcmp(const void *str1, const void *str2, s21_size_t n) {
  const unsigned char *first = (const unsigned char *)str1;
  const unsigned char *second = (const unsigned char *)str2;
  int result = 0;
  s21_size_t i = 0;
  while (i < n && result == 0) {
    result = (int)first[i] - (int)second[i];
    i++;
  }
  return result;
}

void *s21_memcpy(void *dest, const void *src, s21_size_t n) {
  unsigned char *to = (unsigned char *)dest;
  const unsigned char *from = (const unsigned char *)src;
  for (s21_size_t i = 0; i < n; i++) {
    to[i] = from[i];
  }
  return dest;
}

void *s21_memset(void *str, int c, s21_size_t n) {
  unsigned char *bytes = (unsigned char *)str;
  for (s21_size_t i = 0; i < n; i++) {
    bytes[i] = (unsigned char)c;
  }
  return str;
}

char *s21_strncat(char *dest, const char *src, s21_size_t n) {
  s21_size_t dest_len = s21_strlen(dest);
  s21_size_t i = 0;
  while (i < n && src[i] != '\0') {
    dest[dest_len + i] = src[i];
    i++;
  }
  dest[dest_len + i] = '\0';
  return dest;
}

char *s21_strchr(const char *str, int c) {
  char *result = S21_NULL;
  s21_size_t i = 0;
  while (result == S21_NULL && (str[i] != '\0' || c == '\0')) {
    if (str[i] == (char)c) {
      result = (char *)(str + i);
    }
    if (str[i] != '\0') {
      i++;
    } else {
      break;
    }
  }
  return result;
}

int s21_strncmp(const char *str1, const char *str2, s21_size_t n) {
  int result = 0;
  s21_size_t i = 0;
  while (i < n && result == 0 && (str1[i] != '\0' || str2[i] != '\0')) {
    result = (unsigned char)str1[i] - (unsigned char)str2[i];
    i++;
  }
  return result;
}

char *s21_strncpy(char *dest, const char *src, s21_size_t n) {
  s21_size_t i = 0;
  while (i < n && src[i] != '\0') {
    dest[i] = src[i];
    i++;
  }
  while (i < n) {
    dest[i] = '\0';
    i++;
  }
  return dest;
}

s21_size_t s21_strcspn(const char *str1, const char *str2) {
  s21_size_t len = 0;
  int found = 0;
  while (str1[len] != '\0' && !found) {
    found = s21_strchr(str2, str1[len]) != S21_NULL;
    if (!found) {
      len++;
    }
  }
  return len;
}

s21_size_t s21_strlen(const char *str) {
  s21_size_t len = 0;
  while (str[len] != '\0') {
    len++;
  }
  return len;
}

char *s21_strpbrk(const char *str1, const char *str2) {
  char *result = S21_NULL;
  s21_size_t i = 0;
  while (str1[i] != '\0' && result == S21_NULL) {
    if (s21_strchr(str2, str1[i]) != S21_NULL) {
      result = (char *)(str1 + i);
    }
    i++;
  }
  return result;
}

char *s21_strrchr(const char *str, int c) {
  char *result = S21_NULL;
  s21_size_t i = 0;
  while (str[i] != '\0') {
    if (str[i] == (char)c) {
      result = (char *)(str + i);
    }
    i++;
  }
  if (c == '\0') {
    result = (char *)(str + i);
  }
  return result;
}

char *s21_strstr(const char *haystack, const char *needle) {
  char *result = S21_NULL;
  s21_size_t needle_len = s21_strlen(needle);
  s21_size_t i = 0;
  if (needle_len == 0) {
    result = (char *)haystack;
  }
  while (haystack[i] != '\0' && result == S21_NULL) {
    if (s21_strncmp(haystack + i, needle, needle_len) == 0) {
      result = (char *)(haystack + i);
    }
    i++;
  }
  return result;
}

char *s21_strtok(char *str, const char *delim) {
  static char *ptr = S21_NULL;
  char *result = S21_NULL;
  if (str != S21_NULL) {
    ptr = str;
  }
  if (ptr != S21_NULL && *ptr != '\0') {
    int need_skip = 1;
    while (*ptr != '\0' && need_skip) {
      int is_delim = 0;
      s21_size_t d = 0;
      while (delim[d] != '\0' && !is_delim) {
        if (*ptr == delim[d]) {
          is_delim = 1;
        }
        d++;
      }
      if (is_delim) {
        ptr++;
      } else {
        need_skip = 0;
      }
    }
    if (*ptr != '\0') {
      result = ptr;
      int in_token = 1;
      while (*ptr != '\0' && in_token) {
        int is_delim = 0;
        s21_size_t d = 0;
        while (delim[d] != '\0' && !is_delim) {
          if (*ptr == delim[d]) {
            is_delim = 1;
          }
          d++;
        }
        if (is_delim) {
          in_token = 0;
        } else {
          ptr++;
        }
      }
      if (*ptr != '\0') {
        *ptr = '\0';
        ptr++;
      }
    }
  }
  return result;
}

char *s21_strerror(int errnum) {
  char *result = S21_NULL;
  s21_size_t count = S21_MAX_ERR;
  if (errnum >= 0 && (s21_size_t)errnum < count) {
    result = (char *)s21_error_list[errnum];
  } else {
    static char buf[32] = "Unknown error ";
    int len = 14;
    int num = errnum;
    if (num < 0) {
      buf[len++] = '-';
      num = -num;
    }
    if (num == 0) {
      buf[len++] = '0';
    } else {
      char digits[12];
      int d_idx = 0;
      while (num > 0) {
        digits[d_idx++] = (num % 10) + '0';
        num /= 10;
      }
      while (d_idx > 0) {
        buf[len++] = digits[--d_idx];
      }
    }
    buf[len] = '\0';
    result = buf;
  }
  return result;
}
