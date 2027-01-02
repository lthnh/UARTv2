# T2 research: concrete public examples of good SystemVerilog directed testbenches

Date: 2027-01-02
Brief: `outputs/.plans/sv-directed-testbench-examples-T2.md` (researcher T2 — concrete public code examples)
Method: shallow/partial `git clone` of 20+ candidate repositories into `/tmp/t2` and `/tmp/t2p`, locally inspected line by line (`grep`/`sed`), plus HTTP status checks for every cited URL (`curl -sSL -o /dev/null -w '%{http_code}'`, all **200 OK** on 2027-01-02). GitHub star counts read from the repository HTML pages on 2027-01-02. Web search was used for discovery only; several responses were truncated by tool output limits, so no claim rests on a search snippet. **None of the testbenches was simulated** — all findings are from source reading (see Coverage Status).

---

## 1. Exact search queries used

### 1.1 Web search (`web_search` tool; providers openai/exa)
The following queries were executed. Those marked *truncated* returned output that was cut by the tool's output limit; only the listed discovery signal survived, and no finding relies on them.

1. `SystemVerilog directed testbench example self-checking github UART` — truncated (returned 1 URL: `https://github.com/ArwaKantoush/UART_Transceiver_Systemverilog`)
2. `best open source SystemVerilog testbench examples directed test` — truncated
3. `SystemVerilog testbench tasks clocking block example repository` — truncated
4. `ZipCPU testbench SystemVerilog directed self-checking` — truncated
5. `Alex Forencich verilog-uart testbench uart_tb` — truncated (returned `pulp-platform/axi` README URL)
6. `pulp-platform axi_tb.sv testbench` — truncated
7. `self-checking SystemVerilog testbench github UART directed` — truncated (returned `ArwaKantoush/UART_Transceiver_Systemverilog`)
8. `verilogpro SystemVerilog testbench clocking block example` — returned Doulos clocking tutorial, VerilogPro FIFO article (no testbench), and a third-party `book_systemverilog_for_verification.pdf` hosted on vlsiworlds.com (not used)
9. `UART SystemVerilog testbench self-checking example tutorial` — returned low-star UART repos + toptechtutoring page
10. `SystemVerilog for Verification Spear companion code download` — truncated
11. `Cliff Cummings SNUG paper testbench systemverilog code example pdf` — truncated
12. `Sutherland HDL SystemVerilog testbench papers` — returned 3 Sutherland PDF URLs
13. `SystemVerilog for Verification Spear companion code github` — returned only 0–4 star third-party exercise repos (no official companion repo)

### 1.2 GitHub REST repository search (`https://api.github.com/search/repositories?q=...&sort=stars&order=desc&per_page=5-8`)
1. `systemverilog+testbench+uart`
2. `uart+verification+systemverilog`
3. `systemverilog+testbench+self-checking`
4. `org:pulp-platform+uart`
5. `org:lowRISC+uart`
6. `systemverilog+directed+testbench`
7. `uart+tb.sv`
8. `systemverilog+for+verification`
9. `fpga+prototyping+systemverilog+examples`
10. `systemverilog+testbench+examples`
11. `verilog+systemverilog+gotchas`
12. `org:chipsalliance+sweRV` — rate-limited (10 searches/min), no result

### 1.3 Other discovery endpoints
- Sourcegraph public stream API: `context:global file:uart.*tb.*\.sv $fatal` (endpoint worked; not used for conclusions)
- DuckDuckGo HTML: `SystemVerilog directed testbench self-checking UART github` (returned a challenge page; no results)

### 1.4 Direct repository inspection (shallow `git clone --depth 1`, or `--filter=blob:none --no-checkout` for large repos)
`alexforencich/verilog-uart`, `alexforencich/verilog-axi`, `ZipCPU/wbuart32`, `ZipCPU/zipcpu`, `YosysHQ/picorv32`, `pulp-platform/axi`, `pulp-platform/common_cells`, `pulp-platform/register_interface`, `pulp-platform/apb_uart`, `pulp-platform/apb_uart_sv`, `pulp-platform/fpnew`, `openhwgroup/cva6`, `chipsalliance/Cores-VeeR-EL2`, `lowRISC/ibex`, `lowRISC/uart-16550`, `wren6991/Hazard3`, `svunit/svunit`, `freecores/uart16550`, `steveicarus/ivtest`, `verilator/verilator`, `shravanasangi/uart-tx-rx-systemverilog`.

Plus directory-tree listing (`git ls-tree -r HEAD --name-only`) and targeted `grep`/`sed` on testbench directories of those repos.

---

## 2. Ranked shortlist (10 examples)

"Style" column summarises SV constructs actually observed in the file. "Access" = HTTP status on 2027-01-02 for the pinned URL in Sections 8/10.

| Rank | Repo (stars) → example file | License | Access | Style (observed) | Verdict |
|---|---|---|---|---|---|
| 1 | `pulp-platform/axi` (1787) → `test/tb_axi_lite_mailbox.sv` [1] | Solderpad 0.51 [1] | 200 OK, cloned/read | module; `AXI_LITE`/`AXI_LITE_DV` interfaces with modports; class driver from `axi_test`; linear directed steps; `assert ... else` + failure counters; `$fatal(1)` at end; no timeout; no plusargs | **Best full "directed verification testbench" exemplar**: self-described test plan, error injection, reusable driver/interface, fail tally |
| 2 | `pulp-platform/common_cells` (832) → `test/cc_cdc_2phase_tb.sv` [4] | Solderpad 0.51 (repo `LICENSE`) | 200 OK, cloned/read | module; tasks; queue scoreboard; `$isunknown` protocol checks; per-wait timeouts; seeded random ready; `$fatal(1)` summary; no interfaces/clocking blocks/SVA | **Best self-checking mechanics**: scoreboard + timeouts + deterministic seed + X-checks + pass summary |
| 3 | `openhwgroup/cva6` (3273) → `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv` [5] | Apache-2.0 WITH SHL-2.0 (SPDX line 1) | 200 OK, partial clone read | module; `function automatic` config; task-per-check; `$fatal(1, "%s: expected ... got ...")`; PASS `$display`; `$finish` | **Best small unit-level directed TB**: readable check matrix, descriptive expected/got failures |
| 4 | `svunit/svunit` (228) → `examples/modules/apb_slave/apb_slave_unit_test.sv` [7] | Apache-2.0 (`LICENSE.txt`) | 200 OK, cloned/read | module; SVUnit `SVTEST` macros; `setup`/`teardown`; bus driver tasks `write`/`read`; `FAIL_IF`; negative test | **Best unit-test organisation**: named tests, isolated per-test setup, one negative protocol test |
| 5 | `pulp-platform/register_interface` (149) → `src/test/tb_simple_registers.sv` [6] | Solderpad 0.51 (header) | 200 OK, cloned/read | module; `REG_BUS` interface; `clk_rst_gen`; class driver `reg_test::reg_driver`; `$error` checks; `$stop()` | **Smallest register-map pattern**; useful CSR skeleton but weak failure semantics (no `$fatal`) |
| 6 | `chipsalliance/Cores-VeeR-EL2` (359) → `testbench/tb_top.sv` [8] (+ `tb_top_if.sv` [9]) | Apache-2.0 | 200 OK, partial clone read | 5676-line module; `MAX_CYCLES` watchdog; `$value$plusargs`; console "mailbox" monitor; 12 `assert property` with `else $fatal(1, "[SVA] ...")`; `trace_monitor_if` interface | **Best large-scale directed-program harness**; too monolithic to copy wholesale |
| 7 | `shravanasangi/uart-tx-rx-systemverilog` (1) → `tb_uart_tx.sv` [10] | **none found** (no LICENSE file) | 200 OK, cloned/read | module; independent monitor; queue scoreboard; bit-boundary checker; directed + walking + 20 random frames; timeout `$fatal(1, ...)` | **Only UART-specific self-checking SV TB found**; good pattern reference, low-trust/unlicensed, Vivado-oriented |
| 8 | `lowRISC/uart-16550` (0 stars; lowRISC) → UVM env: `uart16550_smoke_test.sv` [11], `uart16550_main_vseq.sv` [12], `tb.sv` [13] | Apache-2.0 | 200 OK, cloned/read | UVM classes; `directed_c` constraint pins exact bytes; `csr_wr`/`csr_rd`/`poll_lsr` tasks; `uvm_fatal` timeouts; interfaces `clk_rst_if`/`tl_if`/`uart_if`; `ASSERT` macros | **Best UART-relevant reputable reference**, but UVM (not simple SV directed TB); README says IP is incomplete/not well verified [15] |
| 9 | `verilator/verilator` (4238) → `test_regress/t/t_program.v` [21] | CC0-1.0 (per file header) | 200 OK, partial clone read | 12-line `program ... endprogram` with `$write`/`$finish` | Only shows the `program` construct in a real test suite; **not** a testbench exemplar |
| 10 | `freecores/uart16550` (45) → `bench/verilog/uart_testbench.v` [22] | LGPL-2.1-or-later per file header (lines 25–27) [22] | 200 OK, cloned/read | 1363-line **Verilog (not SV)** TB; Wishbone master model; UART device model; `BENCH_ERROR` macro + `error_detected` event | Historical UART TB; **not SystemVerilog**, last commit 2004-11-22 |

---

## 3. In-depth analyses — top 6

### 3.1 Rank 1 — `pulp-platform/axi` → `test/tb_axi_lite_mailbox.sv` [1]

- Repo: <https://github.com/pulp-platform/axi> (commit `5210dd4`, last commit 2026-12-04; license: Solderpad Hardware License v0.51, `LICENSE`).
- File: `test/tb_axi_lite_mailbox.sv` (463 lines). Pinned URL in Section 9.
- Dependencies used: `AXI_LITE` and `AXI_LITE_DV` interfaces and `` `AXI_LITE_ASSIGN `` macro from `src/axi_intf.sv` [2]; class driver `axi_lite_driver` / `axi_lite_rand_master` from `src/axi_test.sv` [3].

**Style (observed)**
- `module tb_axi_lite_mailbox;` (not `program`), no clocking blocks. SV interfaces:
  ```systemverilog
  AXI_LITE #(
    .AXI_ADDR_WIDTH ( AxiAddrWidth      ),
    .AXI_DATA_WIDTH ( AxiDataWidth      )
  ) master [1:0] ();
  AXI_LITE_DV #(
    .AXI_ADDR_WIDTH ( AxiAddrWidth      ),
    .AXI_DATA_WIDTH ( AxiDataWidth      )
  ) master_dv [1:0] (clk);
  for (genvar i = 0; i < 2; i++) begin : gen_conn_dv_masters
    `AXI_LITE_ASSIGN(master[i], master_dv[i])
  end
  ```
  (`tb_axi_lite_mailbox.sv`, around lines 90–103)
- `AXI_LITE_DV` is a synthesizable-style `interface` with `input logic clk_i` and `modport Master/Slave/Monitor` (no embedded `clocking` block) [2].
- The driver is a parameterised class (`axi_lite_driver #(AW, DW, TA, TT)`), holding a `virtual AXI_LITE_DV` handle; timing is manual:
  ```systemverilog
    task cycle_start;
      #TT;
    endtask

    task cycle_end;
      @(posedge axi.clk_i);
    endtask
  ```
  (`src/axi_test.sv`, lines 71–77; class at line 26) [3]. The TB instantiates `axi_test::axi_lite_rand_master #(.TA(ApplTime), .TT(TestTime))` with `ApplTime = 2ns`, `TestTime = 8ns` — i.e. drive 2 ns after the edge, sample 8 ns after (`tb_axi_lite_mailbox.sv`, lines ~38–40 and 107–109) [1].
- Register map is self-documenting:
  ```systemverilog
  typedef enum addr_t {
    MBOXW  = addr_t'(0 * AxiDataWidth/8),
    MBOXR  = addr_t'(1 * AxiDataWidth/8),
    STATUS = addr_t'(2 * AxiDataWidth/8),
    ...
  } reg_addr_e;
  ```
  (`tb_axi_lite_mailbox.sv`, line 51 onward) [1].
- Header is an explicit **test plan** and states the reporting contract:
  ```systemverilog
  // Directed Verification Testbench for `axi_lite_mailbox`.
  // - On port 0 all registers get read and the expected results asserted.
  // - Read from an empty read FIFO on Port 0 and clear its interrupt
  // ...
  // Simulation end tells the number of failed assertions.
  ```
  (`tb_axi_lite_mailbox.sv`, lines 14–31) [1].
- Stimulus is linear and readable, with a `$display` header per step and an immediate assertion per check:
  ```systemverilog
    $display("%0t MST_0> Read register MBOXW ", $time());
    lite_axi_master.read(MBOXW, axi_pkg::prot_t'('0), data, resp);
    assert (data == data_t'(32'hFEEDC0DE)) else begin test_failed[0]++; $error("Unexpected result"); end
    assert (resp == axi_pkg::RESP_OKAY) else begin test_failed[0]++; $error("Unexpected result"); end
  ```
  (`tb_axi_lite_mailbox.sv`, lines 119–122) [1]. Each master has its own failure counter (`test_failed[0]`/`[1]`).
- Error/exception paths are exercised explicitly: read of an empty FIFO returns `RESP_SLVERR` and sets ERROR, FIFO overflow, writes to thresholds that truncate, unmapped reads/writes (header bullet list) [1].
- Two concurrent `initial` blocks (`proc_master_0` line 105, `proc_master_1`) each set `end_of_sim[i] <= 1'b1;` when done; an end-of-sim block prints counts and escalates:
  ```systemverilog
  initial begin : proc_stop_sim
    wait (&end_of_sim);
    repeat (50) @(posedge clk);
    $display("Slave port 0 failed tests: %0d", test_failed[0]);
    $display("Slave port 1 failed tests: %0d", test_failed[1]);
    if (test_failed[0] > 0 || test_failed[1] > 0) begin
        $fatal(1, "Simulation stopped as assertion errors have been encountered, Failure!!!");
    end else begin
        $info("Simulation stopped as all Masters transferred their data, Success.",);
    end
    $stop();
  end
  ```
  (`tb_axi_lite_mailbox.sv`, lines 423–433) [1].
- Clock: `axi_clkgen` instance with `.ClkPeriod(CyclTime)` (line ~440); no raw `forever` clock in the TB [1].
- `$value$plusargs`, `assert property`, `covergroup`: none found by grep in this file [1].

**Why it is good**
- It is explicitly labelled a *directed* testbench and opens with a human-readable scenario list [1].
- Reusable verification IP: interface + modport + class driver + assign macro separate DUT connection from stimulus, and the same driver is used for random-value transfers [1][2][3].
- Every expected value is checked immediately; error responses are checked as first-class results [1].
- Failure summary and non-zero `$fatal(1)` at the end make CI failure visible [1].
- Multi-master test with an explicit end barrier is a real directed concurrency pattern, not just a single-thread script [1].

**Weaknesses**
- Assertion boilerplate is repeated verbatim; failure messages say only `"Unexpected result"` without expected/actual values [1].
- No timeout/watchdog: `wait (&end_of_sim)` would hang if a master stalled [1].
- `$stop()` at the end (line 433) after `$fatal(1)` path may be simulator-dependent in batch runs [1].
- The "random master" is class/random based, so the file is directed in *sequence* but reuses a random-capable driver; still easy to read as a directed test [1].

---

### 3.2 Rank 2 — `pulp-platform/common_cells` → `test/cc_cdc_2phase_tb.sv` [4]

- Repo: <https://github.com/pulp-platform/common_cells> (commit `1adcbe9`, LICENSE = Solderpad 0.51).
- File: `test/cc_cdc_2phase_tb.sv` (492 lines). Header: `// Description: Two-Phase CDC Testbench` / `// Exercise payload ordering, destination backpressure, and timed async-channel` / `// delay sweeps for cc_cdc_2phase.` (lines 16–18) [4].

**Style (observed)**
- `module cc_cdc_2phase_tb;` with `timeunit 1ns; timeprecision 1ps;`, parameterised clock/seed/timeout config (lines 27–34):
  ```systemverilog
  parameter int unsigned NUM_RANDOM_TRANSFERS = 200;
  parameter int unsigned TCK_SRC_PS = 10000;
  parameter int unsigned TCK_DST_PS = 17000;
  parameter int unsigned TIMEOUT_CYCLES = 20000;
  parameter int unsigned SEED = 32'hcdc2_0001;
  ```
- Independent clock generators with start skew and half-period toggles:
  ```systemverilog
  initial begin : gen_src_clk
    #(SRC_START_DELAY_PS * 1ps);
    forever #(tck_src / 2) src_clk_i = ~src_clk_i;
  end
  ```
  (and a matching `gen_dst_clk`) [4].
- Destination `ready` is driven on `negedge dst_clk_i` from a mode enum (fixed low/high or 70% random via `$urandom_range(0, 99) < 70`) [4].
- **Scoreboard and protocol checks in monitors**: queue + counters; X-checks using `$isunknown(...)`; e.g.
  ```systemverilog
      if ($isunknown(src_ready_o)) begin
  ```
  (`cc_cdc_2phase_tb.sv`, line 149; similar checks at lines 152–175 for valid/data and destination signals) [4].
- `task automatic report_error(input string msg);` (line 197) increments `num_errors` and calls `$error("%s", msg)`; helpers include `wait_src_cycles`, `wait_dst_cycles`, `reset_both_domains`, `send_word` (line 238), `send_sequence`, `wait_scoreboard_empty` (line 259), `wait_src_ready`, `wait_dst_valid`, `run_transfer_check`, `run_backpressure_check` [4].
- **Every blocking wait is bounded by a timeout loop**:
  ```systemverilog
      for (int unsigned i = 0; i < TIMEOUT_CYCLES; i++) begin
  ```
  (four occurrences, lines 244, 260, 272, 283) with messages such as `report_error($sformatf("timeout sending data=0x%08h", data));` (line 255) [4].
- Top-level sequence is a readable list of named scenarios, with a printed derived seed:
  ```systemverilog
    run_transfer_check("basic fixed-ready transfer", 32, 32'h1000_0000, DstReadyHigh);
    run_backpressure_check("destination backpressure", 32'h2000_0001, 32'h2000_1000);
    run_transfer_check("randomized ready transfer", EffectiveRandomTransfers, 32'h3000_0000,
                       DstReadyRandom);
  ```
  (lines ~338–342) [4].
- Summary uses `%m` and checks both errors **and** leftover scoreboard entries, then `$fatal(1)` / `$finish`:
  ```systemverilog
    if ((num_errors != 0) || (expected_q.size() != 0)) begin
      $fatal(1, "%m: failed with %0d errors and %0d pending scoreboard items",
             num_errors, expected_q.size());
    end

    $display("%m: passed: src_handshakes=%0d dst_handshakes=%0d",
             num_src_handshakes, num_dst_handshakes);
    $finish;
  ```
  (lines 345–352) [4].
- The same file defines three helper modules at the bottom for delay injection (`cc_cdc_2phase_tb_bit_delay`, `_bus_delay`, `_delay_injector`, lines 364+) [4].

**Why it is good**
- It is a compact, complete model of a *self-checking* directed testbench: monitors + scoreboard queue + explicit error accounting + no unbounded waits [4].
- Seeded reproducibility is explicit (`$urandom(seed)` and both `SEED`/derived printed), which is exactly what directed tests need when they add a bit of randomness [4].
- Checks for X on handshake/data signals catch uninitialised / unknown outputs that simple `!=` comparisons can miss [4].
- Scenario names (`basic`, `backpressure`, then `randomized ready`) show a clear progression from deterministic to stress [4].
- Final pass/fail is unambiguous and non-zero exit on failure via `$fatal(1)` [4].

**Weaknesses**
- Plain signal connections (no SV interface), no clocking blocks, no SVA `assert property` — repeated procedural checks instead [4].
- 492 lines for a small block; the same file mixes three helper modules, which is good for reuse but makes it non-minimal [4].
- Mixing random ready means it is "directed + constrained random" rather than purely deterministic [4].

---

### 3.3 Rank 3 — `openhwgroup/cva6` → `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv` [5]

- Repo: <https://github.com/openhwgroup/cva6> (commit `7d2b978`, last commit 2027-01-01; LICENSE Apache-2.0 + Berkeley/SiFive notices).
- File: `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv` (219 lines); header `// SPDX-License-Identifier: Apache-2.0 WITH SHL-2.0` line 1 [5].

**Style (observed)**
- `module store_buffer_cbo_hazard_test;` (not `program`); compiles the design configuration through a function so constants derive from the actual config:
  ```systemverilog
  function automatic config_pkg::cva6_cfg_t test_config();
    config_pkg::cva6_cfg_t cfg;
    cfg = build_config_pkg::build_config(cva6_config_pkg::cva6_cfg);
    return cfg;
  endfunction

  localparam config_pkg::cva6_cfg_t Cfg = test_config();
  ```
  (lines 7–15) [5].
- Tasks, one per check/action: `reset_dut()` (line 81), `check_match(offset, expected, description)` (line 104), `check_expected_offsets` (115), `test_current_entry` (124), `push_speculative_entry` (137), `test_speculative_entry` (150), `test_commit_entry` (159) [5].
- The core check is a single reusable task with descriptive `$fatal` carrying the test description, expected, and actual:
  ```systemverilog
  task automatic check_match(input logic [11:0] offset, input logic expected,
                             input string description);
    page_offset = offset;
    #1;

    if (page_offset_matches !== expected) begin
      $fatal(1, "%s: expected page_offset_matches=%0b, got %0b", description, expected,
             page_offset_matches);
    end
  endtask
  ```
  (lines 104–113) [5].
- Implicit configuration guardrails fail fast with `$fatal(1, "Regression expects ...", ...)` (lines ~180 and ~185) [5].
- Ends with a pass line and `$finish`:
  ```systemverilog
    $display("PASS: store-buffer CBO load hazard regression");
  ```
  (line 215; `$finish` at 216) [5].
- No interfaces, no clocking blocks, no SVA, no plusargs observed by grep [5].

**Why it is good**
- Small, easy to audit, task-per-check structure with meaningful test names (`SAME_ADDRESS`, `SAME_BLOCK_OTHER_WORD`, `NEXT_BLOCK`) [5].
- Failure output is actionable: description + expected + actual in one line [5].
- Derives its constants from the project's real config type rather than duplicating magic numbers [5].
- Shows how to organise a matrix of scenarios (current / speculative / commit entries × operations) through small tasks instead of copy-paste [5].

**Weaknesses**
- Config preconditions are runtime `$fatal` rather than elaboration-time generation/assertions [5].
- No timeout around waits or final watchdog [5].
- No pass/fail counter or summary — aborts on first mismatch via `$fatal(1)` (fine for a tiny test, but doesn't report all failures at once) [5].

---

### 3.4 Rank 4 — `svunit/svunit` → `examples/modules/apb_slave/apb_slave_unit_test.sv` [7]

- Repo: <https://github.com/svunit/svunit> (commit `8098b90`, last commit 2026-12-22; Apache-2.0 per `LICENSE.txt`).
- File: `examples/modules/apb_slave/apb_slave_unit_test.sv` (265 lines); companion DUT `examples/modules/apb_slave/apb_slave.sv` (73 lines) [7].

**Style (observed)**
- `module apb_slave_unit_test;` with `import svunit_pkg::svunit_testcase;`, `svunit_testcase svunit_ut;`, `build()`, `setup()`, `teardown()` hooks [7].
- Bus driver encapsulated in tasks (`write(addr, data)` / `read(addr, rdata)` plus idle/reset handling); clock generated by `initial forever #5 clk = ~clk;` [7].
- Each directed test is a named macro block with a single explicit failure check:
  ```systemverilog
  `SVTEST(single_write_then_read)
    addr = 'h32;
    data = 'h61;

    write(addr, data);
    read(addr, rdata);
    `FAIL_IF(data !== rdata);
  `SVTEST_END
  ```
  (`apb_slave_unit_test.sv`, lines 99–106) [7].
- Includes a negative/error-injection test (`write_wo_psel`, line 118) that deliberately issues a malformed write and then checks memory was not corrupted with `` `FAIL_IF(data !== rdata); `` [7].
- Several individual tests check ranges/edge addresses (further `FAIL_IF` checks at lines 125, 145, 163, 165) [7].

**Why it is good**
- Clean separation of a directed test suite into independently runnable named unit tests with setup/teardown isolation [7].
- Short, single-purpose checks; a real negative test that validates a protocol violation does not corrupt state [7].
- Shows a small driver-task layer (`write`/`read`) above pin-level signalling, which is the same pattern a UART TB needs (`send_byte`, `recv_byte`) [7].

**Weaknesses**
- Framework macro style (`` `SVTEST``, `` `FAIL_IF``) is SVUnit-specific; not portable to plain SV [7].
- 265 lines to test a 73-line APB slave; more infrastructure than the DUT [7].
- Checks written as comparisons in tests rather than reusable scoreboard/monitor [7].
- No timeout or global pass summary observed in the file [7].

---

### 3.5 Rank 5 — `pulp-platform/register_interface` → `src/test/tb_simple_registers.sv` [6]

- Repo: <https://github.com/pulp-platform/register_interface> (commit `0b1f7ee`, last commit 2026-11-18; Solderpad 0.51 per file header).
- File: `src/test/tb_simple_registers.sv` (80 lines). Related driver package: `src/reg_test.sv` (classes/task `reg_driver`, `send_write`, `send_read`) [6].

**Style (observed)**
- `module tb_simple_registers;` using the `REG_BUS` interface (`REG_BUS #(...) bus (.clk_i(clk));`) plus `REG_BUS_TYPEDEF_ALL`/`REG_BUS_ASSIGN_*` macros (lines 25–36) [6].
- Clock/reset from reusable `clk_rst_gen #(.ClkPeriod(10ns), .RstClkCycles(5))` (lines 38–44) [6].
- Test is a single `initial` block that constructs a class driver and does one write + one read-back:
  ```systemverilog
    automatic reg_test::reg_driver #(
      .AW(AddrWidth),
      .DW(DataWidth),
      .TA(2ns),
      .TT(8ns)
    ) driver = new ( bus );
    automatic logic error;
    automatic logic [DataWidth-1:0] data;

    driver.reset_master();
    @(posedge rst_n);
    driver.send_write(32'h0000_0000, 32'hdeadbeef, 4'hf, error);
    if (error != 1'b0) $error("unexpected error");
    driver.send_read(32'h0000_0000, data, error);
    if (error != 1'b0) $error("unexpected error");
    if (data != 32'hdeadbeef) $error("unexpected data");
    repeat (10) @(posedge clk);
    $stop();
  ```
  (`tb_simple_registers.sv`, lines 59–77) [6].

**Why it is good**
- Minimal skeleton for CSR/register verification: interface + generated reg block DUT + class driver + read/write/error checks [6].
- Good match if a UART TB wants to check control/status registers (baud divider, LCR, LSR) through a bus interface [6].
- Driver methods return a separate `error` flag, so bus errors are checked independently from data [6].

**Weaknesses**
- Uses `$error` (which does not stop or set a non-zero exit in most simulators) and ends with `$stop()` instead of `$finish`/`$fatal` [6].
- Covers only one address/value; no reset-values, masks, RO/RW, or error responses [6].
- No timeout/watchdog [6].

---

### 3.6 Rank 6 — `chipsalliance/Cores-VeeR-EL2` → `testbench/tb_top.sv` [8] (+ `tb_top_if.sv` [9])

- Repo: <https://github.com/chipsalliance/Cores-VeeR-EL2> (commit `cb91da8`, last commit 2026-12-31; Apache-2.0 `LICENSE`).
- Files: `testbench/tb_top.sv` (5676 lines), `testbench/tb_top_if.sv` (40 lines, `interface trace_monitor_if();` [9]) [8][9].

**Style (observed)**
- Single large `module tb_top` importing packages, with a compile/run-time watchdog parameter:
  ```systemverilog
  module tb_top
      import tb_top_pkg::*, el2_pkg::*;
  #(
      parameter int MAX_CYCLES = 2_000_000,
      // HALF_PERIOD is passed at compile time in picoseconds.
      parameter int HALF_PERIOD = 2500,
      `include "el2_param.vh"
  );
  ```
  (lines 18–25) [8].
- Watchdog pattern in a clocked `always`:
  ```systemverilog
              // timeout monitor
              if(cycleCnt == MAX_CYCLES) begin
                  $display ("Hit max cycle count (%0d) .. stopping", cycleCnt);
                  $display("TEST_FAILED");
                  `ifdef TB_SILENT_FAIL
                      $finish;
                  `else
                      $fatal;
                  `endif // TB_SILENT_FAIL
              end
  ```
  (lines 1044–1052) [8].
- Concurrent SVA assertions with fatal failures, e.g.:
  ```systemverilog
      assert_dccm_wr_rdbk_dma_wr_stall: assert property (p_dccm_wr_rdbk_dma_wr_stall)
          else $fatal(1, "[SVA] WR_SYS_001: DMA write was not stalled while dccm_wr_rdbk_pend_ff=1");
  ```
  (lines 2174–2175; 12 `assert property` instances found in the file) [8].
- Plusargs select test artifacts/images and trace output, e.g.:
  ```systemverilog
          scan_result = $value$plusargs("program_hex=%s", program_hex_path);
  ```
  (line 3743; other plusargs: `mailbox_sym=%s`, `symbols=%s`, `mem_signature_begin=%h`, `mem_signature_end=%h`, `mailbox_addr=%h`, `trace=%s`) [8].
- A "console monitor" / mailbox protocol prints test-program output from memory writes (around lines 1053+) [8]; `interface trace_monitor_if();` encapsulates trace/GPR/CSR write signals for monitoring [9].

**Why it is good**
- Real-world patterns for a large directed environment: cycle-count watchdog that prints a marker and calls `$fatal`; plusargs for program hex and signature addresses; SVA with explicit `[SVA] <id>: <message>`; simple memory-mapped mailbox as program stdout; trace interface for scoreboard hookup [8][9].
- Shows the "directed test programs loaded into memory" style used for CPUs — the SV harness supplies bus/memory/interrupt models and checkers, while the directed scenarios themselves are software images [8].

**Weaknesses**
- 5676-line monolithic module with many `` `ifdef `` blocks; not reusable as-is for a small block [8].
- Relies on generated `el2_param.vh` and project packages/assembler flow; heavy setup [8].
- No evidence of fine-grained directed-transaction tasks like ranks 1–2; checks are largely SVA + test-program self-reports [8].

---

## 4. UART-specific findings (host project is a UART)

The brief asks specifically about UART/serial testbenches. Result: **no reputable open-source UART project was found with a simple, self-checking SystemVerilog directed testbench**. The reputable UART repos use other flows (see 4.3). The best UART-relevant artefacts found are a personal-repo SV testbench (4.1) and a lowRISC UVM environment with directed smoke/CSR sequences (4.2).

### 4.1 Rank 7 — `shravanasangi/uart-tx-rx-systemverilog` → `tb_uart_tx.sv` [10] (UART-specific, unvetted)

- Repo: <https://github.com/shravanasangi/uart-tx-rx-systemverilog> (1 star on 2027-01-02; commit `e7b664c`, last commit 2026-11-19). **No LICENSE file found** (`git ls-files` shows none, README has no license section) — do not copy code; use patterns only.
- Files: `tb_uart_tx.sv` (312 lines), `tb_uart_rx.sv` (284), `tb_uart_loopback.sv` (229), `uart_tx.sv` (130), `uart_rx.sv` (197) [10].
- README claims: "Verified with three self-checking testbenches in the Vivado simulator" and lists results (TX 40/40, RX 53 valid + 2 intentional framing errors, loopback 296/296; loopback at 9600 baud 45/45 frames) [10].

**Style (observed in `tb_uart_tx.sv`)**
- `module tb_uart_tx;` with `parameter integer CLKS_PER_BIT = 4; parameter integer CLK_PERIOD = 10;` (lines 19–20); `localparam integer BIT_TIME = CLKS_PER_BIT * CLK_PERIOD;` (line 22).
- Header documents the design (lines 4–15):
  ```systemverilog
  // tb_uart_tx.sv  -  self-checking testbench for uart_tx
  //
  //  * Monitor decodes the tx line on its own (black-box check)
  //  * Scoreboard: queue of expected bytes, compared in order
  //  * Bit-boundary checker: tx may only change at multiples of
  //    BIT_TIME from the start edge (catches wrong bit widths)
  ```
- Scoreboard queue + counters declared near top: `logic [7:0] expected_queue[$];`, `integer errors = 0;`, `integer frames_sent = 0;`, `integer frames_checked = 0;` [10].
- Independent monitor decodes frames on the `tx` line and pops expected bytes:
  ```systemverilog
      initial begin
          forever begin
              @(negedge tx);                       // possible start bit
              if (!monitor_en) continue;           // ignore while disabled
              ...
              have_expected = (expected_queue.size() != 0);
              if (have_expected)
                  expected_data = expected_queue.pop_front();
  ```
  (lines 74–83) [10]. It samples at bit centres (`#(BIT_TIME/2)` for start, `#(BIT_TIME)` per data bit, `#(BIT_TIME)` for stop), compares against `expected_data`, and increments `errors` with `$error(...)` on mismatch [10].
- A separate `always @(tx)` block (lines 131–136) checks bit boundaries:
  ```systemverilog
      always @(tx) begin
          if (frame_active && ((($time - frame_t0) % BIT_TIME) != 0)) begin
              $error("TX CHANGED OFF A BIT BOUNDARY at %0t", $time);
              errors++;
          end
      end
  ```
  [10].
- Driver tasks: `send_byte` (line 143, pushes expected byte, drives start/data/stop, `wait (busy == 1'b0)`), `send_back_to_back` (170), `send_start_while_busy` (191), `reset_mid_frame` (215) [10].
- Final verdict checks errors **and** unaccounted frames:
  ```systemverilog
          if (errors == 0 && frames_checked == frames_sent &&
              expected_queue.size() == 0)
              $display("UART TX VERIFICATION PASSED");
          else
              $display("UART TX VERIFICATION FAILED");
          ...
          $finish;
  ```
  (lines 293–303) [10].
- Watchdog at end:
  ```systemverilog
      initial begin
          #(BIT_TIME * 10 * 100);
          $fatal(1, "UART TX SIMULATION TIMEOUT");
      end
  ```
  (lines 307–310) [10].

**Why it is useful**
- It is the closest public match to what the host UART needs: a bit-level monitor that independently decodes serial frames, a queue-based scoreboard, a black-box bit-boundary timing check, and directed scenarios (back-to-back, start-while-busy, reset-mid-frame) [10].
- Timeout uses `$fatal(1, ...)` and verdict checks for leftover expected frames [10].

**Weaknesses**
- On FAILED it prints `UART TX VERIFICATION FAILED` and then calls `$finish`, not `$fatal` — the simulator exit status stays 0 (observed, lines 295–303) [10].
- Low-trust single-author repo (1 star), **no license**, Vivado-simulator-centric instructions, not independently reviewed [10].
- Monitor uses blocking `#(...)` delays and `forever @(negedge tx)` — workable for this simple case, but fragile if the DUT glitches or timing parameters change [10].
- No interfaces/clocking blocks/SVA; not established project style [10].

### 4.2 Rank 8 — `lowRISC/uart-16550` UVM environment with directed smoke/CSR sequences [11][12][13][14][15]

- Repo: <https://github.com/lowRISC/uart-16550> (commit `90945e7`, last commit 2026-12-18; Apache-2.0; lowRISC/COSMIC project; 0 stars on 2027-01-02).
- README warning (verbatim): "The design for this IP is incomplete and the RTL will change significantly. This IP is also not well verified." [15]
- File paths:
  - `hw/ip/uart16550/dv/tb/tb.sv` (84 lines) [13]
  - `hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv` (38 lines) [11]
  - `hw/ip/uart16550/dv/seq_lib/uart16550_main_vseq.sv` (55 lines) [12]
  - `hw/ip/uart16550/dv/seq_lib/uart16550_base_vseq.sv` (base vseq tasks) [14]

**Style (observed)**
- UVM environment, not a simple SV directed TB: `tb` module imports `uvm_pkg`, `dv_utils_pkg`, `uart16550_env_pkg`, `uart16550_test_pkg`; uses SV interfaces `clk_rst_if`, `tl_if`, `uart_if`, `alert_if` [13]:
  ```systemverilog
    clk_rst_if clk_rst_if (.clk(clk), .rst_n(rst_n));
    tl_if      tl_if      (.clk(clk), .rst_n(rst_n));
    uart_if    uart_if    ();
    alert_if   alert_if   (.clk(clk), .rst_n(rst_n));  // the single fatal_fault alert
  ```
- Bind assertions from `prim_assert` with explicit names, e.g.:
  ```systemverilog
    `ASSERT_KNOWN(CioTxKnown_A, cio_tx, clk, !rst_n)
  ```
  [13].
- Directed values inside UVM via a constraint on the sequence config:
  ```systemverilog
    constraint directed_c {
      tx_bytes[0] == 8'h55;
      tx_bytes[1] == 8'h01;
      tx_bytes[2] == 8'h80;
      tx_bytes[3] == 8'h00;
      rx_bytes[0] == 8'haa;
      rx_bytes[1] == 8'h02;
      rx_bytes[2] == 8'h40;
      rx_bytes[3] == 8'h7e;
    }
  ```
  (`uart16550_smoke_test.sv`, lines 9–17) [11].
- The smoke test sets explicit expectations on the env config (`cfg.expected_tx = 4; cfg.expected_rx = 4; cfg.require_rx_before_read = 1; cfg.require_tx_busy_sample = 1; cfg.check_final_lsr = 1;`) and instantiates `uart16550_main_vseq` [11].
- Directed register sequence in `uart16550_main_vseq.sv` [12]:
  ```systemverilog
    task configure_uart();
      csr_rd(IER);
      csr_rd(IIR_FCR);
      csr_rd(LCR);
      csr_rd(MCR);
      csr_rd(LSR);
      csr_rd(MSR);

      csr_wr(LCR, 8'h83);
      csr_rd(LCR);
      csr_wr(DLL, 3);
      csr_wr(DLM, 0);
  ```
- Base vseq implements `csr_wr`/`csr_rd` over `bus.tl_access(...)`, `poll_lsr` with `uvm_fatal` on missing LSR bits, `send_rx`, and `wait_tx` with `uvm_fatal` on timeout [14].

**Why it is good (as a UART-relevant reference)**
- Shows how a real UART IP (16550-style) is directed at block level in UVM: exact TX/RX byte patterns, register configuration sequence (LCR/DLL/DLM), polling LSR, busy sampling, and final LSR check [11][12][14].
- Interfaces and named assertions give good structure to borrow even if the UVM classes are not [13].
- Explicit timeouts with `uvm_fatal` in polling tasks [14].

**Weaknesses / caveats**
- Not a simple SV directed testbench: requires UVM, TL-UL agent, dv_utils, register package, DPI/ral collateral; large dependency set [13][11].
- README declares the IP incomplete and "not well verified" [15]; the repo is new (0 stars on 2027-01-02) — treat as reference not gold standard [15].

### 4.3 Common recommendations that are **not** simple SV directed testbenches (caveats)

| Repo | What is actually there | Consequence |
|---|---|---|
| `alexforencich/verilog-uart` (599 stars) [16][17] | `tb/test_uart_tx.v` (81 lines) is a Verilog-2001 cocotb/myhdl wrapper: instantiates `uart_tx`, then `$from_myhdl(...)`/`$to_myhdl(...)`; no stimulus or checking. `tb/uart_tx/Makefile` includes `$(shell cocotb-config --makefiles)/Makefile.sim`. Actual checks live in `tb/test_uart_tx.py` (cocotb/Python, not read for this brief). | Do not cite as a self-checking SV directed TB; it is a harness shell around cocotb [16][17]. |
| `ZipCPU/wbuart32` (364 stars) [18][19] | `bench/verilog/echotest.v` is RTL ("To test that the txuart and rxuart modules work properly, by echoing the input directly to the output"), not a self-checking TB; `bench/cpp/uartsim.cpp` is a C++ Verilator UART model; `bench/formal/*.sby` exists (SymbiYosys formal scripts listed in tree) [18][19]. Repo has **zero** `*.sv` files (`git ls-files '*.sv'` = 0). | ZipCPU UART verification is C++/Verilator + formal, not SV directed TB [18][19]. |
| `lowRISC/ibex` (2247 stars) [20] | `dv/cs_registers/tb/tb_cs_registers.sv` is a clock/reset harness with `ifdef VERILATOR` and DPI; `$finish()` at line 114; checking/model lives in C++ (`dv/cs_registers/env/*.cc`, `model/register_model.cc`, `reg_driver/*.cc`). Core DV is UVM. | Not a simple SV directed TB; DPI/C++ cosim [20]. |
| `pulp-platform/apb_uart` and `apb_uart_sv` | No testbench files in either repo (cloned; `git ls-files` only RTL + LICENSE). | No UART SV TB there. |
| `freecores/uart16550` (OpenCores, 45 stars; last commit 2004-11-22) [22][23] | `bench/verilog/uart_testbench.v` (1363 lines), `uart_test.v`, Wishbone master model `wb_master_model.v`, UART device model `uart_device.v`; self-checking via `` `BENCH_ERROR(...) `` macro (defined in `uart_testbench_defines.v`, line 55) raising `err_event`/`error_detected`; **Verilog, not SystemVerilog**; file header LGPL-2.1-or-later [22][23]. | Historical reference for a UART BFM + checker structure, but stale and not SV. |
| `verilator/verilator` (4238 stars) [21] | `test_regress/t/t_program.v` is 12 lines: `program t; initial begin $write("*-* All Finished *-*\n"); $finish; end endprogram` (CC0-1.0). Simulator tests are conformance snippets, not TB exemplars [21]. | Only evidence that `program` exists in simulator test suites, not a style model. |

Local note: Verilator's `test_regress/t/` tree contained 11,240 entries (from `git ls-tree`), and the ones inspected are tiny feature tests rather than full self-checking testbenches.

---

## 5. Reusable patterns and what each demonstrates

| Pattern | Where observed | What it demonstrates | Application to a UART directed TB |
|---|---|---|---|
| Explicit test-plan header listing scenarios and reporting contract | [1] lines 14–31; [4] lines 16–18; [10] lines 4–15 | Turns a TB into a readable spec; guides review | List scenarios: reset/baud divider, TX byte patterns, back-to-back, parity, stop-bit error, RX oversampling, loopback, timeout |
| Step headers `$display("%0t ...", $time())` | [1] lines 118–195 | Traceable stimulus log | Print each test step with timestamp |
| Reusable interface + macro connection + class driver (`TA`/`TT`) | [1][2][3]; [6] | Separates pin timing from scenario code | Wrap UART pins in `uart_if`; driver tasks with explicit `TA`/`TT` or `@(posedge clk)` |
| Immediate assertion with failure counter (`assert (...) else begin n++; $error(...); end`) | [1] | Continues after a failure to collect all mismatches | Check each bit / byte / status bit; count errors |
| End-of-test barrier + summary + `$fatal(1, ...)` | [1] lines 423–433; [4] lines 345–352; [5] line 215–216 | Non-zero exit on failure; CI-friendly | End with `if (errors) $fatal(1, ...)`; print pass summary otherwise |
| Immediate error on mismatch with expected/actual/description via `$fatal(1, "%s: expected %0b, got %0b", ...)` | [5] lines 104–112; [4] line 346 | Actionable diagnostics | `check_baud(...)`, `check_frame(...)` tasks with explicit expected/got |
| Monitor + scoreboard queue (`expected_queue[$]`, `pop_front`, leftover check) | [4]; [10] lines 36, 74–126, 293–301 | Black-box checking independent of stimulus tasks | UART TX/RX monitor decodes frames from serial pin; queue compares expected bytes and catches missing frames |
| Independent clocks with start skew (`forever #(tck/2)`) | [4]; [10] clock | Realistic async/baud timing | Generate `tx_clk`/`rx_clk` with exact bit period; support parameterised baud divisor |
| Bounded waits with explicit timeout loops and error message | [4] lines 244–290; [8] lines 1044–1052; [10] lines 307–310 | Prevents hangs; failure is explicit | Every `wait(ready)`, `wait(busy == 0)`, `recv_byte` must have a cycle budget and `$fatal` |
| Seeded randomness + printed seed (`$urandom(seed)`, `SEED=0x...`) | [4] | Reproducible stress inside directed test | Directed byte patterns plus optional seeded random payloads/baud offsets |
| X/Z protocol checks via `$isunknown(...)` | [4] lines 149–176 | Catches unknowns cheaply | Check `tx`, `busy`, handshakes are known after reset |
| Negative / error-injection tests around protocol violations | [1] (empty FIFO read, unmapped access, overflow); [7] (`write_wo_psel`) | Validates error paths, not just happy path | Bad stop bit, parity error injection, RX glitch, TX start-while-busy, reset mid-frame |
| Register-bus driver (`csr_wr`/`csr_rd`, error flag) + polling helper (`poll_lsr`) | [6]; [12][14]; [11] | Register map and status polling become reusable tasks | Check LCR/DLL/DLM, poll LSR, clear interrupts, check busy flag |
| Directed tests encoded as constraint overrides on a sequence object | [11] lines 9–17 | Directed values inside a UVM framework | If UVM is used, pin exact bytes via `directed_c` and expectations in `cfg` |
| SVA concurrent assertion with `else $fatal(1, "[SVA] id: ...")` | [8] lines 2174–2175; [13] `ASSERT_KNOWN` | Continuous protocol/timing checks alongside directed tests | Baud-period / stop-bit / no-X assertions on `tx` |
| Plusargs (`program_hex=%s`, `mailbox_addr=%h`, ...) + console mailbox | [8] lines 3706–3786, 1053+ | External test image + readable pass/fail from software tests | Optional: `+hex=`/`+baud=` plusargs if you add a firmware-driven test |
| Watchdog that prints `TEST_FAILED` then `$fatal` | [8] lines 1044–1052 | Global timeout independent of per-wait timeouts | Global max-cycles parameter around the whole UART test |
| Don't do: print FAILED then `$finish`; use `$error` + `$stop` | [10] lines 295–303; [6] lines 71–77 | Shows how the TB can exit 0 despite failures | Always terminate failures with `$fatal(1, ...)` |

---

## 6. Fit to the host UART repository (local context, not an external source)

- `tb/tb_uart_tx.sv` (21 lines, local) is currently only a DUT instantiation with signal declarations and no stimulus/checking.
- `tb/tb_baud_rate_gen.sv` (86 lines, local) already uses an immediate concurrent assert + `$error` pattern in an `always_ff` (`assert (tx_clk == tx_clk_expect) $display("PASS: ..."); else $error("FAIL: ...")`), plus a `$finish` after `repeat (BIT_PERIOD+2) @(posedge clk)`.
- Most directly reusable structures for the host project: (a) [4] for scoreboard/timeout/seed mechanics; (b) [10] for UART frame monitor/bit-boundary/task layout (patterns only — unlicensed); (c) [1] for header/interfaces/step-display/failure-tally style; (d) [11][12][14] for UART register/LSR/busy terminology; (e) [6] only if a register-bus test is added. The host RTL (`rtl/baud_rate_gen.sv`, `rtl/uart_tx.sv`) exposes `tx_valid`/`tx_ready`/`tx` with no registers, so ranks 1/2/5/6/10 are the closest structural fits; rank 8 is UART-domain inspiration only.

---

## 7. Caveats and limitations

1. **No reputable simple SV directed UART TB exists in the surveyed ecosystems.** Reputable UART projects use UVM (`lowRISC/uart-16550` [11][13]), cocotb (`alexforencich/verilog-uart` [16][17]), Verilator C++ + formal (`ZipCPU/wbuart32` [18][19]), or have no TB (`pulp-platform/apb_uart`, `pulp-platform/apb_uart_sv`). The only UART-specific self-checking SV directed TB found is a 1-star personal repo with no license [10].
2. **Unlicensed code**: `shravanasangi/uart-tx-rx-systemverilog` has no LICENSE file; use its patterns only, do not copy code [10].
3. **`program` blocks and clocking blocks are absent from the real directed TBs read** ([1][4][5][6][7][8][10]); they use `module` + interfaces (no clocking) + classes/tasks. The only clocking-block code fetched is a tutorial page [24] and a minimal conformance test [21]. This is a limited sample, not a claim that `program`/clocking blocks are wrong.
4. **Directed vs random is a spectrum**: [1] is directed sequence using a `rand_master` driver; [4] mixes directed scenarios with seeded random ready/transfers. Both remain readable; do not label them "pure random".
5. **Weak failure semantics** in [6] (`$error` + `$stop()`) and [10] (`FAILED` then `$finish`). Prefer `$fatal(1, ...)` (as in [1][4][5]) for CI.
6. **Missing timeouts** in [1], [5], [6], [7]; prefer [4]'s bounded waits and [8]'s global `MAX_CYCLES` watchdog.
7. **Textbook companion repositories**: searches surfaced no official companion repo for Spear & Tumbush, Cummings, or Sutherland. GitHub search returned only third-party exercise repos (0–4 stars) and a Sutherland HDL paper PDF; these were not used as code examples. No textbook companion code is cited here.
8. **Not simulated**: all statements are from reading source. I did not run Verilator/Icarus/Vivado on any of these TBs.
9. **Tool truncation**: several `web_search` responses were truncated; discovery gaps are possible. All cited URLs returned HTTP 200 on 2027-01-02 and were pinned to commits; repository state may change later.
10. **Staleness**: `freecores/uart16550` last commit 2004-11-22 [22]; `ZipCPU/wbuart32` commit 2024-01-29; `alexforencich/verilog-uart` commit 2025-02-27 and its TB file is Verilog-2001/cocotb-centric [16].
11. **Stated status of lowRISC/uart-16550**: new (0 stars), README says design incomplete and "not well verified" [15].
12. **No claim is made about synthesis/formal coverage or code coverage** of any TB; none was run or inspected for coverage metrics.

---

## 8. Evidence table

| # | Source | URL | Key claim | Type | Confidence |
|---|---|---|---|---|---|
| 1 | pulp-platform/axi — `test/tb_axi_lite_mailbox.sv` @5210dd4 | https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/test/tb_axi_lite_mailbox.sv | Self-described directed verification TB with interfaces/driver, assert + failure counters, `$fatal(1)` end summary; 463 lines; no timeout | primary | high |
| 2 | pulp-platform/axi — `src/axi_intf.sv` @5210dd4 | https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_intf.sv | `AXI_LITE_DV` interface with modport Master/Slave/Monitor (no clocking block) | primary | high |
| 3 | pulp-platform/axi — `src/axi_test.sv` @5210dd4 | https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_test.sv | `axi_lite_driver` class with TA/TT `cycle_start`/`cycle_end` tasks | primary | high |
| 4 | pulp-platform/common_cells — `test/cc_cdc_2phase_tb.sv` @1adcbe9 | https://github.com/pulp-platform/common_cells/blob/1adcbe9310df0486372aece00843cb9bb19e2278/test/cc_cdc_2phase_tb.sv | 492-line self-checking TB: scoreboard queue, `$isunknown` checks, per-wait timeout loops, seeded random ready, `$fatal(1)` summary | primary | high |
| 5 | openhwgroup/cva6 — `store_buffer_cbo_hazard_test.sv` @7d2b978 | https://github.com/openhwgroup/cva6/blob/7d2b978773fc581087422eb3f7c90a8634202403/verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv | 219-line unit directed TB: task-per-check, `$fatal(1, "%s: expected ... got ...")`, PASS line, `$finish`; Apache-2.0 WITH SHL-2.0 | primary | high |
| 6 | pulp-platform/register_interface — `src/test/tb_simple_registers.sv` @0b1f7ee | https://github.com/pulp-platform/register_interface/blob/0b1f7ee1cb70518de3cb9e192c24ce751ae5fcc5/src/test/tb_simple_registers.sv | 80-line register-bus TB using `reg_test::reg_driver`; `$error` checks, ends `$stop()`; no timeout | primary | high |
| 7 | svunit/svunit — `examples/modules/apb_slave/apb_slave_unit_test.sv` @8098b90 | https://github.com/svunit/svunit/blob/8098b909e7c7c0a0a836ac1c57cc2078466bd523/examples/modules/apb_slave/apb_slave_unit_test.sv | SVUnit example: `SVTEST` named tests, `write`/`read` tasks, `FAIL_IF`; 265 lines; Apache-2.0 | primary | high |
| 8 | chipsalliance/Cores-VeeR-EL2 — `testbench/tb_top.sv` @cb91da8 | https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top.sv | 5676-line harness: `MAX_CYCLES` watchdog + `TEST_FAILED` + `$fatal`, `$value$plusargs`, 12 SVA `assert property ... else $fatal(1, "[SVA] ...")` | primary | high |
| 9 | chipsalliance/Cores-VeeR-EL2 — `testbench/tb_top_if.sv` @cb91da8 | https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top_if.sv | 40-line `interface trace_monitor_if();` for trace/GPR/CSR monitoring | primary | high |
| 10 | shravanasangi/uart-tx-rx-systemverilog — `tb_uart_tx.sv` @e7b664c | https://github.com/shravanasangi/uart-tx-rx-systemverilog/blob/e7b664c7c43d79ffb1a6751123ff0397d8fb5c9e/tb_uart_tx.sv | 312-line UART TX self-checking TB: monitor, queue scoreboard, bit-boundary check, timeout `$fatal(1)`; prints FAILED then `$finish`; no LICENSE; 1 star | primary (unvetted) | medium |
| 11 | lowRISC/uart-16550 — `uart16550_smoke_test.sv` @90945e7 | https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv | UVM smoke test with `directed_c` pinning TX `55 01 80 00`, RX `aa 02 40 7e`; cfg expectations | primary | high |
| 12 | lowRISC/uart-16550 — `uart16550_main_vseq.sv` @90945e7 | https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/seq_lib/uart16550_main_vseq.sv | Directed UVM register sequence: `csr_rd`/`csr_wr` of IER/LCR/DLL/DLM etc. | primary | high |
| 13 | lowRISC/uart-16550 — `dv/tb/tb.sv` @90945e7 | https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tb/tb.sv | UVM `tb` module with `clk_rst_if`/`tl_if`/`uart_if`/`alert_if` and `` `ASSERT_KNOWN`` bind assertions | primary | high |
| 14 | lowRISC/uart-16550 — `uart16550_base_vseq.sv` @90945e7 | https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/seq_lib/uart16550_base_vseq.sv | Base vseq tasks `csr_wr`/`csr_rd`, `poll_lsr`, `send_rx`, `wait_tx` with `uvm_fatal` timeouts | primary | high |
| 15 | lowRISC/uart-16550 — `README.md` @90945e7 | https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/README.md | README: "design ... incomplete ... not well verified"; Apache-2.0; DV via UVM (DVSim/Xcelium) | primary | high |
| 16 | alexforencich/verilog-uart — `tb/test_uart_tx.v` @1b867e5 | https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/test_uart_tx.v | 81-line Verilog-2001 cocotb wrapper (`$from_myhdl`/`$to_myhdl`), no self-checking; MIT | primary | high |
| 17 | alexforencich/verilog-uart — `tb/uart_tx/Makefile` @1b867e5 | https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/uart_tx/Makefile | Makefile includes `cocotb-config --makefiles/Makefile.sim` | primary | high |
| 18 | ZipCPU/wbuart32 — `bench/verilog/echotest.v` @f43a6b8 | https://github.com/ZipCPU/wbuart32/blob/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench/verilog/echotest.v | RTL echo design for testing UART; not a self-checking testbench | primary | high |
| 19 | ZipCPU/wbuart32 — `bench/cpp/uartsim.cpp` @f43a6b8 | https://github.com/ZipCPU/wbuart32/blob/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench/cpp/uartsim.cpp | C++ UART simulator model in `bench/cpp` (repo has no `*.sv` files; `bench/formal/*.sby` listed in tree) | primary | high |
| 20 | lowRISC/ibex — `dv/cs_registers/tb/tb_cs_registers.sv` @8dab66b | https://github.com/lowRISC/ibex/blob/8dab66b514ab57f9705cfbaaf70d272fa27c58cc/dv/cs_registers/tb/tb_cs_registers.sv | Clock/reset + `ifdef VERILATOR` harness; checking in C++ DPI (`env/*.cc`, `model/register_model.cc`) | primary | high |
| 21 | verilator/verilator — `test_regress/t/t_program.v` @12f787b | https://github.com/verilator/verilator/blob/12f787bacc60e26fb130797fd92d45d58c80dddf/test_regress/t/t_program.v | 12-line CC0 `program` conformance test (`$write("*-* All Finished *-*\n"); $finish;`) | primary | high |
| 22 | freecores/uart16550 — `bench/verilog/uart_testbench.v` @2b0ad80 | https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench.v | 1363-line Verilog (non-SV) UART testbench with `BENCH_ERROR` macro and `error_detected` event; LGPL-2.1-or-later header; 2004 commit | primary | high |
| 23 | freecores/uart16550 — `bench/verilog/uart_testbench_defines.v` @2b0ad80 | https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench_defines.v | Line 55 defines `` `BENCH_ERROR(TEXT) `` macro that prints `*E, ...` and triggers event | primary | high |
| 24 | Doulos — SystemVerilog Clocking Tutorial | https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/systemverilog-clocking-tutorial | Tutorial with `program test_counter;` + `clocking cb_counter @(posedge Clock); default input #1step output #4; ... endclocking` snippet | secondary | medium |
| 25 | ZipCPU/wbuart32 — commit `f43a6b8` (repo state, inspected via git) | https://github.com/ZipCPU/wbuart32/tree/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench | `bench/` tree shows cpp/, formal/, verilog/; `git ls-files '*.sv'` = 0 | primary | high |

---

## 9. Coverage Status

**Checked directly**
- Cloned/read (source lines inspected): [1][2][3][4][5][6][7][8][9][10][11][12][13][14][15][16][17][18][19][20][21][22][23].
- HTTP status 200 for every URL in the evidence table on 2027-01-02 (curl; pinned commit URLs).
- Licence statements read from repo LICENSE files or file headers: Solderpad 0.51 ([1] header, [4] repo `LICENSE`, [6] header, plus `pulp-platform/axi/LICENSE`, `pulp-platform/common_cells/LICENSE`); Apache-2.0 ([7] `LICENSE.txt`, [8]/[9] repo `LICENSE`, [15] README, [13] header); Apache-2.0 WITH SHL-2.0 ([5] SPDX header); MIT ([16] header + `COPYING`); CC0-1.0 ([21] header); no license ([10] repo listing).
- Star counts read from GitHub repo HTML on 2027-01-02: axi 1787, common_cells 832, register_interface 149, cva6 3273, svunit 228, Cores-VeeR-EL2 359, uart-16550 0, verilog-uart 599, wbuart32 364, ibex 2247, verilator 4238, uart16550 (freecores) 45, shravanasangi 1.
- Local host repo files `tb/tb_uart_tx.sv`, `tb/tb_baud_rate_gen.sv` read for relevance only.

**Uncertain / not verified**
- None of the TBs were compiled or simulated (no simulator run). "Good" and "weakness" judgments are from static reading.
- Contents of `tb/test_uart_tx.py` (cocotb) and `bench/cpp/uartsim.cpp` were not read; only file existence/path inferred.
- Coverage claims (covergroups/SVA coverage) not checked; no coverage data collected.
- GitHub star counts are as of 2027-01-02 and were read from rendered repo pages.
- Repository `pulp-platform/apb_uart`, `apb_uart_sv` were checked only for file lists (no TB files seen), not read further.
- Textbooks (Spear/Tumbush, Cummings, Sutherland, Kilts) not systematically reviewed for companion repos beyond the search queries listed; no official companion repo located.

**Not completed / out of scope**
- Running the examples under Verilator/Icarus and adapting one for the host UART.
- Reading IEEE 1800-2023 for program/clocking semantics (T1 territory).

---

## 10. Sources

1. pulp-platform/axi — `test/tb_axi_lite_mailbox.sv` (commit `5210dd43453c63c596d5bad32c4e751dec1396e3`) — https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/test/tb_axi_lite_mailbox.sv
2. pulp-platform/axi — `src/axi_intf.sv` (commit `5210dd4`) — https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_intf.sv
3. pulp-platform/axi — `src/axi_test.sv` (commit `5210dd4`) — https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_test.sv
4. pulp-platform/common_cells — `test/cc_cdc_2phase_tb.sv` (commit `1adcbe9310df0486372aece00843cb9bb19e2278`) — https://github.com/pulp-platform/common_cells/blob/1adcbe9310df0486372aece00843cb9bb19e2278/test/cc_cdc_2phase_tb.sv
5. openhwgroup/cva6 — `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv` (commit `7d2b978773fc581087422eb3f7c90a8634202403`) — https://github.com/openhwgroup/cva6/blob/7d2b978773fc581087422eb3f7c90a8634202403/verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv
6. pulp-platform/register_interface — `src/test/tb_simple_registers.sv` (commit `0b1f7ee1cb70518de3cb9e192c24ce751ae5fcc5`) — https://github.com/pulp-platform/register_interface/blob/0b1f7ee1cb70518de3cb9e192c24ce751ae5fcc5/src/test/tb_simple_registers.sv
7. svunit/svunit — `examples/modules/apb_slave/apb_slave_unit_test.sv` (commit `8098b909e7c7c0a0a836ac1c57cc2078466bd523`) — https://github.com/svunit/svunit/blob/8098b909e7c7c0a0a836ac1c57cc2078466bd523/examples/modules/apb_slave/apb_slave_unit_test.sv
8. chipsalliance/Cores-VeeR-EL2 — `testbench/tb_top.sv` (commit `cb91da8001375666fed826181dcb07ae0fe2dd7b`) — https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top.sv
9. chipsalliance/Cores-VeeR-EL2 — `testbench/tb_top_if.sv` (commit `cb91da8`) — https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top_if.sv
10. shravanasangi/uart-tx-rx-systemverilog — `tb_uart_tx.sv` (commit `e7b664c7c43d79ffb1a6751123ff0397d8fb5c9e`) — https://github.com/shravanasangi/uart-tx-rx-systemverilog/blob/e7b664c7c43d79ffb1a6751123ff0397d8fb5c9e/tb_uart_tx.sv
11. lowRISC/uart-16550 — `hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv` (commit `90945e7ce53e4116c7d9816ffd1604df43f4bcfd`) — https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv
12. lowRISC/uart-16550 — `hw/ip/uart16550/dv/seq_lib/uart16550_main_vseq.sv` (commit `90945e7`) — https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/seq_lib/uart16550_main_vseq.sv
13. lowRISC/uart-16550 — `hw/ip/uart16550/dv/tb/tb.sv` (commit `90945e7`) — https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tb/tb.sv
14. lowRISC/uart-16550 — `hw/ip/uart16550/dv/seq_lib/uart16550_base_vseq.sv` (commit `90945e7`) — https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/seq_lib/uart16550_base_vseq.sv
15. lowRISC/uart-16550 — `README.md` (commit `90945e7`) — https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/README.md
16. alexforencich/verilog-uart — `tb/test_uart_tx.v` (commit `1b867e53af738e4a8bc7c839ca2f1c07f40382dc`) — https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/test_uart_tx.v
17. alexforencich/verilog-uart — `tb/uart_tx/Makefile` (commit `1b867e5`) — https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/uart_tx/Makefile
18. ZipCPU/wbuart32 — `bench/verilog/echotest.v` (commit `f43a6b83c3a70fb2ac0696a45c5545b233fb860b`) — https://github.com/ZipCPU/wbuart32/blob/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench/verilog/echotest.v
19. ZipCPU/wbuart32 — `bench/cpp/uartsim.cpp` (commit `f43a6b8`) — https://github.com/ZipCPU/wbuart32/blob/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench/cpp/uartsim.cpp
20. lowRISC/ibex — `dv/cs_registers/tb/tb_cs_registers.sv` (commit `8dab66b514ab57f9705cfbaaf70d272fa27c58cc`) — https://github.com/lowRISC/ibex/blob/8dab66b514ab57f9705cfbaaf70d272fa27c58cc/dv/cs_registers/tb/tb_cs_registers.sv
21. verilator/verilator — `test_regress/t/t_program.v` (commit `12f787bacc60e26fb130797fd92d45d58c80dddf`) — https://github.com/verilator/verilator/blob/12f787bacc60e26fb130797fd92d45d58c80dddf/test_regress/t/t_program.v
22. freecores/uart16550 — `bench/verilog/uart_testbench.v` (commit `2b0ad80d0968f201f95506854ad769c8a44abe2b`) — https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench.v
23. freecores/uart16550 — `bench/verilog/uart_testbench_defines.v` (commit `2b0ad80`) — https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench_defines.v
24. Doulos — "SystemVerilog Clocking Tutorial" — https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/systemverilog-clocking-tutorial
25. ZipCPU/wbuart32 — `bench/` tree at commit `f43a6b8` — https://github.com/ZipCPU/wbuart32/tree/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench
