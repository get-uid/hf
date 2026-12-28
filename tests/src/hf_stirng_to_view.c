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


bool compare_original_new_data(void) {
  hf_string ss = HF_STRING_NEW("Hello world");
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(strcmp(ss.data, ssv.data) == 0);
  return true;
}

bool compare_original_new_len(void) {
  char const *s = "Hello world";
  hf_string ss = HF_STRING_NEW(s);
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(ss.len == ssv.len);
  tst(ssv.len == strlen(s));
  return true;
}

bool check_hf_type(void) {
  hf_string ss = HF_STRING_NEW("hello world");
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(ss.type != ssv.type);
  tst(ss.type == HF_STRING);
  tst(ssv.type == HF_STRING_VIEW);

  return true;
}

bool check_error_type(void) {
  hf_string ss = HF_STRING_NEW("hello world");
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(ssv.error == HF_ERR_NONE);
  return true;
}

bool pass_null_as_input(void) {
  hf_string_view ssv = hf_string_to_view(NULL);
  tst(ssv.type == HF_STRING_VIEW);
  tst(ssv.error == HF_ERR_NULL_PASSED);
  return true;
}

bool null_with_len_zero(void) {
  hf_string ss = HF_STRING_NEW(NULL);
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(ssv.len == 0);
  tst(ssv.data == NULL);
  tst(ssv.error == HF_ERR_NULL_PASSED);
  return true;
}

bool null_with_len_nonzero(void) {
  hf_string ss = {
    .data = NULL,
    .len = 11,
    .type = HF_STRING,
    .error = HF_ERR_NONE,
  };
  
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(ssv.len != ss.len);
  tst(ssv.type == HF_STRING_VIEW);
  tst(ssv.type != HF_STRING);
  tst(ssv.error == HF_ERR_NULL_HAS_LEN);
  return true;
}

bool check_mutation(void) {
  hf_string ss = HF_STRING_NEW("Hello world");
  hf_string_view ssv = hf_string_to_view(&ss);
  
  printf("[check_mutation]: ss before: %s\n", ss.data);
  printf("[check_mutation]: ssv before: %s\n", ssv.data);
  // ssv.data[0] = 'y'; doesn't support
  printf("[check_mutation]: ssv.data[0]: 'h' --> 'y'\n");
  printf("[check_mutation]: ssv after : %s\n", ssv.data);
  printf("[check_mutation]: ss after : %s\n", ss.data);
  tst(strcmp(ss.data, ssv.data) == 0);
  tst(ss.len == ssv.len);
  tst(ss.type != ssv.type);
  return true;
}

bool check_address(void) {
  hf_string ss = HF_STRING_NEW("Hello world");
  hf_string_view ssv = hf_string_to_view(&ss);
  tst(ssv.data == ss.data); // both point to same; borrowed data.

  return true;
}
int main (void) {
  run(check_address);
  run(check_hf_type);
  run(check_mutation);
  run(check_error_type);
  run(null_with_len_nonzero);
  run(null_with_len_zero);
  run(pass_null_as_input);
  run(compare_original_new_len);
  run(compare_original_new_data);
  return 0;
}
