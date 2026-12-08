# LOCO-SoC Demo Artifacts

This folder contains demo artifacts for experiments conducted on the **Nexys4 DDR** FPGA board.

The LOCO-SoC bootloader bitstream is provided to program the FPGA. Once the bootloader is launched, the experiment binaries can be loaded and executed via UART using the [TeraTerm tool](https://teratermproject.github.io/index-en.html).

For each test scenario proposed, the *neorv32_exe.bin* compiled binary is provided. The goal is to make the LOCO-SoC demo short and easily replicable.

| Test scenario | description |
| --- | --- |
| SHAKE128_SHAKE256 | tests with progressively bigger I/O sizes for SHAKE128/SHAKE256 calls |
| CROSS_RSDP | CROSS keygen, sign and verify functions for a reduced CROSS RSDP parameter set |
| CROSS_RSDPG | CROSS keygen, sign and verify functions for a reduced CROSS RSDP(G) parameter set |

The firmware code compiled for each test scenario is instrumented with Hardware Performance Monitor (HPM) helper functions that extract metrics from each run. The complete *.txt* outputs with the extracted metrics are provided in the *txt_outputs/* folder.

It is important to note that GCC compilation flags have an impact on the hardware performance counters measured in the experiments, so the results shown here are linked to our Makefile configuration. Considering the use case of resource constrained embedded systems, a very logical choice is to use the **-Os** effort flag to minimize executable size. Additionally, size optimization and dead code elimination flags such as **-ffunction-sections** and **-fdata-sections** were also used. Having said that, these size optimizations do have a negative impact on performance. So results are also presented on a setup using the -O2 effort flag to optimize for speed.

Compiled binaries and txt outputs are provided for the both the **-Os** and **-O2** setups.

All tests compiled here are deterministic to allow direct comparison of outputs from the reference and LOCO-SHAKE accelerated implementations, for this reason the **randombytes** function was replaced by a deterministic [linear congruential generator](https://en.wikipedia.org/wiki/Linear_congruential_generator).
