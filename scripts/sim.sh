#!/usr/bin/env bash
set -euo pipefail

cd "$(dirname "$0")/.."

mkdir -p build && cd build

verilator --binary --timing --assert --trace -Wall --top-module tb_baud_rate_gen \
  -j 0 ../rtl/baud_rate_gen.sv ../tb/tb_baud_rate_gen.sv
./obj_dir/Vtb_baud_rate_gen

verilator --binary --timing --assert --trace -Wall --top-module tb_uart_tx \
 -j 0 ../rtl/uart_tx.sv ../tb/tb_uart_tx_inst.sv ../tb/tb_uart_tx.sv
./obj_dir/Vtb_uart_tx
