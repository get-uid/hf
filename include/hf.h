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
  HF_ERR_INVALID_TYPE,		// type isn't listed in the enum hf_type;
  HF_ERR_UNSUPPORTED_TYPE,	// following operation isn't supported for type.
  
  // null errors
  HF_ERR_NULL_POINTER,		// operation attempted to use null pointer.
  HF_ERR_NULL_INPUT,		// required input was found to be null.
  
  // length errors
  HF_ERR_LEN_IS_ZERO,		// the length is zero (shouldn't be)
  HF_ERR_LEN_EXCEEDED,		// length is overflowing size_t i.e (SIZE_MAX)
  HF_ERR_LEN_NON_ZERO,		// length is Not zero (should be zero)

  HF_ERR_ARR_SIZE_NON_ZERO,    // array size passed non-zero (should be zero).
  // memory errors
  HF_ERR_MALLOC_FAILED,
  
  HF_ERR_INVALID_LENGTH,       // length is incompatible with the specified type.
  HF_ERR_INVALID_SIZE,         // calculated or provided size is invalid.

  HF_ERR_BOUNDARY__VALID_ERROR_LIMIT
} hfe;


typedef enum {
  HF_TYPE_S = 0,		// hfs
  HF_TYPE_SV,		// hfsv

  
  HF_TYPE_I8,		// int8_t
  HF_TYPE_I16,		// int16_t
  HF_TYPE_I32,		// int32_t
  HF_TYPE_I64,		// int64_t ~= ssize_t

  HF_TYPE_UI8,		// uint18_t
  HF_TYPE_UI16,		// uint16_t
  HF_TYPE_UI32,		// uint32_t
  HF_TYPE_UI64,		// uint64_t ~= size_t

  HF_TYPE_F32,		// float
  HF_TYPE_F64,		// double

  
  HF_TYPE_A,		// container

  HF_TYPE_INVALID,	// data is invalid. type can't be decided.
  HF_TYPE_BOUNDARY__VALID_TYPE_LIMIT
} hft;

static inline bool hft_is_valid(hft t);
static inline bool hft_is_numeric(hft t);
size_t hft_size(hft t, hfe *e);
static inline hft hft_is(void const *ptr);

typedef struct {
  hft type;
  hfe error;
  char *data;
  size_t len;
} hfs;

hfs hfs_new_n(char const *s, size_t len);
static inline hfs hfs_new(char const *s);

hfe hfs_free(hfs *s);

typedef struct {
  hft type;
  hfe error;
  struct {
    char const *data;
    size_t len;
    hfs const *src;
  } _private_do_no_use_directly__use_getter_instead_XD;
} hfsv;

hfsv hfsv_new_n(char const *s, size_t len);
static inline hfsv hfsv_new(char const *s);
size_t hfsv_len(hfsv const *sv);
char const *hfsv_data(hfsv const *sv);
hfsv hfsv_borrow(const hfs *const s);


typedef struct {
  hft type;
  hft el_type;
  hfe error;
  void *data;
  size_t len;
} hfa;

hfa hfa_new(void *data, size_t arr_len, hft el_type);
size_t hfa_len(size_t total_size, hft data_holding, hfe *e);
#define hfa_data(hfa_arr, data_type) ((data_type*)(hfa_arr).data)
hfe hfa_free(hfa *a);
#endif /* HF_H */
// ----------------------------------------------------------------------------
#ifdef HF_IMPLEMENTATION


static inline bool hft_is_valid(hft t) {
  return (t >= HF_TYPE_S && t < HF_TYPE_INVALID);
}
static inline bool hft_is_numeric(hft t) {
  return ((t >= HF_TYPE_I8) && (t <= HF_TYPE_F64));
}

size_t hft_size(hft t, hfe *e) {
  if (!hft_is_valid(t)) {
    if (e) *e = HF_ERR_INVALID_TYPE;
    return 0;
  }
  
  switch(t) {
  case HF_TYPE_I8:	return sizeof(int8_t);
  case HF_TYPE_I16:	return sizeof(int16_t);
  case HF_TYPE_I32:	return sizeof(int32_t);
  case HF_TYPE_I64:	return sizeof(int64_t);
    
  case HF_TYPE_UI8:	return sizeof(uint8_t);
  case HF_TYPE_UI16:	return sizeof(uint16_t);
  case HF_TYPE_UI32:	return sizeof(uint32_t);
  case HF_TYPE_UI64:	return sizeof(uint64_t);
    
  case HF_TYPE_F32:	return sizeof(float);
  case HF_TYPE_F64:	return sizeof(double);
    
  case HF_TYPE_S:	// return sizeof(hfs);
  case HF_TYPE_SV:	// return sizeof(hfsv);
  case HF_TYPE_A:	// return sizeof(hfa);
    
  case HF_TYPE_INVALID:
  case HF_TYPE_BOUNDARY__VALID_TYPE_LIMIT:	return 0;
  default:
    if (e) *e  = HF_ERR_UNSUPPORTED_TYPE;
    return 0;
  }
}

static inline hft hft_is(void const *ptr) {
  return *(hft const*) ptr;
}


hfs hfs_new_n(char const *s, size_t len) {
  hfs out = {.type = HF_TYPE_S, .error = HF_ERR_NONE, .data = NULL, .len = 0 };
  if(!s) {
    out.error = (len == 0) ? HF_ERR_NULL_INPUT : HF_ERR_LEN_NON_ZERO;
    return out;
  }

  if (len == SIZE_MAX) {
    out.error = HF_ERR_LEN_EXCEEDED;
    return out;
  }

  char *cpy = (char*) malloc(len +1);
  if (!cpy) {
    out.error = HF_ERR_MALLOC_FAILED;
    return out;
  }
  
  memcpy(cpy, s, len);
  cpy[len] = '\0';
  out.data = cpy;
  out.len  = len;
  return out;
}

static inline hfs hfs_new(char const *s)
{
    return hfs_new_n(s, s ? strlen(s) : 0);
}



hfe hfs_free(hfs *s) {
  if (!s) return HF_ERR_NULL_INPUT;
  if(s->type != HF_TYPE_S) return HF_ERR_UNSUPPORTED_TYPE;
  if(!s->data) {
    s->error = HF_ERR_NONE;
    s->len = 0;
    return HF_ERR_NONE;
  }
  free(s->data);
  *s = (hfs) {.type = s->type, .error = HF_ERR_NONE, .data = NULL, .len = 0};
  return HF_ERR_NONE;
}



hfsv hfsv_new_n(char const *s, size_t len) {
  hfsv out = {.type = HF_TYPE_SV, .error = HF_ERR_NONE};
  if (!s) {
    out.error = (len == 0) ?  HF_ERR_NULL_INPUT : HF_ERR_LEN_NON_ZERO;
    return out;
  }

  if (len == SIZE_MAX) {
    out.error = HF_ERR_LEN_EXCEEDED;
    return out;
  }
  out._private_do_no_use_directly__use_getter_instead_XD.data = s;
  out._private_do_no_use_directly__use_getter_instead_XD.len = len;
  return out;
}

static inline hfsv hfsv_new(char const *s)
{
    return hfsv_new_n(s, s ? strlen(s) : 0);
}

size_t hfsv_len(hfsv const *sv) {
  if (!sv) return 0;

  hfs const *heap_src = sv->_private_do_no_use_directly__use_getter_instead_XD.src;
  if (heap_src) return heap_src->len;  // if (heap source) return its length.
  
  return sv->_private_do_no_use_directly__use_getter_instead_XD.len;
}

char const *hfsv_data(hfsv const *sv) {
  if (!sv) return NULL;
  if (sv->_private_do_no_use_directly__use_getter_instead_XD.src) 
    return sv->_private_do_no_use_directly__use_getter_instead_XD.src->data;

  return sv->_private_do_no_use_directly__use_getter_instead_XD.data;
}

hfsv hfsv_borrow(hfs const *const s) {
  if (!s) return hfsv_new_n(NULL, 0);
  hfsv out = hfsv_new_n(s->data, s->len);
  out._private_do_no_use_directly__use_getter_instead_XD.src = s;
  return out;
}

hfa hfa_new(void *data, size_t arr_size, hft el_type) {
  hfa out = {
    .type = HF_TYPE_A, .el_type = HF_TYPE_INVALID, .data = NULL, .len = 0 };

  if (!hft_is_valid(el_type) || !hft_is_numeric(el_type)) {
    out.error = HF_ERR_INVALID_TYPE;
    return out;
  }
  if (!data) {
    out.error = (arr_size == 0) ? HF_ERR_NULL_INPUT : HF_ERR_ARR_SIZE_NON_ZERO;
    return out;
  }
  out.el_type = el_type;
  out.len = hfa_len(arr_size, el_type, &out.error);
  if (out.error != HF_ERR_NONE) return out;

  size_t el_size = hft_size(el_type, &out.error);
  if (out.error != HF_ERR_NONE) return out;
  if (out.len > SIZE_MAX / el_size) {
    out.error = HF_ERR_INVALID_LENGTH;
    return out;
  }
  
  size_t bytes = out.len * el_size;
  void *copy = (void*) malloc(bytes);
  if (!copy) {
    out.error = HF_ERR_MALLOC_FAILED;
    return out;
  }

  memcpy(copy, data, bytes);
  out.data = copy;
  return out;
}

size_t hfa_len(size_t total_size, hft of_type, hfe *e) {
  if (total_size == 0) {
    if (e) *e = HF_ERR_NONE;
    return 0;
  }

  if(!hft_is_valid(of_type)) {
    if (e) *e = HF_ERR_INVALID_TYPE;
    return 0;
  }

  if(e && *e != HF_ERR_NONE) return 0;
  
  size_t el_size = hft_size(of_type, e);
  if (el_size == 0) {
    if (e) *e = HF_ERR_INVALID_SIZE;
    return 0;
  }
  if (total_size % el_size != 0) {
    *e = HF_ERR_INVALID_LENGTH;
    return 0;
  }

  return total_size / el_size;
}


hfe hfa_free(hfa *a) {
  if (!a) return HF_ERR_NULL_INPUT;
  if (a->type != HF_TYPE_A) return HF_ERR_UNSUPPORTED_TYPE;
  if (a->el_type == HF_TYPE_INVALID) return HF_ERR_INVALID_TYPE;
  if(!a->data) {
    a->el_type = HF_TYPE_INVALID;
    a->error = HF_ERR_NONE;
    a->len = 0;
    return HF_ERR_NONE;
  }
  free(a->data);
  *a = (hfa){
    .type = a->type, .el_type = HF_TYPE_INVALID, .error = HF_ERR_NONE,
    .data = NULL, .len = 0,
  };
  return HF_ERR_NONE;
}

#endif /* HF_IMPLEMENTATION */
