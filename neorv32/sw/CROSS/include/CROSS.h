/**
 *
 * (Modified) Reference ISO-C11 Implementation of CROSS.
 * Dynamic memory allocations substituted for static allocations to prevent stack overflow errors with FPGA memory constraints
 *
 * @version 2.3 (October 2026)
 *
 * Authors listed in alphabetical order:
 *
 * @author: Alessandro Barenghi <alessandro.barenghi@polimi.it>
 * @author: Marco Gianvecchio <marco.gianvecchio@mail.polimi.it>
 * @author: Patrick Karl <patrick.karl@tum.de>
 * @author: Gerardo Pelosi <gerardo.pelosi@polimi.it>
 * @author: Jonas Schupp <jonas.schupp@tum.de>
 * @author: Gabriel Pereira <gabriel.pereira-de-carvalho.2022@polytechnique.org>
 *
 *
 * This code is hereby placed in the public domain.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHORS ''AS IS'' AND ANY EXPRESS
 * OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHORS OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR
 * BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE
 * OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
 * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 **/

#pragma once

#include <stdint.h>

#include "pack_unpack.h"
#include "parameters.h"

/* Public key: the parity check matrix is shrunk to a seed, syndrome
 * represented in full */
typedef struct {
   uint8_t seed_pk[KEYPAIR_SEED_LENGTH_BYTES];
   uint8_t s[DENSELY_PACKED_FP_SYN_SIZE];
} pk_t;

/* Private key: just a single seed*/
typedef struct {
   uint8_t seed_sk[KEYPAIR_SEED_LENGTH_BYTES];
} sk_t;

typedef struct {
  uint8_t y[DENSELY_PACKED_FP_VEC_SIZE];
#if defined(RSDP)
  uint8_t v_bar[DENSELY_PACKED_FZ_VEC_SIZE];
#elif defined(RSDPG)
  uint8_t v_G_bar[DENSELY_PACKED_FZ_RSDP_G_VEC_SIZE];
#endif
} resp_0_t;

/* Signature: */
typedef struct {
   uint8_t salt[SALT_LENGTH_BYTES];
   uint8_t digest_cmt[HASH_DIGEST_LENGTH];
   uint8_t digest_chall_2[HASH_DIGEST_LENGTH];
#if defined(NO_TREES)
   uint8_t path[W*SEED_LENGTH_BYTES];
   uint8_t proof[W*HASH_DIGEST_LENGTH];
#else
   /*Seed tree paths storage*/
   uint8_t path[TREE_NODES_TO_STORE*SEED_LENGTH_BYTES];
   /*Merkle tree proof field.*/
   uint8_t proof[HASH_DIGEST_LENGTH*TREE_NODES_TO_STORE];
#endif
   uint8_t resp_1[T-W][HASH_DIGEST_LENGTH];
   resp_0_t resp_0[T-W];
} CROSS_sig_t;

//-------------------------------------------------------------------------//
/* dynamic allocation causes NEORV32_RTE_PANIC because of stack overflow
=> reference code modified in favor of static allocations */

/* --- Key Generation / Key Material --- */
static uint8_t seed_e_seed_pk[2][KEYPAIR_SEED_LENGTH_BYTES];
static FP_ELEM V_tr[K][N - K];
#if defined(RSDPG)
static FZ_ELEM W_mat[M][N - M];
static FZ_ELEM e_G_bar[M];
#endif
static FZ_ELEM e_bar[N];
static FP_ELEM s[N - K];

/* --- Signing (`CROSS_sign`) --- */
static uint8_t root_seed[SEED_LENGTH_BYTES];
#if defined(NO_TREES)
static unsigned char round_seeds[T * SEED_LENGTH_BYTES];
#else
static uint8_t seed_tree[SEED_LENGTH_BYTES * NUM_NODES_SEED_TREE];
static unsigned char round_seeds[T * SEED_LENGTH_BYTES];
#endif

static FZ_ELEM e_bar_prime[T][N];
static FZ_ELEM v_bar[T][N];
static FP_ELEM u_prime[T][N];
static FP_ELEM s_prime[N - K];

#if defined(RSDP)
static uint8_t cmt_0_i_input[DENSELY_PACKED_FP_SYN_SIZE +
                             DENSELY_PACKED_FZ_VEC_SIZE +
                             SALT_LENGTH_BYTES];
#elif defined(RSDPG)
static FZ_ELEM e_G_bar_prime[M];
static FZ_ELEM v_G_bar[T][M];
static uint8_t cmt_0_i_input[DENSELY_PACKED_FP_SYN_SIZE +
                             DENSELY_PACKED_FZ_RSDP_G_VEC_SIZE +
                             SALT_LENGTH_BYTES];
#endif

static uint8_t cmt_1_i_input[SEED_LENGTH_BYTES + SALT_LENGTH_BYTES];
static uint8_t cmt_0[T][HASH_DIGEST_LENGTH];
static uint8_t cmt_1[T * HASH_DIGEST_LENGTH];

static FP_ELEM v[N];
static FP_ELEM u[N];

static uint8_t digest_cmt0_cmt1[2 * HASH_DIGEST_LENGTH];
#if defined(NO_TREES)
#else
static uint8_t merkle_tree_0[NUM_NODES_MERKLE_TREE * HASH_DIGEST_LENGTH];
#endif

static uint8_t digest_msg_cmt_salt[2 * HASH_DIGEST_LENGTH + SALT_LENGTH_BYTES];
static uint8_t digest_chall_1[HASH_DIGEST_LENGTH];
static FP_ELEM chall_1[T];

static FP_ELEM y[T][N];
static uint8_t y_digest_chall_1[T * DENSELY_PACKED_FP_VEC_SIZE + HASH_DIGEST_LENGTH];
static uint8_t chall_2[T];

/* --- Verification (`CROSS_verify`) --- */
static FP_ELEM V_tr_verify[K][N - K];
#if defined(RSDPG)
static FZ_ELEM W_mat_verify[M][N - M];
#endif
static FP_ELEM s_verify[N - K];

static uint8_t digest_msg_cmt_salt_verify[2 * HASH_DIGEST_LENGTH + SALT_LENGTH_BYTES];
static uint8_t digest_chall_1_verify[HASH_DIGEST_LENGTH];
static FP_ELEM chall_1_verify[T];
static uint8_t chall_2_verify[T];

#if defined(NO_TREES)
static uint8_t round_seeds_verify[T * SEED_LENGTH_BYTES];
#else
static uint8_t seed_tree_verify[SEED_LENGTH_BYTES * NUM_NODES_SEED_TREE];
static unsigned char round_seeds_verify[T * SEED_LENGTH_BYTES];
#endif

#if defined(RSDP)
static uint8_t cmt_0_i_input_verify[DENSELY_PACKED_FP_SYN_SIZE +
                                    DENSELY_PACKED_FZ_VEC_SIZE +
                                    SALT_LENGTH_BYTES];
#elif defined(RSDPG)
static uint8_t cmt_0_i_input_verify[DENSELY_PACKED_FP_SYN_SIZE +
                                    DENSELY_PACKED_FZ_RSDP_G_VEC_SIZE +
                                    SALT_LENGTH_BYTES];
#endif

static uint8_t cmt_1_i_input_verify[SEED_LENGTH_BYTES + SALT_LENGTH_BYTES];
static uint8_t cmt_0_verify[T][HASH_DIGEST_LENGTH];
static uint8_t cmt_1_verify[T * HASH_DIGEST_LENGTH];

static FZ_ELEM e_bar_prime_verify[N];
static FP_ELEM u_prime_verify[N];
#if defined(RSDPG)
static FZ_ELEM e_G_bar_prime_verify[M];
static FZ_ELEM v_G_bar_verify[M];
#endif

static FP_ELEM y_prime_verify[N];
static FP_ELEM y_prime_H_verify[N - K];
static FP_ELEM s_prime_verify[N - K];
static FP_ELEM y_verify[T][N];

static FZ_ELEM v_bar_verify[N];
static FP_ELEM v_verify[N];

static uint8_t digest_cmt0_cmt1_verify[2 * HASH_DIGEST_LENGTH];
static uint8_t digest_cmt_prime_verify[HASH_DIGEST_LENGTH];
static uint8_t y_digest_chall_1_verify[T * DENSELY_PACKED_FP_VEC_SIZE + HASH_DIGEST_LENGTH];
static uint8_t digest_chall_2_prime_verify[HASH_DIGEST_LENGTH];
//-------------------------------------------------------------------------//


/* keygen cannot fail */
void CROSS_keygen(sk_t *SK,
                 pk_t *PK);

/* sign cannot fail */
void CROSS_sign(const sk_t * const SK,
                const char * const m,
                const uint64_t mlen,
                CROSS_sig_t * const sig);

/* verify returns 1 if signature is ok, 0 otherwise */
int CROSS_verify(const pk_t * const PK,
                 const char * const m,
                 const uint64_t mlen,
                 const CROSS_sig_t * const sig);
