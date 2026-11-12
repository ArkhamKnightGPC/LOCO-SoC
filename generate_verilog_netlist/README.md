# Generate Verilog Netlist

The goal of the scripts in this folder is to convert the VHDL sources to a single Verilog netlist in order to make the Vivado flow for Xilinx FPGAs simpler. The **nexys4_ddr.xdc** constraints file is provided for the Vivado flow.

The script provided in this folder require the [Yosys synthesis tool](https://yosyshq.net/yosys/). To setup your environment, run
```
./setupEnv.sh
```

We use GHDL to generate a Verilog synthesis netlist from the VHDL source code:

```
./gen_netlist_NEORV32_bootloader.sh
```

The resulting netlist can then be provided to Vivado for synthesis. With the bootloader, we can load and run compiled programs on the FPGA without having to generate IMEM image executables and generating new bitstreams with Vivado.
