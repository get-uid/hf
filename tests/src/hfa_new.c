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

  for (size_t i = 0; i < a.len; i++) {
    //printf("a[%zu] = %d\n", i, ((int8_t*)a.data)[i]);
    printf("hfa[%zu] = %d,  %d = arr[%zu].\n",
	   i, hfa_data(a, int8_t)[i], arr[i], i);
  }
  return true;
}



int main(void) {
  run(test_create_int8_arr);
  printf("ALL TESTS PASSED!\n");
  return 0;
}



