`timescale 1ns/1ps

module uart_tx #(
  parameter bit PARITY_EN = 'b1,
  parameter bit PARITY_ODD = 'b1
)(
  input logic tx_clk,
  input logic rst_n,
  input logic [7:0] tx_data,
  input logic tx_valid,
  output logic tx_ready,
  output logic tx
);
  typedef enum {IDLE, START, SEND_BYTE, PARITY, STOP} tx_state_e;
  
  tx_state_e state;
  logic [7:0] tx_reg;
  logic [2:0] tx_cnt;

  always @(posedge tx_clk or negedge rst_n) begin
    if (!rst_n)
      state <= IDLE;
    else case (state)
      IDLE:
        if (tx_valid && tx_ready)
          state <= START;
        else
          state <= IDLE;
      START:
        state <= SEND_BYTE;
      SEND_BYTE:
        if (tx_cnt + 4'd1 >= 4'd8) begin
          if (PARITY_EN) 
            state <= PARITY;
          else
            state <= STOP;
        end
      PARITY:
        state  <= STOP;
      STOP:
        state <= IDLE;
      default:;
    endcase
  end

  always @(posedge tx_clk or negedge rst_n) begin
    if (!rst_n) begin
      tx_reg <= '0;
      tx_cnt <= '0;
    end else case (state)
      IDLE:
      if (tx_valid && tx_ready) begin
          tx_reg <= tx_data;
          tx_cnt <= '0;
      end
      START:;
      SEND_BYTE:
        tx_cnt <= tx_cnt + 1;
      PARITY:;
      STOP:;
      default:;
    endcase
  end

  always_comb begin
    case (state)
      IDLE: begin
        tx = '1;
        tx_ready = '1;
      end
      START: begin
        tx = '0;
        tx_ready = '0;
      end
      SEND_BYTE: begin
        tx = tx_reg[tx_cnt];
        tx_ready = '0;
      end
      PARITY: begin
        if (PARITY_ODD)
          tx = ^tx_reg;
        else
          tx = ~^tx_reg;
        tx_ready = '0;
      end
      STOP: begin
        tx = '1;
        tx_ready = '0;
      end
      default: begin
        tx = '1;
        tx_ready = '1;
      end
    endcase
  end
endmodule

