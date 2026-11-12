# LOCO-SoC Demo Artifacts

This folder contains demo artifacts for experiments conducted on the **Nexys4 DDR** FPGA board.

The LOCO-SoC bootloader bitstream is provided to program the FPGA. Once the bootloader is launched, the experiment binaries can be loaded and executed via UART using the [TeraTerm tool](https://teratermproject.github.io/index-en.html).

![](../images/TeraTerm_SendingBinary.PNG)

For each test scenario proposed, the *neorv32_exe.bin* compiled binary is provided. The goal is to make the LOCO-SoC demo short and easily reproductible.

| Test scenario | description |
| --- | --- |
| SHAKE128_SHAKE256 | tests with progressively bigger I/O sizes for SHAKE128/SHAKE256 calls |
| CROSS_RSDP_CAT1_SPEED | CROSS keygen, sign and verify functions for the RSDP_CAT1_SPEED parameter set |
| CROSS_RSDPG_CAT1_SPEED | CROSS keygen, sign and verify functions for the RSDPG_CAT1_SPEED parameter set |

The firmware code compiled for each test scenario is instrumented with Hardware Performance Monitor (HPM) helper functions that extract metrics from each run. All tests compiled here are deterministic to allow comparison of the reference and LOCO-SHAKE accelerated implementations, for this reason the **randombytes** function was replaced by a deterministic stub.

The **SHAKE128_SHAKE256** tests are important to check correctness of the LOCO-SHAKE driver outside of the CROSS implementation and they also show the impact of the input/output string sizes on the LOCO-SHAKE accelerated code's performance.