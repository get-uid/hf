#ifndef HF_H
#define HF_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>

typedef enum {
  HF_ERR_NONE = 0, 

  // type errors
  HF_ERR_INVALID_TYPE,
  HF_ERR_UNSUPPORTED_TYPE,


  // argument errors
  HF_ERR_INVALID_ARGUMENT,
  HF_ERR_NULL_PASSED,

  // length errors
  HF_ERR_LEN_IS_ZERO,
  HF_ERR_LEN_EXCEEDED,
  HF_ERR_NULL_HAS_LEN,
  HF_ERR_INVALID_LENGTH,
  
  // memory errors
  HF_ERR_MALLOC_FAILED,
  HF_ERR_NULL_POINTER,
  
  // string errors
  HF_ERR_STRING_READ_ONLY,

  HF_ERR_LEN,
} hf_error;

typedef struct hf_string_view hf_string_view;
hf_string_view hf_error_message(hf_error error_code);


typedef enum {
  HF_STRING = 0,	// hf_string
  HF_STRING_VIEW,	// hf_string_view

  
  HF_I8,		// int8_t
  HF_I16,		// int16_t
  HF_I32,		// int32_t
  HF_I64,		// int64_t ~= ssize_t

  HF_UI8,		// uint18_t
  HF_UI16,		// uint16_t
  HF_UI32,		// uint32_t
  HF_UI64,		// uint64_t ~= size_t

  HF_F32,		// float
  HF_F64,		// double

  
  HF_ARRAY,		// container
  
  HF_TYPE_LEN,
} hf_type;

static inline bool hf_type_is_valid(hf_type t);
static inline bool hf_type_is_numeric(hf_type t);
static inline bool hf_type_is_signed_int(hf_type t);
static inline bool hf_type_is_unsigned_int(hf_type t);
static inline bool hf_type_is_int(hf_type t);
static inline bool hf_type_is_float(hf_type t);
static inline bool hf_type_is_double(hf_type t);
static inline bool hf_type_is_array(hf_type t);
static inline size_t hf_type_size(hf_type t, hf_error *error);

#define HF_TYPE_FROM_VALUE(x) _Generic((x), \
    int8_t:          HF_I8,                 \
    int16_t:         HF_I16,                \
    int32_t:         HF_I32,                \
    int64_t:         HF_I64,                \
    uint8_t:         HF_UI8,                \
    uint16_t:        HF_UI16,               \
    uint32_t:        HF_UI32,               \
    uint64_t:        HF_UI64,               \
    float:           HF_F32,                \
    double:          HF_F64,                \
    hf_string:       HF_STRING,             \
    hf_string_view:  HF_STRING_VIEW,        \
    hf_array:        HF_ARRAY               \
)

// forward decleartion of private struct (API IS UED
typedef struct hf_any_DO_NOT_USE__INTERNAL_API DO_NOT_USE__INTERNAL_API ;

typedef struct {
  char *data;
  size_t len;
  hf_type type;
  hf_error error;
} hf_string;

hf_string hf_string_new(char const *data, size_t len);
hf_error hf_string_free(hf_string *s);
hf_error hf_string_destroy(hf_string *s);
hf_string hf_string_view_to_string(hf_string_view *s);
char const *hf_string_to_cstr(hf_string *s, hf_error *error);

typedef struct hf_string_view {
  char const *data;
  size_t len;
  hf_type type;
  hf_error error;
}  hf_string_view;

hf_string_view hf_string_view_new(char const *data, size_t len);
hf_string_view hf_string_to_view(hf_string const *s);
char const *hf_string_view_to_cstr(hf_string_view *s, hf_error *error);

typedef struct {
  char const *data;
  size_t len;
} hf_cstr;

#define CSTR(s) ((hf_cstr){ .data = (s), .len = (s) ? strlen(s) : 0 })
#define HF_S_N(s) hf_string_new((s).data, (s).len)
#define HF_STRING_NEW(s) HF_S_N(CSTR(s))
 
#define HF_STRING_VIEW_NEW(s) hf_string_view_new((s).data, (s).len)

typedef struct {
  void *data;
  size_t arr_len;
  hf_type type;
  hf_type element_type;
  hf_error error;
} hf_array;

static inline size_t hf_arrlen(size_t total_len, hf_type type, hf_error *error);
hf_array hf_array_new(void *data, size_t total, hf_type type);

#define HF_ARRAY_NEW(a)						\
  hf_array_new((void *)(a) , sizeof(a), HF_TYPE_FROM_VALUE(*(a)))

typedef void(*hf_map_cb)(void *el);
typedef void(*hf_foreach_cb)(void *el);
typedef bool(*hf_filter_cb)(void *el);
typedef void*(*hf_reduce_cb)(void *acmltr, void *el, size_t crnt_idx);

bool hf_equal(void const *const a, void const *const b);

void *hf_map(void *arr, hf_map_cb fn);
bool hf_foreach(void *arr, hf_foreach_cb fn);
void *hf_filter(void *arr, hf_filter_cb fn);
// hf_any *hf_reduce(void *arr, hf_reduce_cb fn, hf_any const return_type);

#endif /* HF_H */

// ----------------------------------------------------------------------------

 #define HF_IMPLEMENTATION // temporarily put for syntax highlights
#ifdef HF_IMPLEMENTATION

// internal implementation. DO NOT USE DIRECTLY!!!
typedef struct hf_any_DO_NOT_USE__INTERNAL_API {
  void *value;		// 8 bytes
  size_t len;		// 8 bytes
  hf_type type;		//4 bytes
  hf_type element_type; // 4 byte
  hf_error error;	// 4 byte
} hf_any_DO_NOT_USE__INTERNAL_API;

hf_string_view hf_error_message(hf_error error_code) {
  hf_string_view result = {
    .data = NULL,
    .len = 0,
    .error = HF_ERR_NONE,
    .type = HF_ARRAY,
  };
  const char* msg = NULL;
  
  switch(error_code) {
  case HF_ERR_NONE: {
    msg = "[HF_ERR_NONE] No Errors found.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_NONE;
    return result;
  };
    
  case HF_ERR_INVALID_TYPE: {
    msg = "[HF_ERR_INVALID_TYPE] Invalid data-type provided.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_INVALID_TYPE;
    return result;
  };

  case HF_ERR_UNSUPPORTED_TYPE: {
    msg = "[HF_ERR_INVALID_TYPE] Unsupported data-type.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_INVALID_TYPE;
    return result;
  };

  case HF_ERR_INVALID_ARGUMENT: {
    msg = "[HF_ERR_INVALID_ARGUMENT] Invalid argument provided.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_INVALID_ARGUMENT;
    return result;
  };

    
  case HF_ERR_NULL_PASSED: {
    msg = "[HF_ERR_NULL_PASSED] Null passed as argument.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_NULL_PASSED;
    return result;
  };
    
  case HF_ERR_NULL_POINTER: {
    msg = "[HF_ERR_NULL_POINTER] Null pointer encountered.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_NULL_POINTER;
    return result;
  };

  case HF_ERR_LEN_IS_ZERO: {
    msg = "[HF_ERR_LEN_IS_ZERO] Length cannot be Zero.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_LEN_IS_ZERO;
    return result;
  };

  case HF_ERR_LEN_EXCEEDED: {
    msg = "[HF_ERR_LEN_EXCEEDED] Length exceeds the allowed limit.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_LEN_EXCEEDED;
    return result;
  };

  case HF_ERR_NULL_HAS_LEN: {
    msg = "[HF_ERR_NULL_HAS_LEN] Null pointer has a non-zero length.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_NULL_HAS_LEN;
    return result;
  };
  case HF_ERR_INVALID_LENGTH: {
    msg = "[HF_ERR_INVALID_LENGTH] Length is not a valid multiple of the element size.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_INVALID_LENGTH;
    return result;
  };
    
  case HF_ERR_MALLOC_FAILED: {
    msg = "[HF_ERR_MALLOC_FAILED] Memory allocation un-successful.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_MALLOC_FAILED;
    return result;
  };
    
  case HF_ERR_STRING_READ_ONLY: {
    msg = "[HF_ERR_STRING_READ_ONLY] Cannot modify a read-only string.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_STRING_READ_ONLY;
    return result;
  };

  case HF_ERR_LEN: {
    msg = "[HF_ERR_INVALID_TYPE] Unknown Error-code passed to hf_error_message.";
    result = HF_STRING_VIEW_NEW(CSTR(msg));
    result.error = HF_ERR_INVALID_TYPE;
    return result;
  };
    
  }
  return result; // will never reach here.
}

static inline bool hf_type_is_valid(hf_type t) {
  return ((t >= HF_STRING) && (t < HF_TYPE_LEN));
}

static inline bool hf_type_is_numeric(hf_type t) {
  return ((t >= HF_I8) && (t <= HF_F64));
}

static inline bool hf_type_is_signed_int(hf_type t) {
  return ((t >= HF_I8) && (t <= HF_I64));
}

static inline bool hf_type_is_unsigned_int(hf_type t) {
  return ((t >= HF_UI8) && (t <= HF_UI64));
}

static inline bool hf_type_is_int(hf_type t) {
    return hf_type_is_signed_int(t) || hf_type_is_unsigned_int(t);
}

static inline bool hf_type_is_float(hf_type t) {
    return t == HF_F32;
}

static inline bool hf_type_is_double(hf_type t) {
    return t == HF_F64;
}

static inline bool hf_type_is_array(hf_type t) {
  return t == HF_ARRAY;
}

static inline size_t hf_type_size(hf_type t, hf_error *error) {
  if(error != NULL) *error = HF_ERR_NONE;
  
  if (!hf_type_is_valid(t)) {
    if (error != NULL) *error = HF_ERR_INVALID_TYPE;
    return 0;
  }
  switch (t) {
  case HF_I8:		return sizeof(int8_t);
  case HF_I16:		return sizeof(int16_t);
  case HF_I32:		return sizeof(int32_t);
  case HF_I64:		return sizeof(int64_t);
    
  case HF_UI8:		return sizeof(uint8_t);
  case HF_UI16:		return sizeof(uint16_t);
  case HF_UI32:		return sizeof(uint32_t);
  case HF_UI64:		return sizeof(uint64_t);
    
  case HF_F32:		return sizeof(float);
  case HF_F64:		return sizeof(double);
    
  case HF_STRING:       return sizeof(hf_string);
  case HF_STRING_VIEW:  return sizeof(hf_string_view);
  case HF_ARRAY:	return sizeof(hf_array);
    
  default:
    if (error != NULL) *error = HF_ERR_UNSUPPORTED_TYPE;
    return 0;
  }
}

hf_string hf_string_new(char const *data, size_t len) {
  hf_string output = {
    .data = NULL,
    .len = 0,
    .type = HF_STRING,
    .error = HF_ERR_NONE,
  };
  
  size_t data_len = strlen(data);
  
  // reject len which will overflow.
  if (len == SIZE_MAX) {
    if (data_len != len) {
      output.error = HF_ERR_INVALID_LENGTH;
      len = data_len; // fix incorrect length passed.
    } else {
      output.error = HF_ERR_LEN_EXCEEDED;
      return output;
    }
  }

  // null is allowed only when length == 0;
  if (!data) {
    if (len == 0) return output;

    output.error = HF_ERR_NULL_HAS_LEN;
    return output;
  }


  // actual string len. correct it if wrong.
  if (data_len != len) {
    output.error = HF_ERR_INVALID_LENGTH;
    len = data_len;
  }

  char *copy = (char*) malloc(len +1);
  if (!copy) {
    output.error = HF_ERR_MALLOC_FAILED;
    return output;
  }

  memcpy(copy, data, len);
  copy[len] = '\0';
  output.data = copy;
  output.len = len;
  return output;
}


hf_error hf_string_free(hf_string *s) {
  if(!s) return HF_ERR_NULL_PASSED;
  if(s->type == HF_STRING_VIEW) return HF_ERR_STRING_READ_ONLY;
  if(!s->data) {
    s->len = 0;
    s->error = HF_ERR_NONE;
    return HF_ERR_NONE;
  }
  free(s->data);
  
  *s = (hf_string){
    .data = NULL,
    .len = 0,
    .type = s->type,
    .error = HF_ERR_NONE,
  };
  
  return HF_ERR_NONE;
}

/*
// not decided when to use it (most likely remove it).
hf_error hf_string_destroy(hf_string *s) {
  hf_error error = hf_string_free(s);
  free(s);
  return error;
}
*/

hf_string hf_string_view_to_string(hf_string_view *s) {
  if(!s) return (hf_string) {
      .data = NULL, .len = 0, .type = HF_STRING, .error = HF_ERR_NULL_PASSED
    };
  return hf_string_new(s->data, s->len);
}

char const *hf_string_to_cstr(hf_string *s, hf_error *error) {
  if (!s) {
    if (error) *error = HF_ERR_NULL_PASSED; // error:hf_error is optional.
    else return NULL;
  }
  
  if (!s->data) {
    if (error) *error = HF_ERR_NULL_POINTER; 
    s->error = HF_ERR_NULL_POINTER;
    return NULL;
  }
  
  if (error) *error = HF_ERR_NONE; 
  return s->data;
}


hf_string_view hf_string_view_new(char const *data, size_t len) {
  hf_string_view output = { .data = NULL, .len = 0, .type = HF_STRING_VIEW,
			   .error = HF_ERR_NONE };

  if (data == NULL) {
    output.error = (len == 0) ? HF_ERR_NULL_PASSED : HF_ERR_NULL_HAS_LEN;
    return output;
  }

  size_t actual_len= strlen(data);
  if (actual_len != len) len = actual_len; // overwrite length.

  if (len == SIZE_MAX) {
    output.error = HF_ERR_LEN_EXCEEDED;
    return output;
  }

  output.data = data;  // borrow the data (form other object or its allocation).
  output.len = len;
  return output;
}


hf_string_view hf_string_to_view(hf_string const *s) {
  if (!s) return (hf_string_view){
      .data = NULL, .len = 0, .type = HF_STRING_VIEW, .error = HF_ERR_NULL_PASSED
    };
  return hf_string_view_new(s->data, s->len);
}

//TODO: code refactored to this point --- > start from here later.
char const *hf_string_view_to_cstr(hf_string_view *s, hf_error *error) {
  if (!error) return NULL;

  if (!s) {
    *error = HF_ERR_NULL_PASSED;
    return NULL;
  }
  
  if (!s->data && (s->len != 0)) {
    *error = HF_ERR_NULL_HAS_LEN;
    return NULL;
  }
  
  if (s->len == SIZE_MAX) {
    *error = HF_ERR_LEN_EXCEEDED;
    return NULL;
  }

  char *new_str = (char*) malloc(s->len+1);
  if (!new_str) {
    *error = HF_ERR_MALLOC_FAILED;
    return NULL;
  }
  
  if (s->len > 0) memcpy(new_str, s->data, s->len);
  new_str[s->len] = '\0';
  *error = HF_ERR_NONE;
  
  return new_str;
}

bool  hf_equal(void const *const a, void const *const b) {
  if (!a || !b) return false;
  hf_any_DO_NOT_USE__INTERNAL_API *passed_a =(hf_any_DO_NOT_USE__INTERNAL_API*)a;
  hf_any_DO_NOT_USE__INTERNAL_API *passed_b = (hf_any_DO_NOT_USE__INTERNAL_API*)b;
  
  if (passed_a->type != passed_b->type) return false;
  if (passed_a->len != passed_b->len) return false;
  if (passed_a->len == 0) return true;
  if (!passed_a->value || !passed_b->value) return false;

  return (memcmp(passed_a->value, passed_b->value, passed_a->len) == 0);
}

static inline size_t hf_arrlen(size_t total_len, hf_type type,
                               hf_error *error) {
  size_t element_size = hf_type_size(type, error);
  
  if (*error != HF_ERR_NONE || error == NULL) return 0;
  
  if (element_size == 0) {
    *error = HF_ERR_INVALID_TYPE;
    return 0;
  }
  
  if (total_len % element_size != 0) {
    *error = HF_ERR_INVALID_LENGTH;
    return 0;
  }
  
  return total_len / element_size;
}

hf_array hf_array_new(void *data, size_t arr_len, hf_type element_type) {
  hf_array result =  {
    .data = NULL,
    .arr_len = arr_len,
    .type = HF_ARRAY,
    .element_type = element_type,
    .error = HF_ERR_NONE
  };
  
  if (!data && arr_len > 0) {
    result.error = HF_ERR_NULL_HAS_LEN;
    return result;
  }

  if (!hf_type_is_valid(element_type)) {
    result.error = HF_ERR_INVALID_TYPE;
    return result;
  }
  result.arr_len = hf_arrlen(arr_len, element_type, &result.error);
  if (result.error != HF_ERR_NONE) return result;

  // TODO: 
  // allocation deep copy.
    
  return result;
} 

#endif /* HF_IMPLEMENTATION */
