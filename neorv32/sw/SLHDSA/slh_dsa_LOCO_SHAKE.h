#ifndef _SLH_DSA_LOCO_SHAKE_H_
#define _SLH_DSA_LOCO_SHAKE_H_

#ifdef __cplusplus
extern "C" {
#endif

#include <stddef.h>
#include <stdint.h>
#include "slh_dsa.h"

extern const slh_param_t slh_dsa_LOCO_SHAKE_128s;
extern const slh_param_t slh_dsa_LOCO_SHAKE_128f;
extern const slh_param_t slh_dsa_LOCO_SHAKE_192s;
extern const slh_param_t slh_dsa_LOCO_SHAKE_192f;
extern const slh_param_t slh_dsa_LOCO_SHAKE_256s;
extern const slh_param_t slh_dsa_LOCO_SHAKE_256f;

int slh_keygen_LOCO_SHAKE(
    uint8_t *sk,
    uint8_t *pk,
    const slh_param_t *prm
);

size_t slh_sign_LOCO_SHAKE(
    uint8_t *sig,
    const uint8_t *m,
    size_t m_sz,
    const uint8_t *ctx,
    size_t ctx_sz,
    const uint8_t *sk,
    const uint8_t *addrnd,
    const slh_param_t *prm
);

int slh_verify_LOCO_SHAKE(
    const uint8_t *m,
    size_t m_sz,
    const uint8_t *sig,
    size_t sig_sz,
    const uint8_t *ctx,
    size_t ctx_sz,
    const uint8_t *pk,
    const slh_param_t *prm
);

#ifdef __cplusplus
}
#endif

#endif