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
  char const *c = "hello world";
  hfs s = hfs_new_len(c, strlen(c));
  tst(s.data != NULL);
  tst(s.len != 0);
  tst(s.error == HF_ERR_NONE);
  return true;
}
bool test_create_using_macro(void) {
  hfs s = hfs_new("hello world");
  tst(s.data != NULL);
  tst(s.len != 0);
  tst(s.error == HF_ERR_NONE);
  return true;
}
bool test_data_null_len_zero(void) {
  hfs s = hfs_new_len(NULL, 0);
  tst(s.data == NULL);
  tst(s.len == 0);
  tst(s.error == HF_ERR_NULL_INPUT);
  return true;
}
bool test_data_null_len_non_zero(void) {
  hfs s = hfs_new_len(NULL, 11);
  tst(s.data == NULL);
  tst(s.len == 0);
  tst(s.error == HF_ERR_LEN_NON_ZERO);
  return true;
}
bool test_data_empty_len_zero(void) {
  hfs s = hfs_new_len("", 0);
  tst(strcmp(s.data, "") == 0);
  tst(s.len == 0);
  tst(s.error == HF_ERR_NONE);
  return true;
}
bool test_data_empty_len_invalid(void) {
  hfs s = hfs_new_len("", 11);
  tst(strcmp(s.data,"") == 0);
  tst(s.len != 0); // trust that len passed is correct.
  tst(s.error == HF_ERR_NONE);
  return true;
}

bool test_data_valid_len_invalid(void) {
  hfs s = hfs_new_len("hello", 11);
  tst(s.data != NULL);
  tst(strcmp(s.data, "hello") == 0);
  tst(s.len == 11);
  tst(s.len != 0);
  tst(s.error == HF_ERR_NONE);
  return true;
}
int main(void) {
  run(test_create);
  run(test_create_using_macro);
  run(test_data_null_len_zero);
  run(test_data_null_len_non_zero);
  run(test_data_empty_len_zero);
  run(test_data_empty_len_invalid);
  printf("ALL TESTS PASSED.\n");

  return 0;
}
