library ieee;
use ieee.std_logic_1164.all;
use ieee.numeric_std.all;

library work;
use work.neorv32_package.all;

entity LOCO_SoC is
	port(
		clk: in std_logic;
		rst_n: in std_logic;
		uart_rx: in std_logic;
		uart_tx: out std_logic;
		leds: out std_logic_vector(9 downto 0)
	);
end entity LOCO_SoC;

architecture rtl of LOCO_SoC is

-- System clock is 100MHz on Nexys4 DDR
-- we used Vivado IP Catalog's Clock Wizard to generate a PLL with an 80MHz output clock to solve setup timing violations in the NEORV32 SLINK buffers
constant CLOCK_FREQUENCY: natural := 80000000;

constant IMEM_SIZE: natural := 64*1024; --instruction memory size (64 KiB)
constant DMEM_SIZE: natural := 256*1024; --data memory size (256 KiB)

signal internal_gpio_o: std_logic_vector(31 downto 0);
signal internal_cfs_out_o: std_logic_vector(255 downto 0);

-- LOCO_SHAKE MMIO from CFS --
signal LOCO_SHAKE_clear, LOCO_SHAKE_sha3_mode: std_logic;
signal LOCO_SHAKE_output_length: integer;

-- LOCO_SHAKE stream IO from SLINK --
constant zeros: std_logic_vector(23 downto 0) := (others=>'0');
signal LOCO_SHAKE_din_valid, LOCO_SHAKE_last_block, LOCO_SHAKE_serial_out_valid, LOCO_SHAKE_done: std_logic;
signal slink_rx, slink_tx: std_logic_vector(31 downto 0);
signal slink_rx_rdy, gated_sys_clk, slink_tx_rdy: std_logic;
signal LOCO_SHAKE_din, LOCO_SHAKE_serial_out: std_logic_vector(7 downto 0);

-- Clock Wizard IP component definition
component clk_wiz_0
    port (
        clk_in1  : in  std_logic;
        clk_out1 : out std_logic;
        reset    : in  std_logic;
        locked   : out std_logic
    );
end component;

signal sys_clk: std_logic;
signal pll_locked: std_logic;
signal sys_rst_n: std_logic;
signal pll_reset: std_logic;

begin

    -- Clock Wizard requires active-high reset
    pll_reset <= not rst_n;

    clk_gen_inst : clk_wiz_0
        port map (
            clk_in1  => clk,
            clk_out1 => sys_clk,
            reset    => pll_reset,
            locked   => pll_locked
        );
    sys_rst_n <= rst_n and pll_locked;

	LOCO_SHAKE_inst: entity work.LOCO_SHAKE port map(
      clk => sys_clk,
      rst_n => sys_rst_n,
	  clock_en => slink_rx_rdy, -- make sure SLINK output stream never arrives at full buffer
      clear => LOCO_SHAKE_clear,
      sha3_mode => LOCO_SHAKE_sha3_mode,
      output_length => LOCO_SHAKE_output_length,
      din => LOCO_SHAKE_din,
      din_valid => LOCO_SHAKE_din_valid,
      last_block => LOCO_SHAKE_last_block,
      serial_out => LOCO_SHAKE_serial_out,
      serial_out_valid => LOCO_SHAKE_serial_out_valid,
	  ready_to_receive_data => slink_tx_rdy, -- make sure SLINK input stream is received only at intended states in FSM
      done => LOCO_SHAKE_done
    );

	LOCO_SHAKE_clear <= internal_cfs_out_o(0);
	LOCO_SHAKE_sha3_mode <= internal_cfs_out_o(1);
	LOCO_SHAKE_output_length <= to_integer(unsigned(internal_cfs_out_o(33 downto 2)));

	neorv32_top_inst: entity work.neorv32_top
		generic map(
			CLOCK_FREQUENCY => CLOCK_FREQUENCY,
			BOOT_MODE_SELECT => 0, --use bootloader (application code is loaded later via UART)
			IMEM_EN => true,
			IMEM_SIZE => IMEM_SIZE,
			DMEM_EN => true,
			DMEM_SIZE => DMEM_SIZE,
			IO_GPIO_NUM => 8, --number of GPIO I/O pairs
			IO_CLINT_EN => true,
			IO_UART0_EN => true,
			IO_CFS_EN => true,
			IO_SLINK_EN => true,
			-- resource utilization on Nexys4 DDR allows for big SLINK buffers
			IO_SLINK_RX_FIFO => 32768, -- RX FIFO depth, has to be a power of two (max 32768)
    		IO_SLINK_TX_FIFO => 32768,  -- TX FIFO depth, has to be a power of two (max 32768)
			-- enable Hardware Performance Monitors
			RISCV_ISA_Zicntr => true,
			RISCV_ISA_Zihpm => true,
			HPM_NUM_CNTS => 3,
			HPM_CNT_WIDTH => 32
		)
		port map(
			clk_i => sys_clk,
			rstn_i => sys_rst_n,
			gpio_o => internal_gpio_o,
			uart0_txd_o => uart_tx,
			uart0_rxd_i => uart_rx,
			-- Custom Functions Subsystem IO (available if IO_CFS_EN = true) --
			cfs_in_i => (others => '0'),
			cfs_out_o => internal_cfs_out_o,
			-- Stream Link Interface (available if IO_SLINK_EN = true) --
			slink_rx_dat_i => slink_rx,  		-- RX input data
			slink_rx_val_i => LOCO_SHAKE_serial_out_valid,   -- RX valid input
			slink_rx_rdy_o => slink_rx_rdy,	           -- RX ready to receive
			slink_tx_dat_o => slink_tx,                -- TX output data
			slink_tx_val_o => LOCO_SHAKE_din_valid,    -- TX valid output
			slink_tx_lst_o => LOCO_SHAKE_last_block,   -- TX last element of stream
			slink_tx_rdy_i => slink_tx_rdy             -- TX ready to send
		);

        -- SLINK has a 32-bit interface  => truncate for compatibility with 8-bit LOCO_SHAKE
        slink_rx <= zeros & LOCO_SHAKE_serial_out;
        LOCO_SHAKE_din <= slink_tx(7 downto 0);

		leds(0) <= LOCO_SHAKE_done;
		leds(9 downto 1) <= (others => '0'); -- these LEDs can be used for debug signals

end architecture;