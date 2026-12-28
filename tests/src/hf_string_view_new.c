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

bool pass_null_with_len0(void) {
  char const *s = NULL;
  hf_string_view sv = hf_string_view_new(s, 0);
  tst(sv.data == NULL);
  tst(sv.len == 0);
  tst(sv.error == HF_ERR_NULL_PASSED);
  return true;
}

bool pass_null_with_len_nonzero(void) {
  char const *s = NULL;
  hf_string_view sv = hf_string_view_new(s, 11);
  tst(sv.data == NULL);
  tst(sv.len == 0);
  tst(sv.error == HF_ERR_NULL_HAS_LEN);
  return true;
}

bool string_with_len_mismatch(void) {
  char const *s = "hello world";
  hf_string_view sv = hf_string_view_new(s, 22); // should be 11.
  tst(strcmp(sv.data, s) == 0);
  tst(strlen(s) == sv.len);
  return true;
}

bool size_max(void) {
  char const *s = "hello there";
  hf_string_view sv = hf_string_view_new(s, SIZE_MAX);
  tst(sv.len == strlen(s));
  tst(sv.len != SIZE_MAX);
  tst(sv.error == HF_ERR_NONE); // length should never bet he issue.
  tst(strcmp(sv.data, s) == 0);
  return true;
}

int main (void) {
  run(pass_null_with_len0);
  run(string_with_len_mismatch);
  run(pass_null_with_len_nonzero);
  run(size_max);

  printf("ALL TESTS PASSED.");
  return 0;
}
