`timescale 1ns/1ps

module tb_uart_tx_inst #(
  parameter bit PARITY_EN = 'b1,
  parameter bit PARITY_ODD= 'b1
)(
  output logic done,
  output logic fail
);
  logic tx_clk;
  logic rst_n;
  logic [7:0] tx_data;
  logic tx_valid;
  logic tx_ready;
  logic tx;
  logic [7:0] tx_testvec[256];
  int unsigned tx_testcnt;

  uart_tx #(
    .PARITY_EN(PARITY_EN),
    .PARITY_ODD(PARITY_ODD)
  ) dut (
    .tx_clk(tx_clk),
    .rst_n(rst_n),
    .tx_data(tx_data),
    .tx_valid(tx_valid),
    .tx_ready(tx_ready),
    .tx(tx)
  );

  initial begin
    for (int i = 0; i < 256; i++)
      tx_testvec[i] = 8'($unsigned(i));
    tx_testcnt = '0;
    fork
      rst_n = '0;
      @(negedge tx_clk) rst_n = '1;
    join
    fail = '0;
    tx_valid = '0;
  end

  initial begin
    tx_clk = '0;
    do #1 tx_clk = ~tx_clk;
    while (!done && !fail);
  end

  always_comb begin
    if (tx_testcnt >= 256)
      done = '1;
    else
      done = '0;
  end

  always @(posedge tx_clk or negedge rst_n) begin
    if (!rst_n) begin
      tx_data <= '0;
      tx_valid <= '0;
      tx_testcnt <= '0;
    end else begin
      if (tx_ready && !tx_valid && tx_testcnt < 256) begin
        tx_data <= tx_testvec[tx_testcnt];
        tx_valid <= '1;
        tx_testcnt <= tx_testcnt + 'd1;
      end else
        tx_valid <= '0;
    end
  end

  // Note: verilator does not support variable declaration in sequence
  // so leave this code here for now.
  //
  // sequence uart_tx_seq(logic tx, logic [7:0] tx_data);
  //   !tx
  //   ##1 (tx == tx_data[idx], idx++)[*8]
  //   ##1 (
  //     (PARITY_EN && PARITY_ODD && tx == ^tx_data ##1 tx) or
  //     (PARITY_EN && !PARITY_ODD && tx == ~^tx_data ##1 tx) or
  //     (!PARITY_EN && tx)
  //   );
  // endsequence : uart_tx_seq

  // uart_tx_correct : assert property (
  //   @(posedge tx_clk) $rose(tx_valid)
  //   |=> uart_tx_seq(tx, tx_data)
  // )
  //   else begin
  //     fail = '1;
  //     $error("FAIL: %m configuration transmits incorrectly.");
  //   end

  // Workaround for verilator
  property uart_tx_p;
    @(posedge tx_clk) $rose(tx_valid) |=>
      !tx
      // Unroll the expression is the only reliable workaround
      ##1 tx == tx_data[0]
      ##1 tx == tx_data[1]
      ##1 tx == tx_data[2]
      ##1 tx == tx_data[3]
      ##1 tx == tx_data[4]
      ##1 tx == tx_data[5]
      ##1 tx == tx_data[6]
      ##1 tx == tx_data[7]
      ##1 (
        (PARITY_EN && PARITY_ODD && tx == ^tx_data ##1 tx) or
        (PARITY_EN && !PARITY_ODD && tx == ~^tx_data ##1 tx) or
        (!PARITY_EN && tx)
      );
  endproperty

  uart_tx_correct_s : assert property (uart_tx_p)
  else begin
    fail = '1;
    $error("FAIL: %m configuration transmits incorrectly.");
  end
endmodule

