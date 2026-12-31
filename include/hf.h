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

  HF_ERR_LEN,
} hfe;


typedef enum {
  HF_TYP_S = 0,		// hfs
  HF_TYP_SV,		// hfsv

  
  HF_TYP_I8,		// int8_t
  HF_TYP_I16,		// int16_t
  HF_TYP_I32,		// int32_t
  HF_TYP_I64,		// int64_t ~= ssize_t

  HF_TYP_UI8,		// uint18_t
  HF_TYP_UI16,		// uint16_t
  HF_TYP_UI32,		// uint32_t
  HF_TYP_UI64,		// uint64_t ~= size_t

  HF_TYP_F32,		// float
  HF_TYP_F64,		// double

  
  HF_TYP_A,		// container

  HF_TYP_INVALID,	// data is invalid. type can't be decided.
  HF_TYP_LEN,
} hft;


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



#endif /* HF_H */
// ----------------------------------------------------------------------------
#ifdef HF_IMPLEMENTATION

hfs hfs_new_n(char const *s, size_t len) {
  hfs out = {.type = HF_S, .error = HF_ERR_NONE, .data = NULL, .len = 0 };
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
  if(s->type != HF_S) return HF_ERR_UNSUPPORTED_TYPE;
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
  hfsv out = {.type = HF_SV, .error = HF_ERR_NONE};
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
#endif /* HF_IMPLEMENTATION */
