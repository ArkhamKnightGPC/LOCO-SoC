#pragma once

#include <neorv32.h>
#include "string.h"

//let's keep neorv32_randombytes deterministic for correctness tests!!
static uint8_t next = 1;
static inline void neorv32_set_seed(uint8_t seed) {
    next = seed;
}
static inline uint8_t neorv32_rand(void) {
    return next = (next * 3 + 7)%16;
}

static inline void neorv32_randombytes(
    unsigned char * x,
    unsigned long long xlen
) {
    /*neorv32_trng_fifo_clear();
    for (unsigned long long i = 0; i < xlen; i++) {
        while(neorv32_trng_data_avail() == 0);
        uint8_t byte = neorv32_trng_data_get();
        x[i] = byte;
    }*/

   for (unsigned long long i = 0; i < xlen; i++) {
        x[i] = (char)neorv32_rand();
   }
}