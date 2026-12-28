#ifndef LOG_H
#define LOG_H

#define TEST_ASSERT(condition) do { \
    if (!(condition)) { \
      fprintf(stderr, "FAIL: %s:%d: %s\n", __FILE__, __LINE__, #condition); \
        return false; \
    } \
} while (0)

#define RUN_TEST(fn) do { \
    if (!(fn())) { \
        printf("FAIL: %s\n", #fn); \
        return 1; \
    } else { \
        printf("PASS: %s\n", #fn); \
    } \
} while (0)


#define tst(x) TEST_ASSERT(x)
#define run(x) RUN_TEST(x)

#endif
