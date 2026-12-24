#define HF_IMPLEMENTATION
#include "../../include/hf.h"
#include "../log.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#define tst(x) TEST_ASSERT(x)
#define run(x) RUN_TEST(x)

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

  tst(ss.error == HF_ERR_NONE);
  tst(ss.data == NULL);
  tst(ss.len == 0);
  
  return true;
}

bool emptystring_with_length_zero(void) {
  char const *s = "";
  hf_string ss = hf_string_new(s, 0);
  tst(ss.error == HF_ERR_NONE);
  tst(ss.error != HF_ERR_MALLOC_FAILED);
  tst(ss.type == HF_STRING);
  tst(strcmp(ss.data, "") == 0);
  tst(ss.data[0] == '\0');
  tst(ss.data != NULL);
  tst(ss.len == 0);
  return true;
}

bool emptystring_with_length_max(void) {
  return true;
}

bool null_with_lenght_max(void) {
  return true;
}

bool string_with_length_max(void) {
  return true;
}

bool non_emptystring_with_lenght_zero(void) {
  return true;
}

bool string_with_length_mismatch(void) {
  return true;
}

bool compare_original_new_address(void) {
  return true;
}

bool compare_original_new_contents(void) {
  return true;
}

bool string_length_check_to_original(void) {
  return true;
}

int main(void) {
  run(null_string_with_length_non_zero);
  run(null_string_with_length_zero);
  run(emptystring_with_length_zero);
  printf("ALL TESTS PASSED!\n");
  return 0;
}  

