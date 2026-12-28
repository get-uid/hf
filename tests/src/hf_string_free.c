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

bool create_and_free_string(void) {
    char const *s = "hello world";
    hf_string ss = hf_string_new(s, strlen(s));
    tst(ss.data != NULL);
    tst(ss.len != 0);
    tst(ss.error == HF_ERR_NONE);
    tst(hf_string_free(&ss) == HF_ERR_NONE);
    return true;
}
bool create_free_check_null(void) {
    char const *s = "hello world";
    hf_string ss = hf_string_new(s, strlen(s));
    tst(ss.data != NULL);
    hf_string_free(&ss);
    tst(ss.data == NULL);
    return true;
}

bool create_put_data_check_length(void) {
    char const *s = "hello world";
    hf_string ss = hf_string_new(s, strlen(s));
    hf_string_free(&ss);
    tst(ss.len == 0);
    return true;
}

bool create_check_error(void) {
    char const *s = "hello world";
    hf_string ss = hf_string_new(s, strlen(s));
    tst(ss.error == HF_ERR_NONE);
    tst(HF_ERR_NONE == hf_string_free(&ss));
    tst(ss.error == HF_ERR_NONE);
    return true;
}

bool create_chcek_type(void) {
    char const *s = "hello world";
    hf_string_view ss = hf_string_view_new(s, strlen(s));
    tst( hf_string_free((hf_string*)&ss) != HF_ERR_NONE);
    tst(ss.type == HF_STRING_VIEW);
    tst(ss.type != HF_STRING);
    return true;
}

int main(void) {
    run(create_and_free_string);
    run(create_free_check_null);
    run(create_put_data_check_length);
    run(create_check_error);
    run(create_chcek_type);

    printf("ALL TESTS PASSED!\n");

    return 0;
}
