#define HF_IMPLEMENTATION
#include "../../include/hf.h"
#include "../log.h"

bool test_create_int8_arr(void) {
  int8_t arr[] = {11, 22, 33, 44, 55};
  hfa a = hfa_new(&arr, sizeof(arr), HF_TYPE_I8);
  tst(a.type == HF_TYPE_A);
  tst(a.el_type == HF_TYPE_I8);
  tst(a.error == HF_ERR_NONE);
  tst(memcmp(arr, a.data, a.len) == 0);
  tst(a.data != &arr); // memory address different.


  /*
  // test printing data.
  for (size_t i = 0; i < a.len; i++) {
    printf("hfa[%zu] = %d,  %d = arr[%zu].\n",
	   i, hfa_data(a, int8_t)[i], arr[i], i);
  }
  */
  return true;
}

bool test_free_hfa(void) {
  uint8_t arr[] = {11, 22, 33, 44, 55};
  hfa a = hfa_new(&arr, sizeof(arr), HF_TYPE_I8);
  tst(memcmp(a.data, arr, a.len) == 0);
  tst(a.len == (sizeof(arr)/sizeof(arr)[0]));
  tst(a.el_type == HF_TYPE_I8);
  tst(a.error == HF_ERR_NONE);

  hfa_free(&a); 

  tst(a.data == NULL);
  tst(a.len == 0);
  tst(a.el_type == HF_TYPE_INVALID);
  tst(a.error == HF_ERR_NONE);
  return true;
}


int main(void) {
  run(test_create_int8_arr);
  run(test_free_hfa);
  printf("ALL TESTS PASSED!\n");
  return 0;
}



