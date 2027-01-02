# UART on Tang Nano 20K in SystemVerilog — Research Report

Researched 2026-07-26. Every hardware fact below is cross-checked against primary
sources (Sipeed official example, LiteX board definition, Sipeed wiki, apicula wiki).
The toolchain section was **verified by actually running commands on this machine**
(Debian 13). The SystemVerilog UART TX in §4 was synthesized with the installed
Yosys and passed a self-checking simulation.

## TL;DR

- The board has everything you need: a 27 MHz clock and an onboard BL616
  USB-to-UART bridge. No external hardware required.
- UART pins: **FPGA TX = pin 69, FPGA RX = pin 70** (LVCMOS33), clock = pin 4,
  user button = pin 88.
- Sipeed ships an official working UART example (Verilog-2001) — port it to
  SystemVerilog or use the verified SV TX module in §4.
- **Toolchain verified on hardware:** Yosys → nextpnr-himbaechel → Apicula
  **0.36** → SRAM programming. The locally built LED demo blinked, and the
  SystemVerilog UART TX sent six `0x55` bytes on `/dev/ttyUSB1` at 115200 8N1.

---

## 1. Hardware facts (verified)

| Item | Value | Source |
|---|---|---|
| FPGA | Gowin GW2AR-LV18QN88C8/I7 ("GW2A-18C" family in apicula), 20736 LUT4 | Sipeed wiki [1] |
| Clock | 27 MHz crystal, **pin 4** | official `top.cst` [2], LiteX [3] |
| USB | USB-C → BL616 debugger: JTAG **and** USB-to-UART bridge | Sipeed wiki [1] |
| FPGA `uart_tx` | **pin 69**, LVCMOS33 | official `top.cst` [2], LiteX [3] |
| FPGA `uart_rx` | **pin 70**, LVCMOS33 | official `top.cst` [2], LiteX [3] |
| User button S2 | pin 88 (official example uses it as active-high reset) | official `top.cst` [2] |
| LEDs | pins 15–20, active-low (useful for debug) | LiteX [3] |

The official constraint file (`uart/src/top.cst` in [2]):

```
IO_LOC "clk" 4;
IO_LOC "rst" 88;
IO_LOC "uart_rx" 70;
IO_LOC "uart_tx" 69;
IO_PORT "clk" IO_TYPE=LVCMOS33;
IO_PORT "rst" IO_TYPE=LVCMOS33;
IO_PORT "uart_rx" IO_TYPE=LVCMOS33;
IO_PORT "uart_tx" IO_TYPE=LVCMOS33;
```

### The serial port on your PC

The stock BL616 firmware emulates an FTDI FT2232, so the UART normally appears
as **`/dev/ttyUSB0`** (some firmware revisions expose CDC-ACM `/dev/ttyACM0` —
check both after plugging in). Confirmed on this machine: with the board
plugged in, `/dev/ttyUSB0` and `/dev/ttyUSB1` both appear (FT2232 dual
channel — one is JTAG, the other the UART, typically the second port).
Add yourself to the `dialout` group for access:
`sudo usermod -aG dialout $USER` (re-login afterwards).

Known stock-firmware quirks (Sipeed wiki FAQ [1]): if the actual baud rate is
4× the configured one, or you get continuous garbage, update the debugger
firmware. An alternative firmware, `bl616_dirtyjtag` [6], provides DirtyJTAG +
CDC-ACM UART (`/dev/ttyACM*`, flash with `openFPGALoader -c dirtyJtag`); it
installs at 0x40000 because Sipeed's eFuse secure boot blocks 0x0. Not needed
for normal use — stock firmware + `openFPGALoader -b tangnano20k` works.

## 2. UART design parameters at 27 MHz

Target: **115200 baud, 8N1** (the official example's settings).

- Bit period: `27_000_000 / 115_200 = 234.375` clocks → use **234**.
  Actual baud = 115385, error **+0.16 %** — far inside UART's ~2 % tolerance.
- TX: hold each bit (start, 8 data LSB-first, stop) for 234 clocks.
- RX: 2-flop synchronizer on the pin, detect the falling start edge, wait
  **1.5 bit periods (351 clocks)** to land in the middle of data bit 0, then
  sample every 234 clocks. Center sampling tolerates the divisor rounding.
- Higher baud rates round worse (921600 → divisor 29 → +1.0 %); 115200 is the
  safe default.

## 3. Reference implementation: Sipeed official example

Repo: `sipeed/TangNano-20K-example`, directory `uart/` [2]. Verilog-2001,
builds with Gowin EDA; prebuilt bitstreams `example_1.fs` / `example_2.fs`
included. Files:

- `uart_tx.v` — FSM `IDLE → START → SEND_BYTE → STOP`, `valid/ready` handshake,
  `CYCLE = CLK_FRE*1_000_000/UART_FRE` (CLK_FRE in MHz = 27).
- `uart_rx.v` — 2-FF sync (`rx_d0/rx_d1`), falling-edge detect, waits one full
  CYCLE in `S_START` then half a CYCLE before sampling each bit (= 1.5 periods
  to bit-0 center), `S_STOP` half cycle, `rx_data_valid` held until `ready`.
  No framing-error detection, no oversampling — simple and adequate at 115200.
- `uart_top.v` — sends `"Hello Tang Nano 20K\r\n"` once per second and echoes
  every received byte in between (loopback demo). `rst_n = !rst` (button).

Porting to SystemVerilog is mechanical: `reg`→`logic`, `always @(posedge clk)`
→`always_ff`, FSM states → `typedef enum`. Keep the structure — it is proven on
this exact board. A good pedagogical companion with testbenches is
`nandland/UART` [5] (generic Verilog, board-independent).

## 4. SystemVerilog implementation (verified on this machine)

Yosys 0.52 with `read_verilog -sv` handles `logic`, `always_ff`, `typedef enum`,
parameterized modules — everything a UART needs. (If you ever use Gowin EDA
instead: set the project language to *SystemVerilog-2017*; default is
Verilog-2001 — SUG550 [7].)

This TX module was **synthesized** (`yosys -p "read_verilog -sv ...;
synth_gowin -top top -json top.json"`) and **simulated** (§6): start, 8 data and
stop bits checked at bit centers for bytes 0x55, 0xA3, 0x00, 0xFF — PASS.

```systemverilog
// uart_tx.sv — 8N1 transmitter, valid/ready handshake
module uart_tx #(
    parameter int CLK_HZ = 27_000_000,
    parameter int BAUD   = 115_200
) (
    input  logic       clk,
    input  logic       rst_n,
    input  logic [7:0] tx_data,
    input  logic       tx_valid,
    output logic       tx_ready,
    output logic       tx_pin
);
  localparam int CYCLE = CLK_HZ / BAUD;   // 234 at 27 MHz / 115200
  typedef enum logic [1:0] {IDLE, START, DATA, STOP} state_t;
  state_t state;
  logic [15:0] cnt;
  logic [2:0]  bit_idx;
  logic [7:0]  shifter;

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      state <= IDLE; cnt <= '0; bit_idx <= '0; shifter <= '0;
      tx_pin <= 1'b1; tx_ready <= 1'b1;
    end else begin
      case (state)
        IDLE: begin
          tx_pin <= 1'b1;
          if (tx_valid) begin
            shifter <= tx_data; tx_ready <= 1'b0;
            cnt <= '0; state <= START;
          end else tx_ready <= 1'b1;
        end
        START: begin
          tx_pin <= 1'b0;
          if (cnt == CYCLE-1) begin cnt <= '0; bit_idx <= '0; state <= DATA; end
          else cnt <= cnt + 1;
        end
        DATA: begin
          tx_pin <= shifter[bit_idx];
          if (cnt == CYCLE-1) begin
            cnt <= '0;
            if (bit_idx == 7) state <= STOP;
            else bit_idx <= bit_idx + 1;
          end else cnt <= cnt + 1;
        end
        STOP: begin
          tx_pin <= 1'b1;
          if (cnt == CYCLE-1) begin cnt <= '0; tx_ready <= 1'b1; state <= IDLE; end
          else cnt <= cnt + 1;
        end
      endcase
    end
  end
endmodule
```

For the RX, port `uart_rx.v` from [2] as described in §3 (2-FF sync, edge
detect, 351-clock delay to first sample, then 234 per bit). A minimal top for
the board:

```systemverilog
module top (
    input  logic clk,      // pin 4, 27 MHz
    input  logic rst,      // pin 88, button, active-high
    input  logic uart_rx,  // pin 70
    output logic uart_tx   // pin 69
);
  // echo: rx_data/valid -> tx_data/valid, plus optional periodic message
endmodule
```

## 5. Toolchain on this machine (Debian 13) — verified status

| Tool | Installed | Status for this project |
|---|---|---|
| yosys 0.52 | apt | ✅ SV synthesis verified (`synth_gowin`) |
| nextpnr-gowin 0.7 | apt | ❌ cannot target Nano 20K (§5.1) — superseded |
| nextpnr-himbaechel 0.11.1-223 | source build → `/usr/local/bin` | ✅ P&R verified for GW2AR-LV18QN88C8/I7 |
| gowin_pack (Apicula 0.36) | isolated `uv` venv | ✅ LED and UART TX verified on hardware; apt 0.17 generated images but did not pass earlier hardware checks |
| openFPGALoader 0.13.1 | apt | ✅ board `tangnano20k` supported (ft2232 cable) |
| iverilog 13 / vvp | apt | ✅ simulation with `-g2012` verified |
| verilator 5.048 | apt | ✅ available (lint / faster sim) |
| gtkwave 3.3.121 | apt | ✅ waveforms |

### 5.1 Why apt nextpnr-gowin fails (root-caused, not guessed)

- Empirical: `nextpnr-gowin --device GW2AR-LV18QN88C8/I7 ...` →
  `ERROR: Invalid device`. Same for `GW2A-LV18QN88C8/I7` and short names.
- Source (nextpnr tag `nextpnr-0.7`, `gowin/main.cc`): the device regex only
  accepts **GW1N\*** parts; GW2A support is hardcoded to the single part
  `GW2A-LV18PG256C8/I7` — that is the Tang **Primer** 20K (PBGA256), not the
  Nano 20K (QN88).
- The chipdb *does* contain `GW2A-LV18QN88C8/I7`, but `main.cc` rejects it
  before the chipdb is consulted.
- The "pretend it's a Primer 20K" workaround fails too: P&R with the PG256
  device errors `Pin 4 not found` — different package, different pin map.
  **Do not use it.**

### 5.2 What the working flow looks like (apicula wiki [4])

```sh
# 1. Synthesize (works today with installed yosys)
yosys -p "read_verilog -sv uart_tx.sv uart_rx.sv top.sv; synth_gowin -top top -json uart.json"

# 2. Place & route — needs nextpnr-himbaechel (NOT nextpnr-gowin)
nextpnr-himbaechel --json uart.json --write uart_pnr.json \
    --device GW2AR-LV18QN88C8/I7 --vopt family=GW2A-18C --vopt cst=top.cst

# 3. Pack bitstream — use the tested Apicula 0.36 (see §5.3)
.gowin-venv/bin/gowin_pack -d GW2A-18C -o uart.fs uart_pnr.json

# 4. Flash (board plugged in via USB-C)
openFPGALoader -b tangnano20k uart.fs        # SRAM, lost on power-off
openFPGALoader -b tangnano20k -f uart.fs     # SPI flash, persistent
```

Note the himbaechel differences vs legacy: CST goes through `--vopt cst=`,
family through `--vopt family=GW2A-18C` (the **C** variant), output is
`--write`. Every top-level port must appear in the CST or P&R errors out.

### 5.3 Two ways to close the gap

**✅ Done (2026-07-26): Option B was applied** — `python3-apycula`,
`libboost-dev`, `libeigen3-dev` installed; nextpnr built from source
(0.11.1-223-gec257878) into `/usr/local/bin`. For packing, use the
hardware-tested Apicula 0.36 rather than Debian’s 0.17:

```sh
uv venv --python /usr/bin/python3 .gowin-venv
uv pip install --python .gowin-venv/bin/python apycula==0.36
```

**Option A — OSS CAD Suite (no sudo, recommended if you just want it working):**
download the linux-x64 tarball from [8], extract, `source
oss-cad-suite/environment`. It bundles `nextpnr-himbaechel` (with Gowin
support), `gowin_pack`/apycula, yosys, iverilog, verilator — the entire flow,
self-contained. ~1 GB download.

**Option B — apt + build nextpnr (matches the pera's blog flow [9], adapted to
Debian):**

```sh
sudo apt install python3-apycula libboost-dev libeigen3-dev
git clone --recursive https://github.com/YosysHQ/nextpnr
cd nextpnr && cmake -DARCH=himbaechel . && make -j$(nproc)
# produces ./nextpnr-himbaechel ; gowin_pack comes from python3-apycula
```

`cmake`, `g++`, `git`, `python3-dev` are already installed here; only the two
`-dev` libraries and apycula are missing. himbaechel reads apicula's device
pickles at runtime, which is why apycula must be installed. (The blog builds
`nextpnr-git` from AUR on Arch; Debian has no himbaechel package, hence the
source build.)

## 6. Simulation recipe (verified)

Self-checking testbench approach — drive a byte, wait for `tx_ready` to drop,
then sample `tx_pin` at the middle of the start bit and every bit period after:

```sh
iverilog -g2012 -o tb.vvp uart_tx.sv tb_uart_tx.sv && vvp tb.vvp
# PASS: 4 bytes, start/stop/data bits correct at 115200
```

The TB used here checks bytes 0x55, 0xA3, 0x00, 0xFF (covers both idle-line
levels and all-bit patterns). For a full loopback test, instantiate TX and RX
back-to-back (`tx_pin → rx_pin`) and compare received bytes against sent
bytes. Verilator alternative: `verilator --binary --timing -j 0 tb_uart_tx.sv
uart_tx.sv --top-module tb_uart_tx`. Waveforms: add `$dumpfile/$dumpvars` and
open in GTKWave.

## 7. Sources

1. Sipeed wiki, Tang Nano 20K hardware (chip, 27 MHz, BL616 USB-UART, FAQ):
   https://wiki.sipeed.com/hardware/en/tang/tang-nano-20k/nano-20k.html
2. Official example repo, `uart/` (top.cst, uart_tx.v, uart_rx.v, uart_top.v):
   https://github.com/sipeed/TangNano-20K-example/tree/main/uart
3. LiteX board definition (independent pin confirmation):
   https://github.com/litex-hub/litex-boards/blob/master/litex_boards/platforms/sipeed_tang_nano_20k.py
4. apicula wiki, Nextpnr-Himbaechel-Gowin (device/family table, commands):
   https://github.com/YosysHQ/apicula/wiki/Nextpnr%E2%80%90Himbaechel-Gowin
5. nandland UART tutorial code + testbenches:
   https://github.com/nandland/UART
6. Alternative BL616 firmware (DirtyJTAG + CDC-ACM UART):
   https://github.com/pepijndevos/bl616_dirtyjtag
7. Gowin SUG550 — GowinSynthesis user guide (SystemVerilog-2017 support):
   https://www.gowinsemi.com/en/support/download/?id=25 (SUG550)
8. OSS CAD Suite prebuilt toolchains:
   https://github.com/YosysHQ/oss-cad-suite-build
9. pera's blog, open-source FPGA flow (Tang Nano 9K, Arch/AUR):
   https://blog.peramid.es/posts/2024-10-19-fpga.html
10. nextpnr 0.7 gowin device validation (root cause of §5.1):
    https://github.com/YosysHQ/nextpnr/blob/nextpnr-0.7/gowin/main.cc

## 8. Verification log (what was actually run here)

- `yosys -p "read_verilog -sv uart_tx.sv top.sv; synth_gowin -top top -json top.json"`
  → success, 994 KB JSON (SV constructs accepted).
- `nextpnr-gowin` with 6 device/family combinations → all `Invalid device`;
  PG256 workaround → `Pin 4 not found`. Root cause read from upstream source.
- `iverilog -g2012` + `vvp` self-checking TB → **PASS** (4 bytes incl. 0x00/0xFF).
- `openFPGALoader --list-boards` → `tangnano20k` present.
- `apt-cache show python3-apycula` → 0.17, ships `/usr/bin/gowin_pack` and
  `GW2A-18C.pickle`.
- 2026-07-26 re-check — **gap closed**: apycula 0.17 + boost/eigen installed,
  nextpnr-himbaechel 0.11.1-223 built from source. Full flow re-run on the
  smoke design: yosys ✓ → P&R "Program finished normally" (max freq 228 MHz)
  → `gowin_pack -d GW2A-18C` → `top.fs` (4.6 MB, valid Gowin preamble).
  Board present: `lsusb` 0403:6010 (BL616 FTDI emulation);
  `openFPGALoader -b tangnano20k --detect` → idcode 0x81b, GW2A(R)-18(C);
  `/dev/ttyUSB0` + `/dev/ttyUSB1` exposed.
- Hardware follow-up: Sipeed’s prebuilt LED demo blinked, and its UART demo
  printed on `/dev/ttyUSB1`. Earlier local images packed with Apicula 0.17
  showed neither a blink nor UART output. Sipeed’s LED source rebuilt locally
  and packed with Apicula 0.36 blinked. A locally built SystemVerilog TX packed
  with 0.36 sent six `0x55` bytes in four seconds at 115200 8N1. Both 0.36
  images were loaded into SRAM only.
- Not verified: the 0.17 image of the exact same routed LED netlist was not
  loaded, so the precise cause is unconfirmed. UART RX, loopback, and boot
  from persistent flash were not tested with 0.36.