#pragma once

#include <neorv32.h>

#include "parameters.h"
#include "string.h"
#include "LOCO_SHAKE_driver.h"
#include "CROSS_LOCO_SHAKE.h"

static unsigned int totalSqueezeByteLen;

/************************* CSPRNG ********************************/

/* initializes a CSPRNG, given the seed and a state pointer */
static inline
void csprng_initialize_LOCO_SHAKE(
    const unsigned char * const seed,
    const uint32_t seed_len_bytes,
    unsigned int totalSqueezeByteLen,
    const uint16_t dsc
) {
    #if defined(CATEGORY_1)
        init_LOCO_SHAKE(0, totalSqueezeByteLen); //SHAKE128 mode
    #else
        init_LOCO_SHAKE(1, totalSqueezeByteLen); //SHAKE256 mode
    #endif
    absorb_LOCO_SHAKE_inc(seed, seed_len_bytes, false);
    uint8_t dsc_ordered[2];
    dsc_ordered[0] = dsc & 0xff;
    dsc_ordered[1] = (dsc >> 8) & 0xff;
    absorb_LOCO_SHAKE_inc(dsc_ordered, 2, false);
    //1111 domain separation for SHAKE128 and SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
}

/* extracts xlen bytes from the CSPRNG, given the state */
static inline
void csprng_randombytes_LOCO_SHAKE(
    unsigned char * const x,
    unsigned long long xlen
) {
    squeeze_LOCO_SHAKE_inc(x, xlen);
}

/************************* HASH functions ********************************/

/* Opaque algorithm agnostic hash call */
static inline
void hash_LOCO_SHAKE(
    uint8_t digest[HASH_DIGEST_LENGTH],
    const unsigned char *const m,
    const uint64_t mlen,
    const uint16_t dsc
) {
    /* SHAKE with a 2*lambda bit digest is employed also for hashing */
    #if defined(CATEGORY_1)
        init_LOCO_SHAKE(0, HASH_DIGEST_LENGTH); //SHAKE128 mode
    #else
        init_LOCO_SHAKE(1, HASH_DIGEST_LENGTH); //SHAKE256 mode
    #endif
    absorb_LOCO_SHAKE_inc(m, mlen, false);
    uint8_t dsc_ordered[2];
    dsc_ordered[0] = dsc & 0xff;
    dsc_ordered[1] = (dsc >> 8) & 0xff;
    absorb_LOCO_SHAKE_inc(dsc_ordered, 2, false);
    //1111 domain separation for SHAKE128 and SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
    squeeze_LOCO_SHAKE_inc(digest, HASH_DIGEST_LENGTH);
}

/***************** Specialized CSPRNGs for non binary domains *****************/

#define BITS_FOR_P BITS_TO_REPRESENT(P-1)
#define BITS_FOR_Z BITS_TO_REPRESENT(Z-1)

static inline
void csprng_fp_vec_LOCO_SHAKE(FP_ELEM res[N]) {

    const FP_ELEM mask = ( (FP_ELEM) 1 << BITS_FOR_P) - 1;
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_N_FP_CT_RNG,8)/8];

    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, sizeof(CSPRNG_buffer));

    int placed = 0;
    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }
    /* position of the next fresh byte in CSPRNG_buffer*/
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;
    while(placed < N) {
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        res[placed] = sub_buffer & mask;
        if (res[placed] < P) {
           placed++;
        }
        sub_buffer = sub_buffer >> BITS_FOR_P;
        bits_in_sub_buf -= BITS_FOR_P;
    }
}

#define BITS_FOR_P_M_ONE BITS_TO_REPRESENT(P-2)

static inline
void csprng_fp_vec_chall_1_LOCO_SHAKE(FP_ELEM res[T]){
    const FP_ELEM mask = ( (FP_ELEM) 1 << BITS_FOR_P_M_ONE) - 1;
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_CHALL_1_FPSTAR_CT_RNG,8)/8];

    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, sizeof(CSPRNG_buffer));

    int placed = 0;
    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }
    /* position of the next fresh byte in CSPRNG_buffer*/
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;
    while(placed < T) {
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        /* draw from 0 ... P-2, then add 1*/
        res[placed] = (sub_buffer & mask)+1;
        if (res[placed] < P) {
           placed++;
        }
        sub_buffer = sub_buffer >> BITS_FOR_P_M_ONE;
        bits_in_sub_buf -= BITS_FOR_P_M_ONE;
    }
}

static inline
void csprng_fp_mat_LOCO_SHAKE(FP_ELEM res[K][N-K]){
    const FP_ELEM mask = ( (FP_ELEM) 1 << BITS_TO_REPRESENT(P-1)) - 1;
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_V_CT_RNG,8)/8];

    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, sizeof(CSPRNG_buffer));

    int placed = 0;
    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }
	/* position of the next fresh byte in CSPRNG_buffer*/
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;
    while(placed < K*(N-K)) {
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        *((FP_ELEM*)res+placed) = sub_buffer & mask;
        if (*((FP_ELEM*)res+placed) < P) {
           placed++;
        }
        sub_buffer = sub_buffer >> BITS_FOR_P;
        bits_in_sub_buf -= BITS_FOR_P;
    }
}

#if defined(RSDP)
static inline
void csprng_fz_vec_LOCO_SHAKE(FZ_ELEM res[N]){
    const FZ_ELEM mask = ( (FZ_ELEM) 1 << BITS_TO_REPRESENT(Z-1)) - 1;
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_N_FZ_CT_RNG,8)/8];

    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, sizeof(CSPRNG_buffer));

    int placed = 0;
    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }
	/* position of the next fresh byte in CSPRNG_buffer*/
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;
    while(placed < N) {
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        res[placed] = sub_buffer & mask;
        if (res[placed] < Z) {
           placed++;
        }
        sub_buffer = sub_buffer >> BITS_FOR_Z;
        bits_in_sub_buf -= BITS_FOR_Z;
    }
}
#elif defined(RSDPG)
static inline
void csprng_fz_inf_w_LOCO_SHAKE(FZ_ELEM res[M]){
    const FZ_ELEM mask = ( (FZ_ELEM) 1 << BITS_TO_REPRESENT(Z-1)) - 1;
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_M_FZ_CT_RNG,8)/8];

    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, sizeof(CSPRNG_buffer));

    int placed = 0;
    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }

	/* position of the next fresh byte in CSPRNG_buffer*/
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;
    while(placed < M) {
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        res[placed] = sub_buffer & mask;
        if (res[placed] < Z) {
           placed++;
        }
        sub_buffer = sub_buffer >> BITS_FOR_Z;
        bits_in_sub_buf -= BITS_FOR_Z;
    }
}

static inline
void csprng_fz_mat_LOCO_SHAKE(FZ_ELEM res[M][N-M]){
    const FZ_ELEM mask = ( (FZ_ELEM) 1 << BITS_TO_REPRESENT(Z-1)) - 1;
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_W_CT_RNG,8)/8];

    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, sizeof(CSPRNG_buffer));

    int placed = 0;
    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }
	/* position of the next fresh byte in CSPRNG_buffer*/
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;
    while(placed < M*(N-M)) {
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        *((FZ_ELEM*)res+placed) = sub_buffer & mask;
        if (*((FZ_ELEM*)res+placed) < Z) {
           placed++;
        }
        sub_buffer = sub_buffer >> BITS_FOR_Z;
        bits_in_sub_buf -= BITS_FOR_Z;
    }
}
#endif

#define  POSITION_MASK (( (uint16_t)1 << BITS_TO_REPRESENT(T-1))-1)
/* CSPRNG sampling fixed weight strings */
static inline void expand_digest_to_fixed_weight_LOCO_SHAKE(uint8_t fixed_weight_string[T],
                                   const uint8_t digest[HASH_DIGEST_LENGTH]){

    /* explicit domain separation with unique integer */
    const uint16_t dsc_csprng_b = CSPRNG_DOMAIN_SEP_CONST + (3*T);

    totalSqueezeByteLen = ROUND_UP(BITS_CWSTR_RNG,8)/8;
    csprng_initialize_LOCO_SHAKE(digest, HASH_DIGEST_LENGTH, totalSqueezeByteLen, dsc_csprng_b);
    uint8_t CSPRNG_buffer[ROUND_UP(BITS_CWSTR_RNG,8)/8];
    csprng_randombytes_LOCO_SHAKE(CSPRNG_buffer, ROUND_UP(BITS_CWSTR_RNG,8)/8);

    /* initialize CW string */
    memset(fixed_weight_string,1,W);
    memset(fixed_weight_string+W,0,T-W);

    uint64_t sub_buffer = 0;
    for (int i=0; i<8; i++) {
        sub_buffer |= ((uint64_t) CSPRNG_buffer[i]) << 8*i;
    }
    int bits_in_sub_buf = 64;
    int pos_in_buf = 8;
    int pos_remaining = sizeof(CSPRNG_buffer) - pos_in_buf;

    int curr = 0;
    while(curr < T) {
        /* refill randomness buffer if needed */
        if (bits_in_sub_buf <= 32 && pos_remaining > 0) {
            /* get at most 4 bytes from buffer */
            int refresh_amount = (pos_remaining >= 4) ? 4 : pos_remaining;
            uint32_t refresh_buf = 0;
            for (int i=0; i<refresh_amount; i++) {
                refresh_buf |= ((uint32_t)CSPRNG_buffer[pos_in_buf+i]) << 8*i;
            }
            pos_in_buf += refresh_amount;
            sub_buffer |=  ((uint64_t) refresh_buf) << bits_in_sub_buf;
            bits_in_sub_buf += 8*refresh_amount;
            pos_remaining -= refresh_amount;
        }
        /*we need to draw a number in 0... T-1-curr */
        int bits_for_pos = BITS_TO_REPRESENT(T-1-curr);
        uint64_t pos_mask = ( (uint64_t) 1 <<  bits_for_pos) - 1;
        uint16_t candidate_pos = (sub_buffer & pos_mask);
        if (candidate_pos < T-curr) {
            int dest = curr+candidate_pos;
            /* the position is admissible, swap */
            uint8_t tmp = fixed_weight_string[curr];
            fixed_weight_string[curr] = fixed_weight_string[dest];
            fixed_weight_string[dest] = tmp;
            curr++;
        }
        sub_buffer = sub_buffer >> bits_for_pos;
        bits_in_sub_buf -= bits_for_pos;
    }
}
