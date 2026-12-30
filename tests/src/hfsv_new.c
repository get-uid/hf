#define HF_IMPLEMENTATION
#include "../../include/hf.h"
#include "../log.h"
#include <string.h>

bool test_create(void);
bool test_create_using_macro(void);
bool test_data_null_len_zero(void);
bool test_data_null_len_non_zero(void);
bool test_data_empty_len_zero(void);
bool test_data_valid_len_invalid(void);



bool test_create(void) {
  char const *c = "hello";
  hfsv sv = hfsv_new_len(c, strlen(c));
  tst(hfsv_len(&sv) == strlen(c));
  tst(hfsv_data(&sv) != NULL);
  tst(strcmp(hfsv_data(&sv), c) == 0);
  tst(sv.error == HF_ERR_NONE);
  return true;
}
bool test_create_using_macro(void) {
  hfsv sv = hfsv_new("hello world");
  tst(hfsv_data(&sv) != NULL);
  tst(hfsv_len(&sv) == strlen("hello world"));
  tst(sv.error == HF_ERR_NONE);
  return true;
}
bool test_data_null_len_zero(void) {
  hfsv sv = hfsv_new_len(NULL, 0);
  tst(hfsv_data(&sv) == NULL);
  tst(hfsv_len(&sv) == 0);
  tst(sv.error == HF_ERR_NULL_INPUT);
  return true;
}
bool test_data_null_len_non_zero(void) {
  hfsv sv = hfsv_new_len(NULL, 11);
  tst(hfsv_len(&sv) == 0);
  tst(hfsv_data(&sv) == NULL);
  tst(sv.error == HF_ERR_LEN_NON_ZERO);
  return true;
}
bool test_data_empty_len_zero(void) {
  hfsv sv = hfsv_new_len("", 0);
  tst(hfsv_len(&sv) == 0);
  tst(strcmp(hfsv_data(&sv), "") == 0);
  tst(sv.error == HF_ERR_NONE);
  return true;
}

bool test_data_valid_len_invalid(void) {
  hfsv sv = hfsv_new_len("hello", 11);
  tst(hfsv_len(&sv) == 11);
  tst(strcmp(hfsv_data(&sv), "hello") == 0);
  tst(sv.error == HF_ERR_NONE);
  return true;
}


int main (void) {
  run(test_create);
  run(test_create_using_macro);
  run(test_data_null_len_zero);
  run(test_data_null_len_non_zero);
  run(test_data_empty_len_zero);
  run(test_data_valid_len_invalid);
  printf("ALL TESTS PASSED.\n");
  return 0;
}
