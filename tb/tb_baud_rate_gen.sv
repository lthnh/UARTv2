`timescale 1ns/1ps

module tb_baud_rate_gen #(
  parameter int unsigned SYS_CLK = 27_000_000,
  parameter int unsigned BAUD_RATE = 115_200
);
  localparam int unsigned BIT_PERIOD = SYS_CLK / BAUD_RATE;

  logic clk;
  logic rst_n;
  logic en;
  logic rx_clk;
  logic tx_clk;
  logic rx_clk_expect;
  logic tx_clk_expect;
  int unsigned rx_cnt;
  int unsigned tx_cnt;

  initial begin
    $dumpfile("../wf/baud_rate_gen.vcd");
    $dumpvars(0, tb_baud_rate_gen);
  end

  initial begin
    clk = 1'b0;
    forever #1 clk = ~clk;
  end
  
  initial begin
    repeat (BIT_PERIOD+2) @(posedge clk);
    $finish;
  end

  baud_rate_gen #(
    .SYS_CLK(SYS_CLK),
    .BAUD_RATE(BAUD_RATE)
  ) dut (
    .sys_clk(clk),
    .rst_n(rst_n),
    .en(en),
    .rx_clk(rx_clk),
    .tx_clk(tx_clk)
  );

  initial begin
    // disable and reset
    en = 1'b0;
    rst_n = 1'b0;
    @(negedge clk);
    // enable
    en = 1'b1;
    rst_n = 1'b1;
  end

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      rx_clk_expect <= 0;
      tx_clk_expect <= 0;
      rx_cnt <= 0;
      tx_cnt <= 0;
    end else
      if (en) begin
        if (tx_cnt + 1 <= BIT_PERIOD)
          tx_cnt <= tx_cnt + 1;
        else begin
          tx_cnt <= 0;
          tx_clk_expect <= ~tx_clk_expect;
          tx_clk_correct_a : assert (tx_clk == tx_clk_expect)
            $display("PASS: TX clock is correct.");
          else
            $error("FAIL: TX clock is incorrect. DUT = %b, expected = %b.", tx_clk, tx_clk_expect);
        end
        if (rx_cnt + 1 <= BIT_PERIOD/2)
          rx_cnt <= rx_cnt + 1;
        else begin
          rx_cnt <= 0;
          rx_clk_expect <= ~rx_clk_expect;
          rx_clk_correct_a : assert (rx_clk == rx_clk_expect)
            $display("PASS: RX clock is correct.");
          else
            $error("FAIL: RX clock is incorrect. DUT = %b, expected = %b.", rx_clk, rx_clk_expect);
        end
      end
  end
endmodule

