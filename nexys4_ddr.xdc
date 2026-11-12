## -----------------------------------------------------------------------------
## Primary Clock Signal (100 MHz Onboard Oscillator)
## -----------------------------------------------------------------------------
set_property -dict { PACKAGE_PIN E3 IOSTANDARD LVCMOS33 } [get_ports { clk }];
create_clock -add -name sys_clk_pin -period 10.00 -waveform {0 5} [get_ports { clk }];

## -----------------------------------------------------------------------------
## Reset Signal (CPU RESET Push Button - Active Low)
## -----------------------------------------------------------------------------
set_property -dict { PACKAGE_PIN C12 IOSTANDARD LVCMOS33 } [get_ports { rst_n }];

## -----------------------------------------------------------------------------
## UART Interface (USB-UART Bridge)
## -----------------------------------------------------------------------------
set_property -dict { PACKAGE_PIN C4 IOSTANDARD LVCMOS33 } [get_ports { uart_rx }];
set_property -dict { PACKAGE_PIN D4 IOSTANDARD LVCMOS33 } [get_ports { uart_tx }];

## -----------------------------------------------------------------------------
## Status LEDs
## -----------------------------------------------------------------------------
set_property -dict { PACKAGE_PIN H17 IOSTANDARD LVCMOS33 } [get_ports { leds[0] }];
set_property -dict { PACKAGE_PIN K15 IOSTANDARD LVCMOS33 } [get_ports { leds[1] }];
set_property -dict { PACKAGE_PIN J13 IOSTANDARD LVCMOS33 } [get_ports { leds[2] }];
set_property -dict { PACKAGE_PIN N14 IOSTANDARD LVCMOS33 } [get_ports { leds[3] }];
set_property -dict { PACKAGE_PIN R18 IOSTANDARD LVCMOS33 } [get_ports { leds[4] }];
set_property -dict { PACKAGE_PIN V17 IOSTANDARD LVCMOS33 } [get_ports { leds[5] }];
set_property -dict { PACKAGE_PIN U17 IOSTANDARD LVCMOS33 } [get_ports { leds[6] }];
set_property -dict { PACKAGE_PIN U16 IOSTANDARD LVCMOS33 } [get_ports { leds[7] }];
set_property -dict { PACKAGE_PIN V16 IOSTANDARD LVCMOS33 } [get_ports { leds[8] }];
set_property -dict { PACKAGE_PIN T15 IOSTANDARD LVCMOS33 } [get_ports { leds[9] }];

## -----------------------------------------------------------------------------
## Asynchronous I/O False Paths (TIMING-18/TIMING-20 warnings)
## -----------------------------------------------------------------------------
set_false_path -from [get_ports { rst_n uart_rx }]
set_false_path -to [get_ports { uart_tx leds[*] }]

## -----------------------------------------------------------------------------
## Duplicate Clocking Wizard Fix (TIMING-6/TIMING-56 methodology violations)
## -----------------------------------------------------------------------------
set_clock_groups -physically_exclusive \
    -group [get_clocks clk_out1_clk_wiz_0] \
    -group [get_clocks clk_out1_clk_wiz_0_1]