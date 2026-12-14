# strings.h

A simple C library for manipulating strings with owned storage. Provides functions for chopping, trimming, and converting between C strings and the custom `string` type.

## Features
- Chop strings from the left or right
- Chop until a specific character is found
- Trim whitespace from the left or right
- Convert between C strings and the custom `string` type
- Memory management with `string_free`

## Usage
Include the header and define `STRINGS_H_IMPLEMENTATION` in one source file:

```c
#define STRINGS_H_IMPLEMENTATION
#include "strings.h"
```