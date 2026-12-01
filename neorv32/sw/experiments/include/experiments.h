#include <neorv32.h>
#include <stdlib.h>
#include <stdint.h>

#include "neorv32_custom_helpers.h"

#include "LOCO_SHAKE_driver.h"
#include "neorv32_randombytes.h"

#if defined(USE_CROSS)
#include "fips202.h"
#include "csprng_hash.h"
#include "csprng_hash_LOCO_SHAKE.h"
#include "CROSS.h"
#include "CROSS_LOCO_SHAKE.h"
#endif

#if defined(USE_SLHDSA)
#include "slh_adrs.h"
#include "slh_var.h"
#include "slh_param.h"
#include "slh_dsa.h"
#include "slh_dsa_LOCO_SHAKE.h"
#endif

#if defined(USE_CROSS)

void run_shake128_test(uint8_t seed, size_t inputByteLen, size_t outputByteLen);
void run_shake256_test(uint8_t seed, size_t inputByteLen, size_t outputByteLen);
void run_custom_hash_test();

void run_CROSS_KEYGEN_ref_test(
	sk_t *SK,
	pk_t *PK
);
void run_CROSS_SIGN_ref_test(
	const sk_t *SK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
);
void run_CROSS_VERIFY_ref_test(
	pk_t *PK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
);

void run_CROSS_KEYGEN_accelerated_test(
	sk_t *SK,
	pk_t *PK
);
void run_CROSS_SIGN_accelerated_test(
	const sk_t *SK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
);
void run_CROSS_VERIFY_accelerated_test(
	pk_t *PK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
);
#endif

#if defined(USE_SLHDSA)

void run_slh_param_test();

#define pkByteLen 32
static uint8_t slhdsa_pk[pkByteLen];
#define skByteLen 64
static uint8_t slhdsa_sk[skByteLen];
//#define sigByteLen 17088
#define sigByteLen 1200
static uint8_t slhdsa_sig[sigByteLen];

void run_SLHDSA_KEYGEN_ref_test(
  uint8_t *sk,
  uint8_t *pk,
  const slh_param_t *prm
);
void run_SLHDSA_SIGN_ref_test(
  uint8_t *sig,
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sk,
  const uint8_t *addrnd,
  const slh_param_t *prm
);
void run_SLHDSA_VERIFY_ref_test(
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sig,
  size_t sig_sz,
  const uint8_t *pk,
  const slh_param_t *prm
);
void run_SLHDSA_KEYGEN_accelerated_test(
  uint8_t *sk,
  uint8_t *pk,
  const slh_param_t *prm
);
void run_SLHDSA_SIGN_accelerated_test(
  uint8_t *sig,
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sk,
  const uint8_t *addrnd,
  const slh_param_t *prm
);
void run_SLHDSA_VERIFY_accelerated_test(
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sig,
  size_t sig_sz,
  const uint8_t *pk,
  const slh_param_t *prm
);
#endif