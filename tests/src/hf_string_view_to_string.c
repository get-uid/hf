#include <stdint.h>
#define HF_IMPLEMENTATION
#include "../../include/hf.h"
#include "../log.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>


// using test_<scenario> convention for naming functions from now on.

/*

bool test_(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

*/



bool test_data_is_null_len_zero(void) {
  char const *s = NULL;
  hf_string_view sv = hf_string_view_new(s, 0);
  hf_string ss = hf_string_view_to_string(&sv);
  tst(ss.data == NULL);
  tst(ss.len == 0);
  tst(ss.error == HF_ERR_NULL_PASSED);
  return true;
}

bool test_data_is_null_len_non_zero(void) {
  char const *s = NULL;
  hf_string_view sv = hf_string_view_new(s, 11); // automatically resets the len
  hf_string ss = hf_string_view_to_string(&sv);
  tst(ss.data == NULL);
  tst(ss.len == 0);
   tst(ss.error == HF_ERR_NULL_PASSED);
  return true;
}

bool test_data_is_empty_len_is_incorrect(void) {
  char const *s = "";
  hf_string_view sv = hf_string_view_new(s, 11);
  hf_string ss = hf_string_view_to_string(&sv);
  tst(strcmp(ss.data, "") == 0);
  tst(ss.len == 0);
  tst(ss.error == HF_ERR_NONE);
  return true;
}

bool test_data_is_valid_len_is_zero(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, 0);
  hf_string ss = hf_string_view_to_string(&sv);
  tst(strcmp(ss.data, s) == 0);
  tst(ss.len == strlen(s));
  tst(ss.error == HF_ERR_NONE);
  return true;
}

bool test_data_is_valid_len_is_incorrect(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, 11);
  hf_string ss = hf_string_view_to_string(&sv);
  tst(strcmp(ss.data, s) == 0);
  tst(ss.len == strlen(s));
  tst(ss.error == HF_ERR_NONE);
  return true;
}

bool test_data_passed_is_not_hf_string_view(void) {
  char const *s = "hello";
  hf_string sav = hf_string_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string((hf_string_view*)&sav);
  tst(ss.error == HF_ERR_INVALID_TYPE);
  return true;
}

bool test_struct_pointer_is_null(void) {
  hf_string_view *sv = NULL;
  hf_string ss = hf_string_view_to_string(sv);
  tst(ss.data == NULL);
  tst(ss.error == HF_ERR_NULL_PASSED);
  tst(ss.len == 0);
  return true;
}


int main (void) {
  run(test_data_is_null_len_zero);
  run(test_struct_pointer_is_null);
  run(test_data_is_null_len_non_zero);
  run(test_data_is_valid_len_is_zero);
  run(test_data_is_empty_len_is_incorrect);
  run(test_data_is_valid_len_is_incorrect);
  run(test_data_passed_is_not_hf_string_view);
  printf("ALL TESTS PASSED.\n");
  return 0;
}
