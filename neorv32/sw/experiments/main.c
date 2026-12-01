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
  //uint8_t seed = 1;
  ////input and output strings have 64 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 64 bytes\n");
  //run_shake128_test(seed, 64, 64);
  //run_shake256_test(seed, 64, 64);
  ////input and output strings have 128 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 128 bytes\n");
  //run_shake128_test(seed, 128, 128);
  //run_shake256_test(seed, 128, 128);
  ////input and output strings have 256 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 256 bytes\n");
  //run_shake128_test(seed, 256, 256);
  //run_shake256_test(seed, 256, 256);
  ////input and output strings have 512 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 512 bytes\n");
  //run_shake128_test(seed, 512, 512);
  //run_shake256_test(seed, 512, 512);
  ////input and output strings have 1024 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 1024 bytes\n");
  //run_shake128_test(seed, 1024, 1024);
  //run_shake256_test(seed, 1024, 1024);
  ////input and output strings have 2048 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 2048 bytes\n");
  //run_shake128_test(seed, 2048, 2048);
  //run_shake256_test(seed, 2048, 2048);
  ////input and output strings have 4096 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 4096 bytes\n");
  //run_shake128_test(seed, 4096, 4096);
  //run_shake256_test(seed, 4096, 4096);
  ////input and output strings have 8192 bytes
  //neorv32_uart0_printf("\nI/O SIZE = 8192 bytes\n");
  //run_shake128_test(seed, 8192, 8192);
  //run_shake256_test(seed, 8192, 8192);

  neorv32_set_seed(1);
  sk_t SK;
  pk_t PK;
  neorv32_set_seed(1);

  neorv32_uart0_printf("CROSS KEYGEN TEST\n");
  //run_CROSS_KEYGEN_ref_test(&SK, &PK);
  run_CROSS_KEYGEN_accelerated_test(&SK, &PK);

  neorv32_uart0_printf("CROSS SIGN TEST\n");
  CROSS_sig_t sig;
  static const char m[] = "test message";
  const uint64_t mlen = sizeof(m) - 1;
  //run_CROSS_SIGN_ref_test(&SK, m, mlen, &sig);
  run_CROSS_SIGN_accelerated_test(&SK, m, mlen, &sig);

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