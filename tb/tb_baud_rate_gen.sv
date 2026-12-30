module tb_baud_rate_gen #(
  parameter int SYS_CLK = 27_000_000,
  parameter int BAUD_RATE = 115_200
);
  localparam unsigned BIT_PERIOD = SYS_CLK / BAUD_RATE;

  logic clk;
  logic rst_n;
  logic en;
  logic rx_clk;
  logic tx_clk;

  initial begin
    clk = 1'b0;
    forever #1 clk = ~clk;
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

  int unsigned rx_cnt = '0;
  int unsigned tx_cnt = '0;

  initial begin
    // disable and reset
    en = 1'b0;  
    rst_n = 1'b0;
    @(negedge clk);
    // enable
    en = 1'b1;
    rst_n = 1'b1;
  end

  always_ff @(posedge clk) begin
    if (tx_cnt + '1 <= BIT_PERIOD)
      tx_cnt <= tx_cnt + 1;
    else begin
      tx_cnt <= 0;
    end
    if (rx_cnt + '1 <= BIT_PERIOD/2)
      rx_cnt <= rx_cnt + '1;
    else
      rx_cnt <= '0;
  end

endmodule
