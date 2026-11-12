#ifndef NEORV32_CUSTOM_HELPERS_H
#define NEORV32_CUSTOM_HELPERS_H

#include <neorv32.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static inline void delay_ms(uint32_t time_ms) {
  neorv32_aux_delay_ms(neorv32_sysinfo_get_clk(), time_ms);
}

static const char hex_digits[] = "0123456789abcdef";
static inline void print_hex_bytes(const uint8_t *data, size_t len) {
    for (size_t i = 0; i < len; i++) {
        neorv32_uart0_putc(hex_digits[(data[i] >> 4) & 0x0F]);
        neorv32_uart0_putc(hex_digits[data[i] & 0x0F]);
    }
    neorv32_uart0_putc('\n');
}

static inline void reset_HPMs(){
  // for setup, stop all CPU counters
  neorv32_cpu_csr_write(CSR_MCOUNTINHIBIT, -1);
  __asm__ __volatile__("" ::: "memory");
  // setup base counters
  neorv32_cpu_csr_write(CSR_MCYCLE,   0);
  neorv32_cpu_csr_write(CSR_MINSTRET, 0);
  __asm__ __volatile__("" ::: "memory");
  // enable all CPU counters
  neorv32_cpu_csr_write(CSR_MCOUNTINHIBIT, 0);
}

static inline void print_HPMs(){
  // - HPM 0 is the machine cycle counter
  // - HPM 1 is the machine system timer
  // - HPM 2 is the machine instret counter
  neorv32_uart0_printf("active clock cycles     : %u\n", (uint32_t)neorv32_cpu_csr_read(CSR_CYCLE));
  neorv32_uart0_printf("retired instructions    : %u\n", (uint32_t)neorv32_cpu_csr_read(CSR_INSTRET));
}

#endif
