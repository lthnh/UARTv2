`timescale 1ns/1ps

module tb_uart_tx;
  logic [2:0] done;
  logic [2:0] fail;

  tb_uart_tx_inst
  #(
    .PARITY_EN('b0),
    .PARITY_ODD('b0)
  ) cfg00 (
    .done(done[0]),
    .fail(fail[0])
  );
  
  tb_uart_tx_inst
  #(
    .PARITY_EN('b1),
    .PARITY_ODD('b0)
  ) cfg10 (
    .done(done[1]),
    .fail(fail[1])
  );

  tb_uart_tx_inst
  #(
    .PARITY_EN('b1),
    .PARITY_ODD('b1)
  ) cfg11 (
    .done(done[2]),
    .fail(fail[2])
  );

  initial begin
    $dumpfile("../wf/uart_tx.vcd");
    $dumpvars(0, tb_uart_tx);

    wait (&done);
    if (|fail)
      $error("FAIL: One or more UART TX configuration failed.");
    else
      $display("PASS: All UART TX configurations passed.");
    $finish;
  end
endmodule

