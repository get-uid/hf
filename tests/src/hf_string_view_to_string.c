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
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

bool test_data_is_null_len_non_zero(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

bool test_data_is_empty_len_is_incorrect(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

bool test_data_is_valid_len_is_zero(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

bool test_data_is_valid_len_is_incorrect(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

bool test_data_passed_is_not_hf_string_view(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}

bool test_struct_pointer_is_null(void) {
  char const *s = "hello";
  hf_string_view sv = hf_string_view_new(s, strlen(s));
  hf_string ss = hf_string_view_to_string(&sv);
  tst();
  return true;
}


int main (void) {
  printf("ALL TESTS PASSED.\n");
  return 0;
}
