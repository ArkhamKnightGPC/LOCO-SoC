#include "experiments.h"

#if defined(USE_CROSS)
// 128 bits of input/output = 16 bytes
#define MAX_inputByteLen 4100
uint8_t input[MAX_inputByteLen];
#define MAX_outputByteLen 4100
uint8_t output[MAX_outputByteLen];

void run_shake128_test(uint8_t seed, size_t inputByteLen, size_t outputByteLen){
  neorv32_set_seed(seed);
  neorv32_randombytes(input, inputByteLen);

  neorv32_uart0_printf("SHAKE128 TEST\n");

  neorv32_uart0_printf("\nREFERENCE\n");
  shake128incctx ctx128;
  reset_HPMs();
  shake128_inc_init(&ctx128);
  shake128_inc_absorb(&ctx128, input, inputByteLen);
  shake128_inc_finalize(&ctx128);
  shake128_inc_squeeze(output, outputByteLen, &ctx128);
  print_HPMs();
  print_hex_bytes(output, outputByteLen);

  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  init_LOCO_SHAKE(0, outputByteLen);
  absorb_LOCO_SHAKE_inc(input, inputByteLen, false);
  //1111 domain separation for SHAKE128 and SHAKE256 + 0001 to start 10*1 padding
  const uint8_t final_byte = 0x1f;
  absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
  squeeze_LOCO_SHAKE_inc(output, outputByteLen);
  print_HPMs();
  print_hex_bytes(output, outputByteLen);
}

void run_shake256_test(uint8_t seed, size_t inputByteLen, size_t outputByteLen){
  neorv32_set_seed(seed);
  neorv32_randombytes(input, inputByteLen);

  neorv32_uart0_printf("SHAKE256 TEST\n");

  neorv32_uart0_printf("\nREFERENCE\n");
  shake256incctx ctx256;
  reset_HPMs();
  shake256_inc_init(&ctx256);
  shake256_inc_absorb(&ctx256, input, inputByteLen);
  shake256_inc_finalize(&ctx256);
  shake256_inc_squeeze(output, outputByteLen, &ctx256);
  print_HPMs();
  print_hex_bytes(output, outputByteLen);

  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  init_LOCO_SHAKE(1, outputByteLen);
  absorb_LOCO_SHAKE_inc(input, inputByteLen, false);
  //1111 domain separation for SHAKE128 and SHAKE256 + 0001 to start 10*1 padding
  const uint8_t final_byte = 0x1f;
  absorb_LOCO_SHAKE_inc(&final_byte, 1, true);
  squeeze_LOCO_SHAKE_inc(output, outputByteLen);
  print_HPMs();
  print_hex_bytes(output, outputByteLen);
}

void run_custom_hash_test(){
  neorv32_uart0_printf("\nREFERENCE\n");
  for(uint16_t i = 0; i<100; i++){
    uint8_t csprng_input[SEED_LENGTH_BYTES+SALT_LENGTH_BYTES];
    neorv32_randombytes(csprng_input, SEED_LENGTH_BYTES+SALT_LENGTH_BYTES);
    uint16_t domain_sep_csprng = CSPRNG_DOMAIN_SEP_CONST+i+(2*T-1);
    CSPRNG_STATE_T csprng_state;
    csprng_initialize(&csprng_state, csprng_input, SEED_LENGTH_BYTES+SALT_LENGTH_BYTES, domain_sep_csprng);
    csprng_randombytes(cmt_0_i_input, DENSELY_PACKED_FP_SYN_SIZE + DENSELY_PACKED_FZ_VEC_SIZE + SALT_LENGTH_BYTES, &csprng_state);
    neorv32_uart0_printf("\nCSPRNG\n");
    print_hex_bytes(cmt_0_i_input, DENSELY_PACKED_FP_SYN_SIZE + DENSELY_PACKED_FZ_VEC_SIZE + SALT_LENGTH_BYTES);

    uint16_t domain_sep_hash = HASH_DOMAIN_SEP_CONST+i+(2*T-1);
    hash(cmt_0[i], cmt_0_i_input, sizeof(cmt_0_i_input), domain_sep_hash);
    neorv32_uart0_printf("\nHASH\n");
    print_hex_bytes(cmt_0[i], HASH_DIGEST_LENGTH);
  }
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  for(uint16_t i = 0; i<100; i++){
    uint8_t csprng_input[SEED_LENGTH_BYTES+SALT_LENGTH_BYTES];
    neorv32_randombytes(csprng_input, SEED_LENGTH_BYTES+SALT_LENGTH_BYTES);
    uint16_t domain_sep_csprng = CSPRNG_DOMAIN_SEP_CONST+i+(2*T-1);
    totalSqueezeByteLen = DENSELY_PACKED_FP_SYN_SIZE + DENSELY_PACKED_FZ_VEC_SIZE + SALT_LENGTH_BYTES;
    csprng_initialize_LOCO_SHAKE(csprng_input, SEED_LENGTH_BYTES+SALT_LENGTH_BYTES, totalSqueezeByteLen, domain_sep_csprng);
    csprng_randombytes_LOCO_SHAKE(cmt_0_i_input, totalSqueezeByteLen);
    neorv32_uart0_printf("\nCSPRNG\n");
    print_hex_bytes(cmt_0_i_input, DENSELY_PACKED_FP_SYN_SIZE + DENSELY_PACKED_FZ_VEC_SIZE + SALT_LENGTH_BYTES);

    uint16_t domain_sep_hash = HASH_DOMAIN_SEP_CONST+i+(2*T-1);
    hash_LOCO_SHAKE(cmt_0[i], cmt_0_i_input, sizeof(cmt_0_i_input), domain_sep_hash);
    neorv32_uart0_printf("\nHASH\n");
    print_hex_bytes(cmt_0[i], HASH_DIGEST_LENGTH);
  }
}

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

#define MAX_PRINT_BYTES 16

void run_CROSS_KEYGEN_ref_test(
  sk_t* SK,
  pk_t* PK
){
  neorv32_uart0_printf("\nREFERENCE\n");
  reset_HPMs();
  CROSS_keygen(SK, PK);
  print_HPMs();

  neorv32_uart0_printf("\nSK: ");
  const uint8_t *raw_bytes_sk = (const uint8_t *)SK;
  print_hex_bytes(raw_bytes_sk, sizeof(sk_t));

  neorv32_uart0_printf("\nPK: ");
  const uint8_t *raw_bytes_pk = (const uint8_t *)PK;
  print_hex_bytes(raw_bytes_pk, sizeof(pk_t));

  neorv32_uart0_printf("\n");
}

void run_CROSS_KEYGEN_accelerated_test(
  sk_t* SK,
  pk_t* PK
){
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  CROSS_keygen_LOCO_SHAKE(SK, PK);
  print_HPMs();

  neorv32_uart0_printf("\nSK: ");
  const uint8_t *raw_bytes_sk = (const uint8_t *)SK;
  print_hex_bytes(raw_bytes_sk, sizeof(sk_t));

  neorv32_uart0_printf("\nPK: ");
  const uint8_t *raw_bytes_pk = (const uint8_t *)PK;
  print_hex_bytes(raw_bytes_pk, sizeof(pk_t));

  neorv32_uart0_printf("\n");
}

void run_CROSS_SIGN_ref_test(
  const sk_t *SK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
){
  neorv32_uart0_printf("\nREFERENCE\n");
  reset_HPMs();
  CROSS_sign(SK, m, mlen, sig);
  print_HPMs();

  neorv32_uart0_printf("\nsig: ");
  const uint8_t *raw_bytes_sig = (const uint8_t *)sig;
  print_hex_bytes(raw_bytes_sig, sizeof(CROSS_sig_t));
  neorv32_uart0_printf("\n");
}

void run_CROSS_SIGN_accelerated_test(
  const sk_t *SK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
){
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  CROSS_sign_LOCO_SHAKE(SK, m, mlen, sig);
  print_HPMs();

  neorv32_uart0_printf("\nsig: ");
  const uint8_t *raw_bytes_sig = (const uint8_t *)sig;
  print_hex_bytes(raw_bytes_sig, sizeof(CROSS_sig_t));
  neorv32_uart0_printf("\n");
}

void run_CROSS_VERIFY_ref_test(
  pk_t *PK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
){
  neorv32_uart0_printf("\nREFERENCE\n");
  reset_HPMs();
  uint8_t verify = CROSS_verify(PK, m, mlen, sig);
  print_HPMs();

  neorv32_uart0_printf("\nverify: ");
  print_hex_bytes(&verify, sizeof(verify));
  neorv32_uart0_printf("\n");
}

void run_CROSS_VERIFY_accelerated_test(
  pk_t *PK,
  const char *const m,
  const uint64_t mlen,
  CROSS_sig_t *sig
){
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  uint8_t verify = CROSS_verify_LOCO_SHAKE(PK, m, mlen, sig);
  print_HPMs();

  neorv32_uart0_printf("\nverify: ");
  print_hex_bytes(&verify, sizeof(verify));
  neorv32_uart0_printf("\n");
}
#endif

#if defined(USE_SLHDSA)

// same as the custom hash test we did for CROSS. let's check the new LOCO-SHAKE versions of functions work!
void run_slh_param_test(){
  const slh_param_t *ref = &slh_dsa_shake_128f;
  const slh_param_t *hw  = &slh_dsa_LOCO_SHAKE_128f;

  size_t n = ref->n;
  size_t m_len = ref->m;

  slh_var_t var_ref, var_hw;
  uint8_t out_ref[SLH_MAX_M] = {0};
  uint8_t out_hw[SLH_MAX_M]  = {0};

  /* Simple constant inputs */
  uint8_t sk[4 * SLH_MAX_N];
  uint8_t in1[SLH_MAX_N], in2[SLH_MAX_N], r[SLH_MAX_N];
  uint8_t msg[32], ctx[4];

  memset(sk,  0x11, sizeof(sk));
  memset(in1, 0x22, sizeof(in1));
  memset(in2, 0x33, sizeof(in2));
  memset(r,   0x44, sizeof(r));
  memset(msg, 0x55, sizeof(msg));
  memset(ctx, 0x66, sizeof(ctx));

  ref->mk_var(&var_ref, NULL, sk, ref);
  hw->mk_var(&var_hw,   NULL, sk, hw);
  neorv32_uart0_printf("\nMK_VAR\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(var_ref.pk_seed, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(var_hw.pk_seed, n);
  neorv32_uart0_printf("\n");

  adrs_zero(&var_ref);
  adrs_set_layer_address(&var_ref, 1);
  adrs_set_tree_address(&var_ref, 42);

  adrs_zero(&var_hw);
  adrs_set_layer_address(&var_hw, 1);
  adrs_set_tree_address(&var_hw, 42);

  ref->h_f(&var_ref, out_ref, in1);
  hw->h_f(&var_hw,   out_hw,  in1);
  neorv32_uart0_printf("\nH_F\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->h_h(&var_ref, out_ref, in1, in2);
  hw->h_h(&var_hw,   out_hw,  in1, in2);
  neorv32_uart0_printf("\nH_H\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->h_t(&var_ref, out_ref, msg, sizeof(msg));
  hw->h_t(&var_hw,   out_hw,  msg, sizeof(msg));
  neorv32_uart0_printf("\nH_T\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->prf(&var_ref, out_ref);
  hw->prf(&var_hw,   out_hw);
  neorv32_uart0_printf("\nPRF\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->prf_msg(&var_ref, out_ref, r, msg, sizeof(msg), ctx, sizeof(ctx));
  hw->prf_msg(&var_hw,   out_hw,  r, msg, sizeof(msg), ctx, sizeof(ctx));
  neorv32_uart0_printf("\nPRF_MSG\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->h_msg(&var_ref, out_ref, r, msg, sizeof(msg), ctx, sizeof(ctx));
  hw->h_msg(&var_hw,   out_hw,  r, msg, sizeof(msg), ctx, sizeof(ctx));
  neorv32_uart0_printf("\nH_MSG\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, m_len);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, m_len);
  neorv32_uart0_printf("\n");

  ref->chain(&var_ref, out_ref, in1, 0, 4);
  hw->chain(&var_hw,   out_hw,  in1, 0, 4);
  neorv32_uart0_printf("\nCHAIN\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->wots_chain(&var_ref, out_ref, 4);
  hw->wots_chain(&var_hw,   out_hw,  4);
  neorv32_uart0_printf("\nWOTS_CHAIN\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");

  ref->fors_hash(&var_ref, out_ref, 1);
  hw->fors_hash(&var_hw,   out_hw,  1);
  neorv32_uart0_printf("\nFORS_HASH\n");
  neorv32_uart0_printf("REF: ");
  print_hex_bytes(out_ref, n);
  neorv32_uart0_printf("\n");
  neorv32_uart0_printf("ACC: ");
  print_hex_bytes(out_hw, n);
  neorv32_uart0_printf("\n");
}

void run_SLHDSA_KEYGEN_ref_test(
  uint8_t *sk,
  uint8_t *pk,
  const slh_param_t *prm
){
  neorv32_uart0_printf("\nREFERENCE\n");
  reset_HPMs();
  slh_keygen(sk, pk, prm);
  print_HPMs();

  neorv32_uart0_printf("\nSK: ");;
  print_hex_bytes(sk, skByteLen);

  neorv32_uart0_printf("\nPK: ");
  print_hex_bytes(pk, pkByteLen);

  neorv32_uart0_printf("\n");
}

void run_SLHDSA_KEYGEN_accelerated_test(
  uint8_t *sk,
  uint8_t *pk,
  const slh_param_t *prm
){
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  slh_keygen_LOCO_SHAKE(sk, pk, prm);
  print_HPMs();

  neorv32_uart0_printf("\nSK: ");;
  print_hex_bytes(sk, skByteLen);

  neorv32_uart0_printf("\nPK: ");
  print_hex_bytes(pk, pkByteLen);

  neorv32_uart0_printf("\n");
}

void run_SLHDSA_SIGN_ref_test(
  uint8_t *sig,
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sk,
  const uint8_t *addrnd,
  const slh_param_t *prm
){
  neorv32_uart0_printf("\nREFERENCE\n");
  reset_HPMs();
  slh_sign(sig, m, m_sz, NULL, 0, sk, addrnd, prm);
  print_HPMs();

  neorv32_uart0_printf("\nsig: ");
  print_hex_bytes(sig, sigByteLen);
  neorv32_uart0_printf("\n");
}

void run_SLHDSA_SIGN_accelerated_test(
  uint8_t *sig,
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sk,
  const uint8_t *addrnd,
  const slh_param_t *prm
){
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  slh_sign_LOCO_SHAKE(sig, m, m_sz, NULL, 0, sk, addrnd, prm);
  print_HPMs();

  neorv32_uart0_printf("\nsig: ");
  print_hex_bytes(sig, sigByteLen);
  neorv32_uart0_printf("\n");
}

void run_SLHDSA_VERIFY_ref_test(
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sig,
  size_t sig_sz,
  const uint8_t *pk,
  const slh_param_t *prm
){
  neorv32_uart0_printf("\nREFERENCE\n");
  reset_HPMs();
  uint8_t verify = slh_verify(m, m_sz, sig, sig_sz, NULL, 0, pk, prm);
  print_HPMs();

  neorv32_uart0_printf("\nverify: ");
  print_hex_bytes(&verify, sizeof(verify));
  neorv32_uart0_printf("\n");
}

void run_SLHDSA_VERIFY_accelerated_test(
  const uint8_t *m,
  size_t m_sz,
  const uint8_t *sig,
  size_t sig_sz,
  const uint8_t *pk,
  const slh_param_t *prm
){
  neorv32_uart0_printf("\nACCELERATED WITH LOCO-SHAKE\n");
  reset_HPMs();
  uint8_t verify = slh_verify_LOCO_SHAKE(m, m_sz, sig, sig_sz, NULL, 0, pk, prm);
  print_HPMs();

  neorv32_uart0_printf("\nverify: ");
  print_hex_bytes(&verify, sizeof(verify));
  neorv32_uart0_printf("\n");
}
#endif
