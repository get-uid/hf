#define HF_IMPLEMENTATION
#include "../../include/hf.h"
#include "../log.h"

bool test_hfs_free_then_data(void);
bool test_hfs_free_then_len(void);
bool test_hfs_free_then_error(void);
bool test_hfsv_from_hfs_free_then_data(void);
bool test_hfsv_from_hfs_free_then_len(void);
bool test_hfsv_passed_instead_of_hfs(void);
bool test_null_passed_instead_of_hfs(void);
bool test_null_data_inside_of_hfs(void);

bool test_hfs_free_then_data(void) {
  hfs s = hfs_new("hello world");
  hfs_free(&s);
  hfs_free(&s);
  tst(s.data == NULL);

  return true;
}
bool test_hfs_free_then_len(void) {
  hfs s = hfs_new("hello world");
  hfs_free(&s);
  tst(s.len == 0);

  return true;
}
bool test_hfs_free_then_error(void) {
  hfs s = hfs_new("hello world");
  hferr e = hfs_free(&s);
  tst(e == HF_ERR_NONE);
  tst(s.error == HF_ERR_NONE);

  return true;
}
bool test_hfsv_from_hfs_free_then_data(void) {
  hfs s = hfs_new("hello world");
  hfsv sv = hfsv_borrow(&s);;
  tst(s.data == hfsv_data(&sv)); // check address.
  tst(strcmp(s.data, hfsv_data(&sv)) == 0);
  printf("hfs_data before free : (address) %p\n",  s.data);
  printf("hfs_data before free : (value) %s\n", s.data);
  printf("------------------------------------\n");
  printf("hfsv_data before free: (address) %p\n", hfsv_data(&sv));
  printf("hfsv_data before free: (value) %s\n", hfsv_data(&sv));
  printf("------------------------------------\n");
  hfs_free(&s); 
  printf("hfs_data after free : (address) %p\n",  s.data);
  printf("hfs_data after free : (value) %s\n", s.data);
  printf("------------------------------------\n");
  printf("hfsv_data after free : (address) %p\n", hfsv_data(&sv));
  printf("hfsv_data after free: (value) %s\n", hfsv_data(&sv));
  printf("------------------------------------\n");
  tst(hfsv_data(&sv) == NULL);
  tst(s.data == NULL);
  return true;
}
bool test_hfsv_from_hfs_free_then_len(void) {
  hfs s = hfs_new("hello world");
  hfsv sv = hfsv_borrow(&s);
  tst(s.len == hfsv_len(&sv));
  hfs_free(&s);
  tst(s.len == 0);
  tst(hfsv_len(&sv) == 0);

  return true;
}
bool test_hfsv_passed_instead_of_hfs(void) {
  hfsv sv = hfsv_new("hello");
  hferr e = hfs_free((hfs*) &sv);
  tst(e == HF_ERR_UNSUPPORTED_TYPE);
  return true;
}

bool test_null_passed_instead_of_hfs(void) {
  hferr e = hfs_free(NULL);
  tst(e == HF_ERR_NULL_INPUT);
  return true;
}
bool test_null_data_inside_of_hfs(void) {
  hfs s = hfs_new_n(NULL, 0);
  hferr e = hfs_free(&s);
  tst(e == HF_ERR_NONE);
  tst(s.data == NULL);
  return true;
}

int main (void) {
  run(test_hfs_free_then_data);
  run(test_hfs_free_then_len);
  run(test_hfs_free_then_error);
  run(test_hfsv_from_hfs_free_then_data);
  run(test_hfsv_from_hfs_free_then_len);
  run(test_hfsv_passed_instead_of_hfs);
  run(test_null_passed_instead_of_hfs);
  run(test_null_data_inside_of_hfs);
  
  printf("ALL TESTS PASSED!\n");
  return 0;
}
