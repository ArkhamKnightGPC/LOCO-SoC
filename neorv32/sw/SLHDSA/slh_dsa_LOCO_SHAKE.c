/* === Hardware-accelerated SLH-DSA instantiation using LOCO-SHAKE */

#include <string.h>
#include "slh_adrs.h"
#include "slh_var.h"
#include "sha3_api.h"

#include "LOCO_SHAKE_driver.h"
#include "slh_dsa_LOCO_SHAKE.h"

/* Hmsg(R, PK.seed, PK.root, M) = SHAKE256(R || PK.seed || PK.root || [0x00 || ctx_sz || ctx] || M, 8m) */
static void LOCO_SHAKE_h_msg(
    slh_var_t *var,
    uint8_t *h,
    const uint8_t *r,
    const uint8_t *m,
    size_t m_sz,
    const uint8_t *ctx,
    size_t ctx_sz
){
    size_t n = var->prm->n;
    uint8_t buf[2];
    bool has_ctx = (ctx_sz != SLH_CTX_SZ_NO_CONTEXT);
    bool has_m = (m != NULL && m_sz > 0);

    init_LOCO_SHAKE(1, var->prm->m);

    absorb_LOCO_SHAKE_inc(r, n, false);
    absorb_LOCO_SHAKE_inc(var->pk_seed, n, false);
    absorb_LOCO_SHAKE_inc(var->pk_root, n, false);

    if (has_ctx) {
        buf[0] = 0;
        buf[1] = ctx_sz & 0xFF;
        absorb_LOCO_SHAKE_inc(buf, 2, false);
        if (ctx != NULL && ctx_sz > 0) {
            absorb_LOCO_SHAKE_inc(ctx, ctx_sz, false);
        }
    }

    if (has_m) {
        absorb_LOCO_SHAKE_inc(m, m_sz, false);
    }
    //1111 domain separation for SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
    squeeze_LOCO_SHAKE_inc(h, var->prm->m);
}

/* F(PK.seed, ADRS, M1) = SHAKE256(PK.seed || ADRS || M1, 8n) */
static void LOCO_SHAKE_f(slh_var_t *var, uint8_t *h, const uint8_t *m1)
{
    size_t n = var->prm->n;
    init_LOCO_SHAKE(1, n);
    absorb_LOCO_SHAKE_inc(var->pk_seed, n, false);
    absorb_LOCO_SHAKE_inc((const uint8_t *)var->adrs->u8, 32, false);
    absorb_LOCO_SHAKE_inc(m1, n, false);
    //1111 domain separation for SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
    squeeze_LOCO_SHAKE_inc(h, n);
}

/* PRF(PK.seed, SK.seed, ADRS) = SHAKE256(PK.seed || ADRS || SK.seed, 8n) */
static void LOCO_SHAKE_prf(slh_var_t *var, uint8_t *h)
{
    LOCO_SHAKE_f(var, h, var->sk_seed);
}

/* PRFmsg(SK.prf, opt_rand, M) = SHAKE256(SK.prf || opt_rand || [0x00 || ctx_sz || ctx] || M, 8n) */
static void LOCO_SHAKE_prf_msg(slh_var_t *var, uint8_t *h, const uint8_t *opt_rand,
                               const uint8_t *m, size_t m_sz, const uint8_t *ctx,
                               size_t ctx_sz)
{
    size_t n = var->prm->n;
    uint8_t buf[2];
    bool has_ctx = (ctx_sz != SLH_CTX_SZ_NO_CONTEXT);
    bool has_m = (m != NULL && m_sz > 0);

    init_LOCO_SHAKE(1, n);
    absorb_LOCO_SHAKE_inc(var->sk_prf, n, false);
    absorb_LOCO_SHAKE_inc(opt_rand, n, false);

    if (has_ctx) {
        buf[0] = 0;
        buf[1] = ctx_sz & 0xFF;
        absorb_LOCO_SHAKE_inc(buf, 2, false);
        if (ctx != NULL && ctx_sz > 0) {
            absorb_LOCO_SHAKE_inc(ctx, ctx_sz, false);
        }
    }

    if (has_m) {
        absorb_LOCO_SHAKE_inc(m, m_sz, false);
    }
    //1111 domain separation for SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
    squeeze_LOCO_SHAKE_inc(h, n);
}

/* T_l(PK.seed, ADRS, M) = SHAKE256(PK.seed || ADRS || Ml, 8n) */
static void LOCO_SHAKE_t(slh_var_t *var, uint8_t *h, const uint8_t *m, size_t m_sz)
{
    size_t n = var->prm->n;
    init_LOCO_SHAKE(1, n);
    absorb_LOCO_SHAKE_inc(var->pk_seed, n, false);
    absorb_LOCO_SHAKE_inc((const uint8_t *)var->adrs->u8, 32, false);
    absorb_LOCO_SHAKE_inc(m, m_sz, false);
    //1111 domain separation for SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
    squeeze_LOCO_SHAKE_inc(h, n);
}

/* H(PK.seed, ADRS, M2) = SHAKE256(PK.seed || ADRS || M1 || M2, 8n) */
static void LOCO_SHAKE_h(slh_var_t *var, uint8_t *h, const uint8_t *m1,
                         const uint8_t *m2)
{
    size_t n = var->prm->n;
    init_LOCO_SHAKE(1, n);
    absorb_LOCO_SHAKE_inc(var->pk_seed, n, false);
    absorb_LOCO_SHAKE_inc((const uint8_t *)var->adrs->u8, 32, false);
    absorb_LOCO_SHAKE_inc(m1, n, false);
    absorb_LOCO_SHAKE_inc(m2, n, false);
    //1111 domain separation for SHAKE256 + 0001 to start 10*1 padding => 0x1f
    const uint8_t final_byte = 0x1f;
    absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
    squeeze_LOCO_SHAKE_inc(h, n);
}

/* Create a context */
static void LOCO_SHAKE_mk_var(slh_var_t *var, const uint8_t *pk, const uint8_t *sk,
                              const slh_param_t *prm)
{
    size_t n = prm->n;

    var->prm = prm;
    if (sk != NULL) {
        memcpy(var->sk_seed, sk, n);
        memcpy(var->sk_prf, sk + n, n);
        memcpy(var->pk_seed, sk + 2 * n, n);
        memcpy(var->pk_root, sk + 3 * n, n);
    } else if (pk != NULL) {
        memcpy(var->pk_seed, pk, n);
        memcpy(var->pk_root, pk + n, n);
    }

    var->adrs = &var->t_adrs;
}

/* Algorithm 5: chain(X, i, s, PK.seed, ADRS) */
static void LOCO_SHAKE_chain(slh_var_t *var, uint8_t *tmp, const uint8_t *x,
                             uint32_t i, uint32_t s)
{
    size_t n = var->prm->n;

    memmove(tmp, x, n);

    for (uint32_t j = 0; j < s; j++) {
        adrs_set_hash_address(var, i + j);
        init_LOCO_SHAKE(1, n);
        absorb_LOCO_SHAKE_inc(var->pk_seed, n, false);
        absorb_LOCO_SHAKE_inc((const uint8_t *)var->adrs->u8, 32, false);
        absorb_LOCO_SHAKE_inc(tmp, n, false);
        //1111 domain separation for SHAKE256 + 0001 to start 10*1 padding => 0x1f
        const uint8_t final_byte = 0x1f;
        absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
        squeeze_LOCO_SHAKE_inc(tmp, n);
    }
}

/* WOTS PRF + Chain */
static void LOCO_SHAKE_wots_chain(slh_var_t *var, uint8_t *tmp, uint32_t s)
{
    adrs_set_type(var, ADRS_WOTS_PRF);
    adrs_set_tree_index(var, 0);
    LOCO_SHAKE_prf(var, tmp);

    adrs_set_type(var, ADRS_WOTS_HASH);
    LOCO_SHAKE_chain(var, tmp, tmp, 0, s);
}

/* FORS PRF + F (if s == 1) */
static void LOCO_SHAKE_fors_hash(slh_var_t *var, uint8_t *tmp, uint32_t s)
{
    adrs_set_type(var, ADRS_FORS_PRF);
    adrs_set_tree_height(var, 0);
    LOCO_SHAKE_prf(var, tmp);

    if (s == 1) {
        adrs_set_type(var, ADRS_FORS_TREE);
        LOCO_SHAKE_f(var, tmp, tmp);
    }
}

static void shake_f(slh_var_t *var, uint8_t *h, const uint8_t *m1)
{
  sha3_var_t sha3;
  size_t n = var->prm->n;

  shake256_init(&sha3);
  shake_update(&sha3, var->pk_seed, n);
  shake_update(&sha3, (const uint8_t *)var->adrs->u8, 32);
  shake_update(&sha3, m1, n);

  shake_out(&sha3, h, n);
}

static void shake_prf(slh_var_t *var, uint8_t *h)
{
  shake_f(var, h, var->sk_seed);
}

static void shake_chain(slh_var_t *var, uint8_t *tmp, const uint8_t *x,
                        uint32_t i, uint32_t s)
{
  uint32_t j, k;
  uint64_t ks[25];
  size_t n = var->prm->n;
  const uint32_t r = (1600 - 256 * 2) / 64; /* SHAKE256 rate */
  uint32_t n8 = n / 8;                      /* number of words */
  uint32_t h = n8 + (32 / 8);               /* static part len */
  uint32_t l = h + n8;                      /* input length */

  if (s == 0)
  { /* no-op */
    memmove(tmp, x, n);
    return;
  }

  for (k = h; k < l; k++)
  {
    ks[k] = 0;
  }
  keccak_f1600_xor_bytes(ks, x, 8 * h, n); /* start node */
  for (j = 0; j < s; j++)
  {
    if (j > 0)
    {
      memcpy(ks + h, ks, n); /* chaining */
    }
    for (k = 0; k < h; k++)
    {
      ks[k] = 0;
    }
    keccak_f1600_xor_bytes(ks, var->pk_seed, 0, n); /* PK.seed */
    adrs_set_hash_address(var, i + j);              /* address */
    keccak_f1600_xor_bytes(ks, var->adrs->u8, 8 * n8, 32);

    /* padding */
    ks[l] = 0x1F; /* shake padding */
    for (k = l + 1; k < r - 1; k++)
    {
      ks[k] = 0;
    }
    ks[r - 1] = UINT64_C(1) << 63; /* rate padding */
    for (k = r; k < 25; k++)
    {
      ks[k] = 0;
    }

    keccak_f1600(ks); /* permutation */
  }
  keccak_f1600_extract_bytes(ks, tmp, 0, n);
}

/* Combination WOTS PRF + Chain */

static void shake_wots_chain(slh_var_t *var, uint8_t *tmp, uint32_t s)
{
  /* PRF secret key */
  adrs_set_type(var, ADRS_WOTS_PRF);
  adrs_set_tree_index(var, 0);
  shake_prf(var, tmp);

  /* chain */
  adrs_set_type(var, ADRS_WOTS_HASH);
  shake_chain(var, tmp, tmp, 0, s);
}

static void shake_fors_hash(slh_var_t *var, uint8_t *tmp, uint32_t s)
{
  /* PRF secret key */
  adrs_set_type(var, ADRS_FORS_PRF);
  adrs_set_tree_height(var, 0);
  shake_prf(var, tmp);

  /* hash it again */
  if (s == 1)
  {
    adrs_set_type(var, ADRS_FORS_TREE);
    shake_f(var, tmp, tmp);
  }
}

static void shake_t(slh_var_t *var, uint8_t *h, const uint8_t *m, size_t m_sz)
{
  sha3_var_t sha3;
  size_t n = var->prm->n;

  shake256_init(&sha3);
  shake_update(&sha3, var->pk_seed, n);
  shake_update(&sha3, (const uint8_t *)var->adrs->u8, 32);
  shake_update(&sha3, m, m_sz);

  shake_out(&sha3, h, n);
}

/* H(PK.seed, ADRS, M2 ) = SHAKE256(PK.seed || ADRS || M2, 8n) */

static void shake_h(slh_var_t *var, uint8_t *h, const uint8_t *m1,
                    const uint8_t *m2)
{
  sha3_var_t sha3;
  size_t n = var->prm->n;

  shake256_init(&sha3);
  shake_update(&sha3, var->pk_seed, n);
  shake_update(&sha3, (const uint8_t *)var->adrs->u8, 32);
  shake_update(&sha3, m1, n);
  shake_update(&sha3, m2, n);

  shake_out(&sha3, h, n);
}

/* LOCO-SHAKE versions of SLH-DSA parameter sets */
const slh_param_t slh_dsa_LOCO_SHAKE_128s = {
    "SLH-DSA-SHAKE-128s", 16, 63, 7, 9, 12, 14, 4, 30,
    LOCO_SHAKE_mk_var, LOCO_SHAKE_chain, LOCO_SHAKE_wots_chain,
    LOCO_SHAKE_fors_hash, LOCO_SHAKE_h_msg, LOCO_SHAKE_prf,
    LOCO_SHAKE_prf_msg, LOCO_SHAKE_f, LOCO_SHAKE_h, LOCO_SHAKE_t
};

const slh_param_t slh_dsa_LOCO_SHAKE_128f = {
    "SLH-DSA-SHAKE-128f", 16, 66, 22, 3, 6, 33, 4, 34,
    LOCO_SHAKE_mk_var, shake_chain, shake_wots_chain,
    shake_fors_hash, LOCO_SHAKE_h_msg, LOCO_SHAKE_prf,
    LOCO_SHAKE_prf_msg, LOCO_SHAKE_f, shake_h, shake_t
};

const slh_param_t slh_dsa_LOCO_SHAKE_192s = {
    "SLH-DSA-SHAKE-192s", 24, 63, 7, 9, 14, 17, 4, 39,
    LOCO_SHAKE_mk_var, LOCO_SHAKE_chain, LOCO_SHAKE_wots_chain,
    LOCO_SHAKE_fors_hash, LOCO_SHAKE_h_msg, LOCO_SHAKE_prf,
    LOCO_SHAKE_prf_msg, LOCO_SHAKE_f, LOCO_SHAKE_h, LOCO_SHAKE_t
};

const slh_param_t slh_dsa_LOCO_SHAKE_192f = {
    "SLH-DSA-SHAKE-192f", 24, 66, 22, 3, 8, 33, 4, 42,
    LOCO_SHAKE_mk_var, LOCO_SHAKE_chain, LOCO_SHAKE_wots_chain,
    LOCO_SHAKE_fors_hash, LOCO_SHAKE_h_msg, LOCO_SHAKE_prf,
    LOCO_SHAKE_prf_msg, LOCO_SHAKE_f, LOCO_SHAKE_h, LOCO_SHAKE_t
};

const slh_param_t slh_dsa_LOCO_SHAKE_256s = {
    "SLH-DSA-SHAKE-256s", 32, 64, 8, 8, 14, 22, 4, 47,
    LOCO_SHAKE_mk_var, LOCO_SHAKE_chain, LOCO_SHAKE_wots_chain,
    LOCO_SHAKE_fors_hash, LOCO_SHAKE_h_msg, LOCO_SHAKE_prf,
    LOCO_SHAKE_prf_msg, LOCO_SHAKE_f, LOCO_SHAKE_h, LOCO_SHAKE_t
};

const slh_param_t slh_dsa_LOCO_SHAKE_256f = {
    "SLH-DSA-SHAKE-256f", 32, 68, 17, 4, 9, 35, 4, 49,
    LOCO_SHAKE_mk_var, LOCO_SHAKE_chain, LOCO_SHAKE_wots_chain,
    LOCO_SHAKE_fors_hash, LOCO_SHAKE_h_msg, LOCO_SHAKE_prf,
    LOCO_SHAKE_prf_msg, LOCO_SHAKE_f, LOCO_SHAKE_h, LOCO_SHAKE_t
};

/* Helper: seamlessly map standard slh_dsa_shake_* parameter pointers to LOCO_SHAKE equivalents */
static const slh_param_t *resolve_LOCO_SHAKE_prm(const slh_param_t *prm)
{
    if (prm == &slh_dsa_shake_128s) return &slh_dsa_LOCO_SHAKE_128s;
    if (prm == &slh_dsa_shake_128f) return &slh_dsa_LOCO_SHAKE_128f;
    if (prm == &slh_dsa_shake_192s) return &slh_dsa_LOCO_SHAKE_192s;
    if (prm == &slh_dsa_shake_192f) return &slh_dsa_LOCO_SHAKE_192f;
    if (prm == &slh_dsa_shake_256s) return &slh_dsa_LOCO_SHAKE_256s;
    if (prm == &slh_dsa_shake_256f) return &slh_dsa_LOCO_SHAKE_256f;
    return prm;
}

int slh_keygen_LOCO_SHAKE(uint8_t *sk, uint8_t *pk, const slh_param_t *prm)
{
    const slh_param_t *hw_prm = resolve_LOCO_SHAKE_prm(prm);
    if (hw_prm == NULL || hw_prm->mk_var != LOCO_SHAKE_mk_var) {
        return -1; /* Unsupported parameter set (e.g., SHA2) */
    }
    return slh_keygen(sk, pk, hw_prm);
}

size_t slh_sign_LOCO_SHAKE(uint8_t *sig, const uint8_t *m, size_t m_sz,
                           const uint8_t *ctx, size_t ctx_sz,
                           const uint8_t *sk, const uint8_t *addrnd,
                           const slh_param_t *prm)
{
    const slh_param_t *hw_prm = resolve_LOCO_SHAKE_prm(prm);
    if (hw_prm == NULL || hw_prm->mk_var != LOCO_SHAKE_mk_var) {
        return 0; /* Unsupported parameter set (e.g., SHA2) */
    }
    return slh_sign(sig, m, m_sz, ctx, ctx_sz, sk, addrnd, hw_prm);
}

int slh_verify_LOCO_SHAKE(const uint8_t *m, size_t m_sz, const uint8_t *sig,
                          size_t sig_sz, const uint8_t *ctx, size_t ctx_sz,
                          const uint8_t *pk, const slh_param_t *prm)
{
    const slh_param_t *hw_prm = resolve_LOCO_SHAKE_prm(prm);
    if (hw_prm == NULL || hw_prm->mk_var != LOCO_SHAKE_mk_var) {
        return 0; /* Unsupported parameter set (e.g., SHA2) */
    }
    return slh_verify(m, m_sz, sig, sig_sz, ctx, ctx_sz, pk, hw_prm);
}