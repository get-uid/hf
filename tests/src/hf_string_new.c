#include <stdint.h>
#define HF_IMPLEMENTATION
#include "../../include/hf.h"
#include "../log.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#define tst(x) TEST_ASSERT(x)
#define run(x) RUN_TEST(x)
#define info(x) TEST_SUMMARY(x);

bool null_string_with_length_non_zero(void) {
    char const *s = NULL;
    hf_string ss = hf_string_new(s, 11);

    tst(ss.error == HF_ERR_NULL_HAS_LEN);
    tst(ss.data == NULL);
    tst(ss.len == 0);

    return true;
}

bool null_string_with_length_zero(void) {
  char const *s = NULL;
  hf_string ss = hf_string_new(s, 0);

  tst(ss.error == HF_ERR_NULL_PASSED);
  tst(ss.data == NULL);
  tst(ss.len == 0);
  
  return true;
}

bool emptystring_with_length_zero(void) {
  char const *s = "";
  hf_string ss = hf_string_new(s, 0);
  tst(ss.error == HF_ERR_NONE);
  tst(ss.type == HF_STRING);
  tst(strcmp(ss.data, "") == 0);
  tst(ss.data[0] == '\0');
  tst(ss.data != NULL);
  tst(ss.len == 0);
  return true;
}

bool emptystring_with_length_max(void) {
  char const *s = "";
  hf_string ss = hf_string_new(s, SIZE_MAX);
  tst(ss.data != NULL);
  tst(strcmp(ss.data, "") == 0); 
  tst(ss.len == 0);
  tst(ss.error == HF_ERR_NONE);
  return true;
}

bool null_with_length_max(void) {
  char const *s = NULL;
  hf_string ss = hf_string_new(s, SIZE_MAX);
  tst(ss.data == NULL);
  tst(ss.len == 0);
  tst(ss.error == HF_ERR_NULL_HAS_LEN);
  return true;
}

bool string_with_length_max(void) {
  char const *s = "hello world";
  hf_string ss = hf_string_new(s, SIZE_MAX);
  tst(strcmp(s, ss.data) == 0);
  tst(ss.len == strlen(s));
  tst(ss.error = HF_ERR_LEN_EXCEEDED);
  return true;
}

bool non_emptystring_with_lenght_zero(void) {
  char const *s = "hello world";
  hf_string ss = hf_string_new(s, 0);
  tst(ss.data != NULL);
  tst(ss.len == strlen(s));
  tst(strcmp(ss.data, s) == 0);
  tst(ss.error == HF_ERR_NONE);
  tst(ss.type == HF_STRING);
  return true;
}

bool string_with_length_mismatch(void) {
  char const *s = "hello world";
  hf_string ss = hf_string_new(s, 12); // is 11.
  tst(ss.len == strlen(s));
  tst(strcmp(ss.data, s) == 0);
  tst(ss.error == HF_ERR_NONE);
  tst(ss.type == HF_STRING);
  return true;
}

bool compare_original_new_address(void) {
  char const *s = "hello world";
  hf_string ss = hf_string_new(s, strlen(s));
  tst(ss.data != s);
  return true;
}

bool compare_original_new_contents(void) {
  char const *s = "hello world";
  hf_string ss = hf_string_new(s, strlen(s));
  tst(strcmp(ss.data, s) == 0);
  return true;
}

bool string_length_check_to_original(void) {
  char const *s = "hello world";
  hf_string ss = hf_string_new(s, strlen(s));
  tst(ss.len == strlen(s));
  return true;
}

int main(void) {
  run(null_string_with_length_non_zero);
  run(null_string_with_length_zero);
  run(emptystring_with_length_zero);
  run(emptystring_with_length_max);
  run(null_with_length_max);
  run(string_with_length_max);
  run(non_emptystring_with_lenght_zero);
  run(string_with_length_mismatch);
  run(compare_original_new_address);
  run(string_length_check_to_original);
  printf("ALL TESTS PASSED!\n");
  return 0;
}  

