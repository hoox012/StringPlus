#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_string.h"

#define ASSERT_SPRINTF(format, ...)                                \
  do {                                                             \
    char s21_buffer[1024];                                         \
    char std_buffer[1024];                                         \
    int s21_result = s21_sprintf(s21_buffer, format, __VA_ARGS__); \
    int std_result = sprintf(std_buffer, format, __VA_ARGS__);     \
    ck_assert_int_eq(s21_result, std_result);                      \
    ck_assert_str_eq(s21_buffer, std_buffer);                      \
  } while (0)

#define ASSERT_SPRINTF_NO_ARGS(format)                \
  do {                                                \
    char s21_buffer[1024];                            \
    char std_buffer[1024];                            \
    int s21_result = s21_sprintf(s21_buffer, format); \
    int std_result = sprintf(std_buffer, format);     \
    ck_assert_int_eq(s21_result, std_result);         \
    ck_assert_str_eq(s21_buffer, std_buffer);         \
  } while (0)

START_TEST(test_sprintf_part2_text_char_string) {
  ASSERT_SPRINTF_NO_ARGS("plain text and %%");
  ASSERT_SPRINTF("char:%c string:%s", 'A', "school21");
  ASSERT_SPRINTF("width:%10s left:%-10s precision:%.4s", "cat", "dog",
                 "abcdef");
}
END_TEST

START_TEST(test_sprintf_part2_int_unsigned) {
  ASSERT_SPRINTF("signed:%d %+d % d", -42, 42, 42);
  ASSERT_SPRINTF("width:%8d left:%-8d precision:%.5d", 123, 123, 42);
  ASSERT_SPRINTF("short:%hd long:%ld", (short)-321, -123456789L);
  ASSERT_SPRINTF("unsigned:%u %.6u %hu %lu", 123U, 123U, (unsigned short)65000,
                 4000000000UL);
}
END_TEST

START_TEST(test_sprintf_part2_float) {
  ASSERT_SPRINTF("float:%f", 3.141592);
  ASSERT_SPRINTF("precision:%.2f %.0f", 3.141592, 3.5);
  ASSERT_SPRINTF("flags:%+10.2f % 10.2f %-10.2f", 3.5, 3.5, 3.5);
}
END_TEST

START_TEST(test_memory_functions) {
  char src[] = "abcdef";
  char dst1[16] = {0};
  char dst2[16] = {0};
  ck_assert_ptr_eq(s21_memchr(src, 'c', 6), memchr(src, 'c', 6));
  ck_assert_ptr_eq(s21_memchr(src, 'z', 6), memchr(src, 'z', 6));
  ck_assert_int_eq(s21_memcmp("abc", "abd", 3), memcmp("abc", "abd", 3));
  ck_assert_ptr_eq(s21_memcpy(dst1, src, 4), dst1);
  memcpy(dst2, src, 4);
  ck_assert_mem_eq(dst1, dst2, 6);
  s21_memset(dst1, 'x', 3);
  memset(dst2, 'x', 3);
  ck_assert_mem_eq(dst1, dst2, 6);
}
END_TEST

START_TEST(test_copy_concat_length_compare) {
  char s21_dest[32] = "hello";
  char std_dest[32] = "hello";
  char s21_copy[16];
  char std_copy[16];
  ck_assert_int_eq((int)s21_strlen("school21"), (int)strlen("school21"));
  ck_assert_str_eq(s21_strncat(s21_dest, " world", 4),
                   strncat(std_dest, " world", 4));
  ck_assert_str_eq(s21_strncpy(s21_copy, "abc", 6),
                   strncpy(std_copy, "abc", 6));
  ck_assert_mem_eq(s21_copy, std_copy, 6);
  ck_assert_int_eq(s21_strncmp("abc", "abd", 2), strncmp("abc", "abd", 2));
  ck_assert_int_eq(s21_strncmp("abc", "abd", 3), strncmp("abc", "abd", 3));
}
END_TEST

START_TEST(test_search_functions) {
  const char *text = "hello school21";
  ck_assert_ptr_eq(s21_strchr(text, 'o'), strchr(text, 'o'));
  ck_assert_ptr_eq(s21_strrchr(text, 'o'), strrchr(text, 'o'));
  ck_assert_ptr_eq(s21_strpbrk(text, "xyz2"), strpbrk(text, "xyz2"));
  ck_assert_ptr_eq(s21_strstr(text, "school"), strstr(text, "school"));
  ck_assert_int_eq((int)s21_strcspn(text, " s"), (int)strcspn(text, " s"));
  ck_assert_ptr_eq(s21_strchr(text, 'z'), strchr(text, 'z'));
  ck_assert_ptr_eq(s21_strstr(text, "none"), strstr(text, "none"));
}
END_TEST

START_TEST(test_strtok) {
  char s21_buf[] = "one,two;three";
  char std_buf[] = "one,two;three";
  char *s21_token = s21_strtok(s21_buf, ",;");
  char *std_token = strtok(std_buf, ",;");
  while (s21_token != S21_NULL && std_token != NULL) {
    ck_assert_str_eq(s21_token, std_token);
    s21_token = s21_strtok(S21_NULL, ",;");
    std_token = strtok(NULL, ",;");
  }
  ck_assert_ptr_eq(s21_token, std_token);
}
END_TEST

START_TEST(test_strerror) {
  for (int i = 0; i <= 40; i++) {
    ck_assert_str_eq(s21_strerror(i), strerror(i));
  }
  ck_assert_str_eq(s21_strerror(9999), strerror(9999));
}
END_TEST

START_TEST(test_bonus_case_insert_trim) {
  char *upper = s21_to_upper("Abc 123 z!");
  char *lower = s21_to_lower("Abc 123 Z!");
  char *inserted = s21_insert("Hello !", "School21", 6);
  char *trimmed = s21_trim("  \tHello School21\n ", " \t\n");
  ck_assert_str_eq(upper, "ABC 123 Z!");
  ck_assert_str_eq(lower, "abc 123 z!");
  ck_assert_str_eq(inserted, "Hello School21!");
  ck_assert_str_eq(trimmed, "Hello School21");
  free(upper);
  free(lower);
  free(inserted);
  free(trimmed);
}
END_TEST

START_TEST(test_bonus_errors_and_custom_trim) {
  char *trimmed = s21_trim("xxHelloxy", "xy");
  ck_assert_ptr_eq(s21_to_upper(S21_NULL), S21_NULL);
  ck_assert_ptr_eq(s21_to_lower(S21_NULL), S21_NULL);
  ck_assert_ptr_eq(s21_insert("abc", "x", 4), S21_NULL);
  ck_assert_ptr_eq(s21_trim(S21_NULL, " "), S21_NULL);
  ck_assert_str_eq(trimmed, "Hello");
  free(trimmed);
}
END_TEST

static Suite *s21_string_suite(void) {
  Suite *suite = suite_create("s21_string_parts_1_2_5");
  TCase *core = tcase_create("core");

  tcase_add_test(core, test_sprintf_part2_text_char_string);
  tcase_add_test(core, test_sprintf_part2_int_unsigned);
  tcase_add_test(core, test_sprintf_part2_float);
  tcase_add_test(core, test_memory_functions);
  tcase_add_test(core, test_copy_concat_length_compare);
  tcase_add_test(core, test_search_functions);
  tcase_add_test(core, test_strtok);
  tcase_add_test(core, test_strerror);
  tcase_add_test(core, test_bonus_case_insert_trim);
  tcase_add_test(core, test_bonus_errors_and_custom_trim);
  suite_add_tcase(suite, core);

  return suite;
}

int main(void) {
  int failed = 0;
  Suite *suite = s21_string_suite();
  SRunner *runner = srunner_create(suite);

  srunner_run_all(runner, CK_NORMAL);
  failed = srunner_ntests_failed(runner);
  srunner_free(runner);

  return failed == 0 ? 0 : 1;
}
