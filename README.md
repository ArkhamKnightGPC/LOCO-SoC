# LOCO-SoC: a RISC-V System Integrating the LOCO-SHA3 Coprocessor

This repository contains a [NEORV32-based](https://github.com/stnolting/neorv32) RISC-V System-on-Chip(SoC) integrating the [LOCO-SHAKE](https://github.com/ArkhamKnightGPC/LOCO-SHA3) loosely-coupled SHA-3 coprocessor via the [NEORV32 Stream Link Interface (SLINK)](https://stnolting.github.io/neorv32/#_stream_link_interface_slink) and [memory-mapped control registers](https://stnolting.github.io/neorv32/#_custom_functions_subsystem_cfs).

LOCO-SHA3 is a dedicated digital hardware architecture for [SHA-3 hash and extendable-output functions](https://csrc.nist.gov/pubs/fips/202/final). In this repo, the LOCO-SHAKE variant of LOCO-SHA3 is used as a hardware accelerator for SHA-3 security primitives targeting post-quantum digital signature schemes:
- code-based scheme [CROSS](https://cross-crypto.com/);
- hash-based scheme [SLH-DSA](https://sphincs.org/).

> The RISC-V system built here is used **to collect runtime metrics for both reference and accelerated versions of the targeted schemes**.

![](LOCO_SoC.png)

A video demonstration for the project, displaying the experimental setup described here, is [available on Youtube]().

## Table of contents
- [Repository setup](#repository-setup)
- [Experimental setup](#experimental-setup)
- [Timing closure](#timing-closure)

## Repository setup

LOCO-SHA3 is provided as a [Git Submodule](https://git-scm.com/book/en/v2/Git-Tools-Submodules), to fetch the necessary code run
```
cd LOCO-SHA3/
git submodule init
git submodule update
```

The [xPack GNU RISC-V Embedded GCC](https://xpack-dev-tools.github.io/riscv-none-elf-gcc-xpack/) package is a prebuilt version of the RISC-V toolchain needed to cross-compile C programs. To install, run
```
xpm install @xpack-dev-tools/riscv-none-elf-gcc@15.2.0-1.1 --verbose --global
```
It is important to add the install directory to *PATH* in your system's *.bashrc* file as well.

The NEORV32 bootloader is initialized directly into the read-only internal instruction memory (**neorv32_bootrom_image.vhd**) and the application code for the LOCO-SoC experiments is then loaded via UART. To compile and generate a **neorv32_exe.bin** executable, run
```
cd neorv32/neorv32/sw/firmware
# to compile SLH-DSA experiments
make clean_all exe ALGO=SLHDSA
# to compile CROSS experiments
make clean_all exe ALGO=SLHDSA
```

**OBS:** Dynamic memory allocation for matrices and vectors can cause stack overflow exception in the NEORV32 runtime environment. For this reason the code was modified in favor of static memory allocation, so memory requirements can be verified at compile time.

## Experimental setup

The target FPGA for experiments was the [Digilent Nexys4 DDR Development Board](https://digilent.com/reference/programmable-logic/nexys-4-ddr/reference-manual).

- **Family:** Artix-7
- **Device:** xc7a100tcsg324-1
- **Tool:** Vivado 2026.1

The Nexys4 DDR board has a USB-UART bridge for experiments with the bootloader, so no additional hardware is necessary for the experiments. When programming the board, a Serial Terminal connection must be established to the local COM port to visualize the experiment's output.

A constraints file **nexys4_ddr.xdc** is provided for setup on Vivado. Scripts to generate a verilog netlist for LOCO-SoC are provided, please check the *generate_verilog_netlist* folder.

## Timing closure

Synthesis for LOCO-SoC with the Nexys4 DDR's onboard 100MHz clock results in setup violations during static timing analysis, that shows endpoints at the LOCO-SHA3 decoupling buffer entity. To work around this violation, LOCO-SoC instantiates a PLL with a lower frequency 80MHz output clock. To generate the PLL sources, use the **Vivado IP Catalog's Clocking Wizard**.

