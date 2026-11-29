#!/bin/bash

LOCO_SoC_HOME=".."
LOCO_SHA3_HOME="../LOCO-SHA3/src"
NEORV32_HOME="../neorv32/"

# VHDL in order of dependency
FILES=(
    "${LOCO_SHA3_HOME}/keccak_core/keccak_globals.vhd"
    "${LOCO_SHA3_HOME}/wrapper/sha3_globals.vhd"
    "${LOCO_SHA3_HOME}/basic_circuits/reg.vhd"
    "${LOCO_SHA3_HOME}/basic_circuits/decoupling_buffer_reg.vhd"
    "${LOCO_SHA3_HOME}/basic_circuits/mux21.vhd"
    "${LOCO_SHA3_HOME}/basic_circuits/nmux21.vhd"
    "${LOCO_SHA3_HOME}/basic_circuits/nxor.vhd"
    "${LOCO_SHA3_HOME}/basic_circuits/rising_edge_detector.vhd"
    "${LOCO_SHA3_HOME}/datapath/indexed_FF_chain.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/PISO.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/SIPO.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/input_buffer.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/output_buffer.vhd"
    "${LOCO_SHA3_HOME}/datapath/decoupling_buffer_input.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/decoupling_buffer_output_SHAKE.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/PADDING.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/input_processing_stage.vhd"
    "${LOCO_SHA3_HOME}/keccak_core/simplified_keccak_round_constants_gen.vhd"
    "${LOCO_SHA3_HOME}/keccak_core/k_state_pipeline_reg.vhd"
    "${LOCO_SHA3_HOME}/keccak_core/keccak_round_subpipelined.vhd"
    "${LOCO_SHA3_HOME}/datapath/state_to_array.vhd"
    "${LOCO_SHA3_HOME}/datapath/array_to_state.vhd"
    "${LOCO_SHA3_HOME}/datapath/round_counter_subpipelined.vhd"
    "${LOCO_SHA3_HOME}/datapath/KeccakF1600_round_subpipelined.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/VSX.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/keccak_permutation_stage.vhd"
    "${LOCO_SHA3_HOME}/datapath_SHAKE/datapath.vhd"
    "${LOCO_SHA3_HOME}/control_unit/control_unit.vhd"
    "${LOCO_SHA3_HOME}/wrapper/LOCO_SHAKE.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_package.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_sys.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_decompressor.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_frontend.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_control.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_hwtrig.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_prim.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_counters.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_regfile.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_shifter.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_muldiv.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_bitmanip.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_fpu.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_cfu.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_cond.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu_crypto.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_alu.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_lsu.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_pmp.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu_trace.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cpu.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cache.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_bus.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_dma.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_imem.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_dmem.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_xbus.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_bootrom.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cfs.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_sdi.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_gpio.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_wdt.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_clint.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_uart.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_spi.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_twi.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_twd.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_pwm.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_trng.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_neoled.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_gptmr.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_onewire.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_slink.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_tracer.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_sysinfo.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_debug_dtm.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_debug_auth.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_debug_dm.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_top.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_cache_ram.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_imem_image.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_imem_rom.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_imem_ram.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_dmem_ram.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_bootrom_image.vhd"
    "${NEORV32_HOME}/rtl/core/neorv32_bootrom_rom.vhd"
    "${LOCO_SoC_HOME}/LOCO_SoC.vhd"
)

TOP_MODULE="LOCO_SoC"
INTERMEDIATE_VHDL="synth_LOCO_SoC.vhd"
OUTPUT_VERILOG="LOCO_SoC_bootloader.v"

echo "--- Step 1: Analyzing VHDL files ---"
for file in "${FILES[@]}"; do
    ghdl -a --std=08 -fsynopsys "$file"
    if [ $? -ne 0 ]; then
        echo "Error: GHDL failed to analyze $file"
        exit 1
    fi
done

echo "--- Step 2: Synthesizing to VHDL Netlist ---"
# goal: generate a simplified VHDL file that Yosys can parse more easily
ghdl --synth --std=08 -fsynopsys ${TOP_MODULE} > ${INTERMEDIATE_VHDL}

if [ ! -s ${INTERMEDIATE_VHDL} ]; then
    echo "Error: Synthesis output is empty."
    exit 1
fi

echo "--- Step 3: Converting Netlist to Verilog via Yosys ---"
yosys -p "
    hierarchy -top ${TOP_MODULE};
    proc;
    opt;
    write_verilog -norename ${OUTPUT_VERILOG}
"

ghdl --synth --std=08 -fsynopsys --out=verilog ${TOP_MODULE} > ${OUTPUT_VERILOG}
if [ $? -eq 0 ] && [ -s ${OUTPUT_VERILOG} ]; then
    echo "Verilog netlist generated successfully!"
else
    echo "verilog netlist generation failed"
    exit 1
fi