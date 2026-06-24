#include <stdlib.h>

#include "s21_string.h"

void *s21_to_lower(const char *str) {
  void *result = S21_NULL;
  if (str != S21_NULL) {
    s21_size_t len = 0;
    while (str[len] != '\0') {
      len++;
    }
    char *new_str = malloc(len + 1);
    if (new_str != S21_NULL) {
      for (s21_size_t i = 0; i < len; i++) {
        char c = str[i];
        if (c >= 'A' && c <= 'Z') {
          c = c + ('a' - 'A');
        }
        new_str[i] = c;
      }
      new_str[len] = '\0';
      result = new_str;
    }
  }
  return result;
}

void *s21_to_upper(const char *str) {
  void *result = S21_NULL;
  if (str != S21_NULL) {
    s21_size_t len = 0;
    while (str[len] != '\0') {
      len++;
    }
    char *new_str = malloc(len + 1);
    if (new_str != S21_NULL) {
      for (s21_size_t i = 0; i < len; i++) {
        char c = str[i];
        if (c >= 'a' && c <= 'z') {
          c = c - ('a' - 'A');
        }
        new_str[i] = c;
      }
      new_str[len] = '\0';
      result = new_str;
    }
  }
  return result;
}

void *s21_insert(const char *src, const char *str, s21_size_t start_index) {
  void *result = S21_NULL;
  if (src != S21_NULL && str != S21_NULL) {
    s21_size_t src_len = 0;
    while (src[src_len] != '\0') {
      src_len++;
    }
    if (start_index <= src_len) {
      s21_size_t str_len = 0;
      while (str[str_len] != '\0') {
        str_len++;
      }
      char *new_str = malloc(src_len + str_len + 1);
      if (new_str != S21_NULL) {
        s21_size_t i = 0;
        s21_size_t src_idx = 0;
        while (src_idx < start_index) {
          new_str[i++] = src[src_idx++];
        }
        for (s21_size_t j = 0; j < str_len; j++) {
          new_str[i++] = str[j];
        }
        while (src_idx < src_len) {
          new_str[i++] = src[src_idx++];
        }
        new_str[i] = '\0';
        result = new_str;
      }
    }
  }
  return result;
}

void *s21_trim(const char *src, const char *trim_chars) {
  void *result = S21_NULL;
  if (src != S21_NULL && trim_chars != S21_NULL) {
    s21_size_t len = 0;
    while (src[len] != '\0') {
      len++;
    }
    s21_size_t start = 0;
    int find_start = 1;
    while (start < len && find_start) {
      int is_trim = 0;
      s21_size_t k = 0;
      while (trim_chars[k] != '\0' && !is_trim) {
        if (src[start] == trim_chars[k]) {
          is_trim = 1;
        }
        k++;
      }
      if (is_trim) {
        start++;
      } else {
        find_start = 0;
      }
    }
    s21_size_t end = (len > 0) ? len - 1 : 0;
    int find_end = 1;
    while (end > start && find_end) {
      int is_trim = 0;
      s21_size_t k = 0;
      while (trim_chars[k] != '\0' && !is_trim) {
        if (src[end] == trim_chars[k]) {
          is_trim = 1;
        }
        k++;
      }
      if (is_trim) {
        end--;
      } else {
        find_end = 0;
      }
    }
    s21_size_t new_len = (start > end) ? 0 : (end - start + 1);
    char *new_str = malloc(new_len + 1);
    if (new_str != S21_NULL) {
      for (s21_size_t i = 0; i < new_len; i++) {
        new_str[i] = src[start + i];
      }
      new_str[new_len] = '\0';
      result = new_str;
    }
  }
  return result;
}