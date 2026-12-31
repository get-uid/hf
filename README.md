# hf

`hf` is a mimimal header only (STB style) C library developed to simplify generic
data handling, array and string operations and manipulations with a defined
memory ownership archtecture. It brings the convenience utility functions such
as map, filter, reduce, and others commonly found in high level languages.

The goal of this project is to provide simple, minimal, reusable code.


## Overview

**hf** supports primarily 3 architecture structures which forms the core of all
the helper functionality it provides.

1. `hfs` (hf-string): A Heap allocated string. it owns data, needs to be freed!
2. `hfsv` (hf-string-view): a stack/heap allocated string. it only borrows. never to be freed.
3. `hfa` (hf-array): an array structure which holds numeric types. (strings are not supported).


## Current Status

The project is currently in the early stage of developement, features, unit-tests
and functionality are being updated/added.


## Whats *hf*?

hf can mean a lot of things here are come possibilities.
- hf: helper functions
- hf: handy funcitons
- hf: horny functions

## Getting Started

1. Obtain a copy of `hf.h` header file from  `/include/hf.h`
```console
wget "https://raw.githubusercontent.com/get-uid/hf/refs/heads/dev/include/hf.h"
```

2. Include the file in your project.
```C
#inlude "hf.h"
```

3. Define the pre-processor directive to use the library.
> [!NOTE]
> The pre-processor `#define` must be before the `#include "hf.h"`.
```C
#define HF_IMPLEMENTATION
```
4. There is nothing else to do other than compiling and using it.
> [!IMPORTANT]
> When the lib. is included in other files **DO NOT** add `#define HF_IMPLEMENTATION` again.