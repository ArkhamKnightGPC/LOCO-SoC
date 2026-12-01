# LOCO-SoC Demo Artifacts

This folder contains demo artifacts for experiments conducted on the **Nexys4 DDR** FPGA board.

The LOCO-SoC bootloader bitstream is provided to program the FPGA. Once the bootloader is launched, the experiment binaries can be loaded and executed via UART using the [TeraTerm tool](https://teratermproject.github.io/index-en.html).

For each test scenario proposed, the *neorv32_exe.bin* compiled binary is provided. The goal is to make the LOCO-SoC demo short and easily replicable.

| Test scenario | description |
| --- | --- |
| SHAKE128_SHAKE256 | tests with progressively bigger I/O sizes for SHAKE128/SHAKE256 calls |
| CROSS_RSDP | CROSS keygen, sign and verify functions for a reduced *RSDP category 1 CROSS-fast* parameter set |
| CROSS_RSDPG | CROSS keygen, sign and verify functions for a reduced *RSDP(G) category 1 CROSS-fast* parameter set |

The firmware code compiled for each test scenario is instrumented with Hardware Performance Monitor (HPM) helper functions that extract metrics from each run. The complete *.txt* outputs with the extracted metrics are provided in the *txt_outputs/* folder.

All tests compiled here are deterministic to allow direct comparison of outputs from the reference and LOCO-SHAKE accelerated implementations, for this reason the **randombytes** function was replaced by a deterministic [linear congruential generator](https://en.wikipedia.org/wiki/Linear_congruential_generator).
