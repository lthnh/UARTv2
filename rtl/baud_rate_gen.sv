`timescale 1ns/1ps

module baud_rate_gen #(
  parameter int unsigned SYS_CLK = 27_000_000,
  parameter int unsigned BAUD_RATE = 115_200
)(
  input logic sys_clk,
  input logic rst_n,
  input logic en,
  output logic rx_clk,
  output logic tx_clk
);
  localparam int unsigned BIT_PERIOD = SYS_CLK/BAUD_RATE;
  localparam int unsigned TX_CTR_BIT_WIDTH = $clog2(BIT_PERIOD);
  localparam int unsigned RX_CTR_BIT_WIDTH = $clog2(BIT_PERIOD/2);

  logic [TX_CTR_BIT_WIDTH-1:0] tx_ctr;
  logic [RX_CTR_BIT_WIDTH-1:0] rx_ctr;

  always_ff @(posedge sys_clk or negedge rst_n) begin
    if (!rst_n) begin
      // set counter registers to 0
      tx_ctr <= '0;
      rx_ctr <= '0;
      // set both clock outputs to 0
      tx_clk <= '0;
      rx_clk <= '0;
    end else if (en) begin
      // increase counters while active
      tx_ctr <= tx_ctr + 'd1;
      rx_ctr <= rx_ctr + 'd1;
      if (tx_ctr + 'd1 > $bits(tx_ctr)'(BIT_PERIOD)) begin
        tx_ctr <= '0;
        tx_clk <= ~tx_clk;
      end
      if (rx_ctr + 'd1 > $bits(rx_ctr)'(BIT_PERIOD/2)) begin
        rx_ctr <= '0;
        rx_clk <= ~rx_clk;
      end
    end
  end
endmodule : baud_rate_gen

