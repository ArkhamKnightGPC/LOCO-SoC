#pragma once

#include <neorv32.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#include "neorv32_custom_helpers.h"

#if defined(USE_CROSS)
   #if defined(CATEGORY_1)
      #define SHA3_MODE 0
   #else
      #define SHA3_MODE 1
   #endif
#endif

/* REG[0] bit 0: clear (asserted to clear LOCO-SHAKE registers)
   REG[0] bit1: sha3_mode=0 (SHAKE128) or 1 (SHAKE256) */
void init_LOCO_SHAKE(
   uint8_t sha3_mode,
   unsigned int totalSqueezeByteLen
);

// message string can be absorbed incrementally over multiple absorb calls flag last_inc indicates the last absorb call
void absorb_LOCO_SHAKE_inc(
   const unsigned char *input,
   unsigned int inputByteLen,
   bool last_inc
);

void squeeze_LOCO_SHAKE_inc(
   unsigned char *output,
   unsigned int outputByteLen
);