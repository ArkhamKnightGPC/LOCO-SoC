#include <neorv32.h>
#include <stdlib.h>
#include <stdint.h>

#include "experiments.h"

#define BAUD_RATE 19200

int main() {

  neorv32_rte_setup();
  neorv32_slink_setup(0); // setup SLINK module, no interrupts
  neorv32_uart0_setup(BAUD_RATE, 0);
  neorv32_gpio_port_set(0); neorv32_gpio_dir_set(0x000000FF);

  if (neorv32_cfs_available() == 0) {
    neorv32_uart0_printf("Error! CFS module not implemented.\n");
    return 1;
  }
  if (neorv32_slink_available() == 0) {
    neorv32_uart0_printf("ERROR! SLINK module not implemented.");
    return 1;
  }
  if ((neorv32_cpu_csr_read(CSR_MXISA) & (1 << CSR_MXISA_ZIHPM)) == 0) {
    neorv32_uart0_printf("ERROR! Zihpm CPU extension not implemented!\n");
    return 1;
  }
  if (neorv32_cpu_hpm_get_num_counters() == 0) {
    neorv32_uart0_printf("ERROR! No HPM counters implemented!\n");
    return 1;
  }

  #if defined(USE_CROSS)

  /* tests with progressively bigger I/O sizes for SHAKE128/SHAKE256 calls */
  //for(uint8_t i=1; i<=3; i++){
  //  //input and output strings have 64 bytes
  //  run_shake128_test(i, 64, 64);
  //  run_shake256_test(i, 64, 64);
  //  //input and output strings have 256 bytes (4x bigger)
  //  run_shake128_test(i, 256, 256);
  //  run_shake256_test(i, 256, 256);
  //  //input and output strings have 1024 bytes (4x bigger)
  //  run_shake128_test(i, 1024, 1024);
  //  run_shake256_test(i, 1024, 1024);
  //  //input and output strings have 4096 bytes (4x bigger)
  //  run_shake128_test(i, 4096, 4096);
  //  run_shake256_test(i, 4096, 4096);
  //}

  //neorv32_set_seed(1);
  //run_custom_hash_test();

  sk_t SK;
  pk_t PK;
  neorv32_set_seed(1);
  /* Get performance metrics for CROSS KEYGEN for the parameter set defined in the Makefile*/
  neorv32_uart0_printf("CROSS KEYGEN TEST\n");
  //run_CROSS_KEYGEN_ref_test(&SK, &PK);
  run_CROSS_KEYGEN_accelerated_test(&SK, &PK);

  /* Get performance metrics for CROSS SIGN for the parameter set defined in the Makefile*/
  neorv32_uart0_printf("CROSS SIGN TEST\n");
  CROSS_sig_t sig;
  static const char m[] = "test message";
  const uint64_t mlen = sizeof(m) - 1;
  //run_CROSS_SIGN_ref_test(&SK, m, mlen, &sig);
  run_CROSS_SIGN_accelerated_test(&SK, m, mlen, &sig);

  /* Get performance metrics for CROSS VERIFY for the parameter set defined in the Makefile*/
  neorv32_uart0_printf("CROSS VERIFY TEST\n");
  //run_CROSS_VERIFY_ref_test(&PK, m, mlen, &sig);
  run_CROSS_VERIFY_accelerated_test(&PK, m, mlen, &sig);
  #endif

  #if defined(USE_SLHDSA)

  //run_slh_param_test();

  neorv32_set_seed(1);
  neorv32_uart0_printf("SLHDSA KEYGEN TEST\n");
  //run_SLHDSA_KEYGEN_ref_test(slhdsa_sk, slhdsa_pk, &slh_dsa_shake_128f);
  run_SLHDSA_KEYGEN_accelerated_test(slhdsa_sk, slhdsa_pk, &slh_dsa_LOCO_SHAKE_128f);

  neorv32_uart0_printf("SLHDSA SIGN TEST\n");
  static const char m[] = "test message";
  const uint64_t mlen = sizeof(m) - 1;
  uint8_t entropy[32];
  memset(entropy, 0x11, sizeof(entropy));
  //run_SLHDSA_SIGN_ref_test(slhdsa_sig, m, mlen, slhdsa_sk, entropy, &slh_dsa_shake_128f);
  run_SLHDSA_SIGN_accelerated_test(slhdsa_sig, m, mlen, slhdsa_sk, entropy, &slh_dsa_LOCO_SHAKE_128f);

  neorv32_uart0_printf("SLHDSA VERIFY TEST\n");
  //run_SLHDSA_VERIFY_ref_test(m, mlen, slhdsa_sig, sigByteLen, slhdsa_pk, &slh_dsa_shake_128f);
  run_SLHDSA_VERIFY_accelerated_test(m, mlen, slhdsa_sig, sigByteLen, slhdsa_pk, &slh_dsa_LOCO_SHAKE_128f);
  #endif

  return 0;
}