# Examples of Good SystemVerilog Directed Testbenches

*Research brief — 2027-01-02*

## Executive summary

A good SystemVerilog directed testbench is not just hand-written stimulus. Across textbooks, practitioner papers, and the surveyed public repositories, several qualities recur: a deliberately specified scenario with **declared acceptance criteria** [9, 10], **self-checking that is independent of the stimulus** [2, 10], **disciplined timing** (usually a `module` top plus clocking blocks or explicit drive/sample offsets) [1, 13, 14, 34, 36], and **a reporting contract that makes failures unambiguous** (failure counters and/or `$fatal(1, ...)`) [1, 6, 34, 37]. Methodology sources also recommend **bounded run time** (per-operation timeouts and a watchdog) [27, 28, 29] and **coverage points proving the test still exercises its target** [9, 22]; none of the seven SystemVerilog testbenches inspected in depth implements functional coverage (the AXI-Lite testbench records only a branch-coverage target) [34]. Negative/error-injection tests appear in two of those seven [34, 39] and are recommended by Bergeron [9].

The strongest public examples found in this survey are:

- **PULP `pulp-platform/axi` — `test/tb_axi_lite_mailbox.sv`** [34]: the best complete "directed verification testbench" shape. A header test plan, reusable interfaces and class driver [35, 36], per-check immediate assertions with failure counters, explicit error-response tests, an end-of-test barrier and `$fatal(1)` on failure [34]. Weaknesses: generic assertion messages, no timeout [34].
- **PULP `pulp-platform/common_cells` — `test/cc_cdc_2phase_tb.sv`** [37]: the best self-checking mechanics. A queue scoreboard, `$isunknown` protocol checks, the critical blocking waits bounded by cycle-counted `TIMEOUT_CYCLES` loops, a logged reproducible seed, and a final check that both error count and leftover scoreboard entries are zero [37]. It has no global watchdog, and fixed `repeat` waits are not bounded.
- **OpenHW `cva6` — `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv`** [38]: the best small unit-level directed testbench. Task-per-check, named localparams with config-derived widths and runtime precondition checks on the selected configuration, and actionable `$fatal` diagnostics with description, expected value, and actual value [38].
- **SVUnit `apb_slave_unit_test.sv`** [39]: the best unit-test organization: named tests, setup/teardown isolation, bus tasks (`write`/`read`), and a real negative protocol test [39].

For a UART specifically, no simple, self-checking SystemVerilog directed testbench was found in a widely used project. Among the reputable UART projects surveyed here, verification uses UVM [43–47], cocotb [49, 50], or C++/Verilator plus formal [51, 52], or no testbench ships at all [56, 57]; the historical OpenCores `uart16550` testbench is written in Verilog, not SystemVerilog [54, 55]. The closest UART-relevant references are lowRISC's `uart-16550` UVM environment (directed byte patterns and CSR polling [43, 44], but the README says the IP is incomplete and not well verified [47]) and a 1-star personal UART repository whose *patterns* (pin-level monitor, queue scoreboard, bit-boundary check, time-based `$fatal(1)` watchdog) are useful but whose code is unlicensed and must not be copied [48].

Bottom line: build a module-based testbench with a clocking-block interface, an independent pin-level monitor and scoreboard, named stimulus tasks, negative tests, bounded blocking waits, a simulation-time watchdog that does not depend on the DUT clock, loggable seeds, and a single unambiguous pass/fail verdict. Borrow structure from the four examples above; do not copy the unlicensed UART code.

## 1. What makes a directed testbench "good"

The term "directed test" covers several things: a manually written stimulus script, a self-checking test with hard-coded expected values, a constrained UVM sequence that pins a scenario, or an unrandomized pass-through sequence [9, 10, 14, 26]. This brief uses "directed" in the verification-methodology sense: a test whose scenario is chosen deliberately to exercise a feature or corner case, as opposed to letting constrained-random generation explore the space [20, 26].

### 1.1 Declared purpose and acceptance criteria

Janick Bergeron's *Writing Testbenches using SystemVerilog* defines the directed approach as verifying individual features with individual testbenches where "the stimulus is manually crafted to exercise that feature" and "the response is verified against the symptoms that would appear should the feature not be correctly implemented" [9]. He requires a testcase specification to state the stimulus, the acceptance criteria (expected values, timing, protocol), and the errors to look for [9]. He also warns that directed tests remain valid only if they still exercise their target after design changes, so each test should include functional coverage points [9].

This is why the best repository examples (the PULP AXI-Lite mailbox testbench [34], the PULP CDC testbench [37], the personal UART testbench [48]) open with a short header that lists the scenarios being tested and, in the AXI-Lite case, the reporting contract ("Simulation end tells the number of failed assertions") [34].

### 1.2 Self-checking independent of the stimulus

The Verification Methodology Manual (VMM) recommends keeping response checking separate from stimulus [10]: "By separating the checking from the stimulus, all symptoms of failures can be verified at all times" [10]. If checking is hard-coded into the same directed test that generated the stimulus, it tends to check only the symptom the test was written for and can miss unrelated faults [10]. The UVM architecture encodes this separation: driver converts transactions to pin stimulus, monitor converts pin activity back to transactions, and a scoreboard predicts expected output and compares it with actual output [2].

Two practical consequences run through the examples:

- **Pin-level monitoring.** A testbench should decode what actually appears on the DUT pins rather than trusting that the driver's intent made it through. The PULP CDC testbench queues expected words and compares independently observed handshakes [37]; the personal UART testbench has a separate monitor decode serial frames and compare them against a queue [48].
- **End-of-test accounting.** A mismatch counter alone is not enough if expected transactions never arrive [37]. The PULP CDC testbench fails if either the error count or the leftover scoreboard queue is non-zero [37]; the AXI-Lite example prints a per-master failure count before its final verdict [34], and the SVUnit/APB tests check read-back state after each operation [39].

### 1.3 Coverage proves the directed test still hits its target

A directed test can silently stop exercising its intended feature after an RTL change (for example, a FIFO-fill test stops filling a FIFO if its depth changes) [9]. Bergeron's remedy is to include functional coverage points that confirm the directed test did what it claims [9]. Doulos makes the same point from the coverage-driven methodology side: functional coverage is only meaningful with checking, and failed tests should not contribute to coverage [22]. None of the seven SV testbenches inspected in depth contains a `covergroup`, `coverpoint`, or `cover property`; the AXI-Lite testbench only states a branch-coverage target [34]. Functional coverage is therefore a methodology recommendation not demonstrated by the surveyed examples.

### 1.4 Negative tests and error injection

"Never trust a testbench that does not produce error messages," Bergeron argues, recommending that every test include error injection and declare success only if the expected error is reported [9]. His example is directly UART-relevant: a test verifying UART parity generation should deliberately misconfigure parity so the checker detects wrong parity — and the testbench must not abort before the error is observed [9].

Public examples follow this advice unevenly. The PULP AXI-Lite testbench exercises an empty-FIFO read returning `RESP_SLVERR`, FIFO overflow, threshold truncation, and unmapped accesses [34]. The SVUnit APB example includes a malformed write (`write_wo_psel`) and checks that memory is not corrupted [39]. These are the only two of the seven inspected SV testbenches that exercise negative paths.

### 1.5 Timing discipline and race avoidance

IEEE 1800-2023 states the core race problem: active events may be processed in arbitrary order, and statements without time controls in behavioral blocks do not execute as one event [1]. Clocking blocks identify clock signals and capture timing and synchronization requirements; default input skew is `1step` and default output skew is `0` unless specified [1]. `#1step` samples the value immediately before the clock edge [1].

Practitioner guidance adds concrete rules:

- Stuart Sutherland, Don Mills, and Chris Spear's "Gotcha Again" paper documents testbench timing traps, including static tasks not being re-entrant (a watchdog called twice needs `task automatic`) and clocking-block event syntax (`@(cb)`, not `@(posedge cb)`) [15].
- Jonathan Bromley and Kevin Johnston's Verilab paper lists 11 clocking-block guidelines, including: access only clockvars; synchronize to the clocking block's event rather than raw `@(posedge clock)`; write output clockvars with `<=`; use `input #1step` unless there is a reason not to; never use `input #0`; use non-zero output skews; declare clocking blocks in interfaces and access them through `vif.cb.clockvar` (the full list also covers avoiding edge specifiers for skew, using variables for multi-driven clocking outputs, and not adding raw signals to a testbench-facing modport) [14].
- Clifford Cummings and Arturo Salz recommend driving stimulus on the inactive edge or via clocking blocks so a testbench works on both zero-delay RTL and back-annotated gate-level timing [12]. Cummings' 2025 UVM-template paper recommends driving 10–20% after the active edge and using a clocking block with `default input #1step output #(0.2*CYCLE)` [13].

The practical baseline adopted in the real directed testbenches surveyed is a **`module` testbench top**, not a `program` block [34, 37, 38, 39, 40, 41, 48]. The standard defines `program` as a legal testbench construct with reactive-region scheduling [1], but Dave Rich (Siemens) argues it does not prevent testbench races and is redundant with clocking blocks [18], Cummings calls it a mistake [13], and Doulos's Easier UVM guidelines prefer modules and require clocks/resets to be generated in modules [21]. This is consensus among the practitioner sources cited here, not language deprecation [1, 13, 18, 21].

There is one unresolved methodological tension worth noting: Verilab says testbench code should access *only* clockvars, never the underlying clocking signals [14], while Cummings' 2025 monitor reads DUT inputs directly from the virtual interface on the active edge and samples DUT outputs through the clocking block at the end of the cycle [13]. Both are internally consistent if the driver never changes inputs at the active edge; a directed testbench author should pick one discipline and document it.

### 1.6 Diagnostics, end-of-test conditions, and failure semantics

Good diagnostics name the scenario and include expected and actual values. The CVA6 unit testbench's `$fatal(1, "%s: expected ... got ...")` pattern is a clean model [38]. The PULP AXI-Lite testbench prints a timestamped header per step and counts failures per master, but its repeated `"Unexpected result"` messages are a missed opportunity [34].

End-of-test conditions must be explicit. VMM recommends defining the conditions under which a test ends (error count, coverage, watchdog timeout, design idle) rather than "running for a constant amount of time or data," which can hide problems [10]. The UVM `uvm_root::set_timeout()` API and `+UVM_TIMEOUT` provide a global simulation-time timeout [2, 3, 30]. Plain SystemVerilog testbenches need an equivalent simulation-time watchdog (for example, an `initial` block that waits a delay and calls `$fatal(1, ...)` [48]) plus per-operation bounded waits such as the cycle-counted `TIMEOUT_CYCLES` loops in the PULP CDC testbench [37]. Note that cycle-count watchdogs such as VeeR's `MAX_CYCLES` only advance while the clock toggles [41].

Failure exit semantics are a common trap. IEEE 1800-2023 defines `$fatal` as a run-time fatal error that terminates simulation with an error code; `$error` only reports an error [1]. Questa's documented default for assertion failures is `continue`, and `break`/`exit` must be requested [6]. `$finish`/`$stop` are specified without a process exit status, and the survey did not test any simulator. Therefore a testbench that prints "FAILED" and calls `$finish`, or only calls `$error` and `$stop`, may exit with status 0 and silently pass a CI job that relies on exit status — this is simulator-dependent and should be verified in the flow used [1, 6, 40, 48]. Use `$fatal(1, ...)` for the final verdict, and configure the simulator to treat assertion failures as failures where needed [1, 6].

## 2. Annotated public examples

All GitHub examples below were read from source at the pinned commits; none were compiled or simulated in this survey. HTTP status and commit pins were checked on 2027-01-02. PDF-derived snippets in Section 2.1 are transcribed or abridged from the papers as noted. Licenses are noted for reuse [34, 37, 38, 39, 40, 41, 43, 47, 48, 49, 54].

| # | Example | Why it is good | Caveats |
|---|---------|----------------|---------|
| 1 | PULP `axi` — `test/tb_axi_lite_mailbox.sv` (Solderpad 0.51) [34] | Explicit test plan header; interfaces + modports [35] + reusable class driver with TA/TT timing [36]; immediate `assert ... else` with per-master failure counters; error responses tested; end-of-test barrier, failure summary, `$fatal(1)` [34] | Verbose generic failure messages; no timeout; ends with `$stop()` after summary [34] |
| 2 | PULP `common_cells` — `test/cc_cdc_2phase_tb.sv` (Solderpad 0.51) [37] | Queue scoreboard; `$isunknown` X/Z checks; critical blocking waits bounded by `TIMEOUT_CYCLES` loops; logged seed; named scenarios from fixed to backpressure to randomized ready; final check of error count and leftover scoreboard; `$fatal(1)` [37] | No interface/clocking blocks/SVA; mixes helper modules; includes seeded random ready; no global watchdog, and fixed `repeat` waits are unbounded [37] |
| 3 | OpenHW `cva6` — `store_buffer_cbo_hazard_test.sv` (Apache-2.0 WITH SHL-2.0) [38] | Small task-per-check unit TB; named localparams and config-derived widths with runtime precondition checks on the selected configuration; scenario matrix; descriptive `$fatal` with expected/actual [38] | Fails fast on first mismatch; no timeout or final counter; preconditions are runtime `$fatal` [38] |
| 4 | SVUnit — `apb_slave_unit_test.sv` (Apache-2.0, per repository `LICENSE.txt`) [39] | Named independent unit tests with setup/teardown; `write`/`read` driver tasks; `FAIL_IF` checks; real negative protocol test [39] | SVUnit-specific macros; more test infrastructure than DUT; no timeout observed [39] |
| 5 | PULP `register_interface` — `tb_simple_registers.sv` (Solderpad 0.51) [40] | Minimal CSR test bench with generated register block, interface, class driver, separate bus-error checking [40] | Uses `$error` and ends `$stop()`; one address/value; no timeout [40] |
| 6 | ChipsAlliance `Cores-VeeR-EL2` — `testbench/tb_top.sv` (Apache-2.0) [41] | Large-harness patterns: `MAX_CYCLES` cycle-count watchdog printing `TEST_FAILED` then `$fatal`; plusargs for program image/signature addresses; named SVA `assert property ... else $fatal(1, "[SVA] id: ...")`; trace interface [41, 42] | 5,676-line monolithic module; heavy generated setup; not a small-block template; watchdog counts `core_clk` cycles, so it depends on the clock toggling [41] |
| 7 | lowRISC `uart-16550` UVM env (Apache-2.0) [43–47] | UART-relevant directed test: exact TX/RX byte patterns via a `directed_c` constraint [43]; CSR read/write sequence for LCR/DLL/DLM [44]; LSR polling with `uvm_fatal` timeouts [46]; interface assertions [45] | Requires full UVM/register/TL-UL collateral; README says IP is incomplete and "not well verified" [47] |
| 8 | `shravanasangi/uart-tx-rx-systemverilog` — `tb_uart_tx.sv` (no license) [48] | UART-specific patterns: independent serial monitor, queue scoreboard, bit-boundary timing check, directed scenarios (back-to-back, start-while-busy, reset-mid-frame), and a time-based `$fatal(1)` watchdog [48] | **No license — do not copy code**; prints FAILED then `$finish` (may exit 0 depending on tool; untested); uses `#delay` sampling; 1-star personal repo [48] |
| 9 | `freecores/uart16550` (LGPL-2.1-or-later, 2004) [54, 55] | Historical UART BFM + error macro structure [54, 55] | Verilog (not SystemVerilog); stale (last commit 2004-11-22) [54] |

### 2.1 What the top examples look like in code

**Directed sequence with per-check counters and a hard failure at the end** (PULP AXI-Lite mailbox testbench [34]):

```systemverilog
$display("%0t MST_0> Read register MBOXW ", $time());
lite_axi_master.read(MBOXW, axi_pkg::prot_t'('0), data, resp);
assert (data == data_t'(32'hFEEDC0DE)) else begin test_failed[0]++; $error("Unexpected result"); end
assert (resp == axi_pkg::RESP_OKAY) else begin test_failed[0]++; $error("Unexpected result"); end
```

At the end, after both masters signal completion, the testbench waits for an end barrier, prints each master's failure count, and calls `$fatal(1, ...)` if any failed [34]. This "continue and tally failures, fail at the end" pattern is useful when you want to see all mismatches in one run [34].

**Bounded waits and queue scoreboard** (PULP CDC testbench [37]):

```systemverilog
for (int unsigned i = 0; i < TIMEOUT_CYCLES; i++) begin
  ...
end
if ((num_errors != 0) || (expected_q.size() != 0)) begin
  $fatal(1, "%m: failed with %0d errors and %0d pending scoreboard items",
         num_errors, expected_q.size());
end
```

This example also checks handshake and data signals with `$isunknown(...)`, prints the derived random seed, and runs named scenarios ("basic fixed-ready transfer", "destination backpressure", "randomized ready transfer") [37].

**Actionable unit-test diagnostics** (CVA6 store-buffer hazard testbench [38]):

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

**Clocking-block and assertion discipline in an interface** (Verilab 2012 example, abridged from Code Example 8-1 [14]):

```systemverilog
interface syncBus_intf (input CLOCK, RESET_async_n,
                        inout VALID, inout READY, inout [31:0] DATA);
  clocking master_cb @(posedge CLOCK);
    default input #1step output #1;
    input  READY;
    output VALID, DATA;
  endclocking
  default clocking passive_cb @(posedge CLOCK);
    default input #1step;
    input READY, VALID, DATA;
  endclocking
  modport master_mp(clocking master_cb, input RESET_async_n);
  modport passive_mp(clocking passive_cb, input RESET_async_n);
  p_data_stable_throughout_VALID: assert property (
    VALID && !READY |=> VALID && $stable(DATA));
endinterface
```

Verilab exposes this as an example of putting the clocking block, per-role modports, and protocol assertions in the interface [14]. Cummings' 2025 DUT interface uses the same idea with a timed output skew (abridged from Example 2 [13]):

```systemverilog
`include "CYCLE.sv"
`define Tdrive #(0.2*`CYCLE)
interface dut_if (input clk);
  logic [15:0] dout, din;
  logic rst_n;
  clocking cb1 @(posedge clk);
    default input #1step output `Tdrive;
    input  dout;
    output din;
    output rst_n;
  endclocking
endinterface
```

Note the testbench-relative directions: DUT outputs are clocking inputs and DUT inputs are clocking outputs [13, 14].

**Directed values inside UVM** (lowRISC `uart-16550` smoke test [43]):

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

The UVM User's Guide likewise distinguishes a "pass thru sequence" that sends a single item in a directed fashion without randomizing it [2].

### 2.2 UART-specific findings

The UART repository survey found no simple, self-checking SystemVerilog directed testbench in a widely used project:

- `alexforencich/verilog-uart` (599 stars) has a Verilog wrapper file `tb/test_uart_tx.v` that only bridges to cocotb (`$from_myhdl`/`$to_myhdl`) [49, 50]; checks live in Python [50].
- `ZipCPU/wbuart32` has no `.sv` files at all; verification is C++/Verilator [52] plus formal scripts [51].
- lowRISC/ibex's `tb_cs_registers.sv` is the SV harness side of a C++/DPI register testbench: it generates/selects clock and reset, instantiates the DUT, calls `env_dpi`/`reg_dpi`/`rst_dpi`, drives CSR inputs, and exports `test_passed_o`; the C++ register model and checker are not shown in the cited file [53].
- PULP's `apb_uart` and `apb_uart_sv` repositories contain no testbench files [56, 57].
- `lowRISC/uart-16550` uses a full UVM environment [43–46]. It is the most credible UART-domain reference, but its README warns "The design for this IP is incomplete and the RTL will change significantly. This IP is also not well verified." [47]
- The only UART-specific self-checking SV directed testbench found is `shravanasangi/uart-tx-rx-systemverilog` (1 star, no LICENSE) [48]. Its useful patterns are: a monitor that decodes the serial line independently, a queue of expected bytes, a bit-boundary checker, directed scenarios (back-to-back frames, start-while-busy, reset-mid-frame), and a time-based `$fatal(1)` watchdog [48]. Its weaknesses are the missing license, a FAILED path that ends with `$finish` instead of `$fatal`, and `#delay`-based sampling [48].

### 2.3 Applying the patterns to the host UART repository (local context)

This repository's `tb/tb_baud_rate_gen.sv` already checks an expected clock with an immediate assertion and `$error`, but it ends with `$finish` and has no explicit fail exit; `tb/tb_uart_tx.sv` is currently only a DUT instantiation [58]. The most directly reusable external structures are:

- From PULP `common_cells`: a queue scoreboard and bounded critical waits, plus `$fatal(1)` at the end [37].
- From the personal UART testbench: the *pattern* of an independent serial monitor, bit-boundary checker, and time-based watchdog (not the code, because it is unlicensed) [48].
- From PULP `axi`: a scenario-list header, failure counters, and explicit error-response tests [34].
- From lowRISC `uart-16550`: the UART register/LSR/busy terminology if register-level tests are added [44, 46, 47].
- From CVA6: `$fatal(1, "%s: expected ... got ...")` diagnostics in a reusable check task [38].

## 3. Anti-patterns and replacements

The anti-pattern list below is compiled from the practitioner sources and the public examples surveyed.

| Anti-pattern | Better practice |
|---|---|
| Pass/fail decided by reading waveforms or logs [9, 10] | Self-checking assertions/scoreboard with a printed verdict and machine-visible failure [9, 10, 22] |
| Printing "FAILED" then calling `$finish`, or checking with `$error` only [40, 48] | End with `$fatal(1, ...)` for failures, or configure simulator behavior so failures produce non-zero exit; verify exit status in your flow [1, 6, 34, 37] |
| Driving or sampling DUT signals directly on the active clock edge [1, 13] | Drive via clocking-block outputs with nonzero skew (or inactive edge), sample with `input #1step` [12, 13, 14] |
| Raw `@(posedge clk)` waits or `#0` to "fix" ordering [15, 1] | Synchronize to the clocking-block event; avoid `#0`; use defined synchronization [1, 14, 15] |
| `program` block for new testbenches; clock/reset generation in class/program [13, 18, 21] | Module top, interfaces with clocking blocks, clock/reset in a module [13, 18, 21] |
| Input `#0`, writing clocking outputs with `=`, accessing raw signals instead of clockvars [14] | Follow Verilab guidelines 1–11 [14] |
| Unbounded `wait(...)`, `forever`, or no watchdog [37, 28] | Per-operation timeout loops plus a time-based watchdog (not dependent on a running clock); per-sequence UVM timeout or `+UVM_TIMEOUT` [3, 27, 29, 37, 48] |
| Watchdog that depends on a clock edge that may have stopped [29] | Watchdog that consumes simulation time (delay or simulator timeout) [29, 48]; cycle-count watchdogs only work while the clock keeps toggling [41] |
| Wrong/missing expected-value check on last items [37, 22] | Check leftover scoreboard entries at end of test [22, 25, 37] |
| Hard-coded magic numbers and delays scattered through the test [24] | Named `localparam` constants, config-derived values, plusargs for test parameters [21, 24, 38, 41] |
| Hard-coded response checking duplicated per test [9] | Reference model/scoreboard/data tagging; hard-coded expected values only for small single-feature tests, with names [9, 10] |
| Only happy-path tests [9] | Reset tests, negative/invalid input tests, error injection, backpressure/stall tests, boundary values [8, 9, 32, 33, 39] |
| `$error` without counting or summary [40] | Error counter plus end-of-test summary; check both errors and missing expected transactions [10, 34, 37] |
| Multiple procedural drivers on the same signal; race-prone testbench state [1, 5] | One owner/driver per signal; resolved nets only for deliberate multi-driver buses; watch Verilator `MULTIDRIVEN` [1, 4, 5, 14] |
| Unseeded or unlogged randomness inside a directed test [31] | Explicit seed (`$urandom(seed)`), print test name and seed; tool seed switch where applicable [1, 31, 37] |
| Assertions in RTL or bound to one specific instance [16, 17] | Bound checker modules to the module type (where supported), descriptive labels, no smoke-and-mirrors action blocks [16, 17, 25] |
| Assuming SV/UVM/SVA support is identical across simulators [4] | Check tool docs; Verilator supports bind only to module names, assertions partially, classes limited, timing requires `--timing`, plusargs require `commandArgs` [4, 5]; Questa's assertion default is `continue` [6] |
| Coverage counted without checking [22] | Only count coverage from self-checking passing tests; debug checkers before coverage closure [22] |

## 4. Directed tests in the verification landscape

Sources agree on a mixed strategy, though they disagree about the default:

- **Directed tests are the right starting point for bring-up, smoke tests, trivial operations, and deterministic bug reproduction.** Doulos's UVM primer recommends simple directed tests first, then random tests for breadth [20]. VMM Rule 2-17 calls for identifying "trivial tests" that run first and check basic operation [10].
- **Constrained-random verification is the default for exploring design state space and finding unanticipated bugs.** Doulos's Easier UVM guidelines say to start from randomization and treat directed sequences as one choice among many, not the default, reserving them for specific scenarios or bug reproduction [21]. Its coverage-driven page recommends tightening constraints before writing very specific directed tests [22].
- **Directed tests are still needed for rare scenarios and negative/error-injection tests.** VMM notes directed sequences can be embedded in a random stream when the case is unlikely to be randomly generated [10]. Spear & Tumbush summarize: most bugs are found by random tests, but the last few may require directed tests, and a random testbench can always be constrained into directed tests while a directed testbench cannot be turned into a true random one [11].
- **UVM does not imply random.** A UVM directed test is a sequence with deterministic content started by a test [2]; the UVM User's Guide's "pass thru sequence" sends one item without randomizing it [2], and a directed scenario can be reached via factory constraint overrides [26]. Test selection via `+UVM_TESTNAME` avoids recompiling per test [2]. Doulos cautions not to treat virtual sequences as directed tests and to keep sequences generic [21].
- **Cummings' 2025 paper takes the strongest position:** it argues against writing simple SystemVerilog testbenches even for simple blocks ("you will be reinventing the wheel") and states "UVM is SystemVerilog Verification" [13]. This is an experience-based methodological opinion, not a measured result. It conflicts with Doulos's and VMM's advice that directed tests are the starting point for bring-up/trivial operation [10, 20], while Spear & Tumbush note directed tests may be needed for the last bugs [11] and Doulos treats directed sequences as one option rather than the default [21]. Treat it as one position in the debate.
- **Formal verification complements directed simulation:** formal analyzes all possible states selected by properties/assumptions, but is resource-limited and typically applied selectively to critical blocks, while simulation covers specific scenarios [19]. Concurrent assertions can be shared between simulation and formal [16, 19].
- **cocotb** is a Python coroutine-based testbench environment with built-in per-test timeouts and expected-fail/expected-error decorators [7]; it is an alternative to SV directed testbenches, not a replacement for the principles above.

No controlled empirical study comparing defect detection of directed versus constrained-random testbenches was read in this survey. Statements about which approach "finds most bugs" are practitioner/textbook experience claims; treat them as guidance, not measured fact.

## 5. Practical checklist for a good directed SystemVerilog testbench

1. **Write the test plan in the header.** List each scenario, features under test, acceptance criteria, and the reporting contract [9, 34].
2. **Put timing in one place.** Use a module top with clock/reset generation, an interface with a clocking block (`input #1step`, nonzero output skew), and testbench-relative directions [1, 13, 14, 21]. Alternatively use a documented TA/TT driver style [34, 36].
3. **Build task-level stimulus.** Named tasks such as `send_byte`, `recv_byte`, `csr_write`, `poll_status` keep scenarios readable and separate transport from checking [38, 39, 44, 46, 48].
4. **Write an independent monitor and scoreboard.** Decode pin activity independently, predict expected results with a reference model or hard-coded expected queue for small tests, compare with case inequality (`!==`) or scoreboard compare, and check leftover expected items at the end [2, 9, 25, 37, 48].
5. **Test failures, not just success.** Include reset values, invalid/bad inputs, protocol violations, backpressure, boundary values, and error injection [8, 9, 32, 33, 39]. For expected failures, verify the checker reports the error and does not corrupt state [9, 39].
6. **Bound blocking waits and add a watchdog.** Use per-operation timeout loops such as the `TIMEOUT_CYCLES` bounds in the PULP CDC testbench [37], and add a simulation-time watchdog that does not depend on the DUT clock continuing (an initial-block delay calling `$fatal(1, ...)` as in the personal UART testbench, or UVM's `set_timeout`/`+UVM_TIMEOUT`) [3, 27, 29, 48]. Note that cycle-count watchdogs such as VeeR's `MAX_CYCLES` only advance while the clock toggles [41]. In UVM, set an explicit timeout per test/sequence as well as a global one [3, 27, 28].
7. **Make failures unmistakable.** Continue and tally mismatches where useful, then call `$fatal(1, ...)` at the end; or fail fast with description/expected/actual [34, 37, 38]. Do not print "FAILED" and call `$finish` [40, 48]. Confirm that assertion failures/`$error` and `$finish` affect exit status as expected in your simulator flow; exit-status behavior is tool-dependent and was not tested here [1, 6].
8. **Log what ran.** Print test name, seed, timestamped step headers, and pass/fail counts [9, 31, 34]. Use plusargs (`$value$plusargs`) with defaults and log their values [1, 31, 41].
9. **Use assertions where they fit.** Immediate assertions for procedural/async checks; bound concurrent checkers for clocked protocol properties (handshake stability, eventual completion, no X/Z) [1, 16, 17, 41]. Prefer descriptive labels [16, 17].
10. **Prove coverage.** Methodology guidance recommends adding functional coverage points/covers that demonstrate the directed scenario actually occurred (e.g., FIFO depth reached, parity error injected, back-to-back frames observed), and counting coverage only with passing self-checks [9, 22]. None of the surveyed SV repositories implements functional coverage, so this is a gap to add rather than a demonstrated pattern [34].
11. **Avoid magic numbers and races.** Use named constants/config-derived values [24, 38]; one driver per signal [1, 14]; no `#0` ordering; no reliance on active-region evaluation order [1, 15].
12. **Check portability.** If targeting Verilator or another open-source simulator, verify supported subset (timing, classes, assertion coverage, bind-to-module, plusargs wrapper) and run the testbench on the flow used by CI [4, 5].

## 6. Open questions and evidence gaps

- **No example was simulated.** GitHub code observations come from static reading at pinned commits; the Verilab and Cummings snippets are transcribed or abridged from their PDFs, not matched to a repository. "Good" and "weak" judgments are not backed by compilation or simulation runs.
- **No empirical defect-detection comparisons.** No controlled study of directed vs constrained-random effectiveness was read; practitioner claims are expert opinion.
- **No gold-standard simple SV directed UART testbench was found.** Among the reputable UART projects surveyed, verification uses UVM, cocotb, C++, or formal; the only pure-SV directed UART example found is unlicensed and low-trust [43–52, 54–57]. Discovery searches were not systematic and some search responses were truncated.
- **Program-block and clocking-block guidance remains contested in detail** (standard vs practitioner opinion; Verilab clockvar-only [14] vs Cummings' direct input read [13]).
- **Simulator specifics vary.** Questa's assertion default and Verilator limitations are documented [4–6], but VCS/Xcelium behavior was not verified from first-party manuals; exit status of `$finish`/`$stop`/`$error` is simulator-dependent and untested here; no claim is made that illustrative snippets compile as-is on any tool.
- **Source-access gaps:** IEEE 1800-2023 clause text was read from a local PDF [1]; its publisher landing page returned HTTP 403 to an ordinary curl request (200 only via a fetch tool) on 2027-01-02; some Verification Academy cookbook/Cadence pages were JS-only; the Verification Horizons reset article was abstract-only; the personal UART repository's README claims were not independently reproduced [48]; Verification Academy forum thread bodies are JavaScript-rendered and were not independently text-verified in the review pass.
- **Doulos pages are undated vendor guidance** [20–23], and the UVM User's Guide is dated 2015 and predates IEEE 1800.2 [2]; they remain canonical descriptions of methodology but are not current standards.
- **Review status:** a verification pass found two MAJOR evidence-support issues (watchdog citations and the coverage-recurrence claim), both corrected in this revision; residual risks are the unverified forum-thread claims and untested simulator exit-status behavior. See `outputs/.drafts/sv-directed-testbench-examples-verification.md`.

## 7. Sources

### Primary standards and official guides

1. IEEE Std 1800-2023, *IEEE Standard for SystemVerilog* (IEEE, approved 2023, published 2024). Publisher page: https://standards.ieee.org/ieee/1800/7743/ (clause text read from local PDF at `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`).
2. Accellera, *Universal Verification Methodology (UVM) 1.2 User's Guide* (2015). https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf
3. Verification Academy / UVM 1.2 Class Reference, `uvm_root` (including `set_timeout`): https://verificationacademy.com/verification-methodology-reference/uvm/docs_1.2/html/files/base/uvm_root-svh.html
4. Verilator documentation, *Input Languages* (devel 5.055): https://www.verilator.org/guide/latest/languages.html
5. Verilator documentation, *Errors and Warnings*: https://www.verilator.org/guide/latest/warnings.html
6. Siemens EDA, *Questa SIM Command Reference Manual v2024.2*: https://ww1.microchip.com/downloads/aemDocuments/documents/FPGA/swdocs/questasim/questa_sim_ref_2024_2.pdf
7. cocotb documentation: https://docs.cocotb.org/en/stable/index.html , https://docs.cocotb.org/en/stable/writing_testbenches.html , https://docs.cocotb.org/en/stable/library_reference.html
8. ARM, *AMBA 4 AXI4-Stream Protocol Specification* (IHI 0051A, 2010), accessed via a tokenized documentation-service link (may expire): https://documentation-service.arm.com/static/60d5e2510320e92fa40b4788?token=

### Practitioner papers and textbooks

9. Janick Bergeron, *Writing Testbenches using SystemVerilog*, Springer, 2006. DOI: https://doi.org/10.1007/0-387-31275-7
10. Janick Bergeron, Eduard Cerny, Alan Hunter, Andrew Nightingale, *Verification Methodology Manual for SystemVerilog*, Springer, 2006. DOI: https://doi.org/10.1007/b135575
11. Chris Spear, Greg Tumbush, *SystemVerilog for Verification*, 3rd ed., Springer, 2012. DOI: https://doi.org/10.1007/978-1-4614-0715-7
12. Clifford E. Cummings, Arturo Salz, "SystemVerilog Event Regions, Race Avoidance & Guidelines," SNUG Boston 2006: https://rfsoc.mit.edu/6S965/_static/F24/lectures/CummingsSNUG2006Boston_SystemVerilog_Events.pdf
13. Clifford E. Cummings, "uvmtb_template Files – An Efficient & Rapid Way To Create UVM Testbenches," SNUG Silicon Valley 2025: https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf
14. Jonathan Bromley, Kevin Johnston, "Taming Testbench Timing: Time's Up for Clocking Block Confusion," SNUG Austin 2012: https://www.verilab.com/post/snug-austin-2012-best-paper-taming-testbench-timing-times-up-for-clocking-block-confusion (PDF: https://cdn.prod.website-files.com/63f4bb21bd5303fe472ad00e/64958c5c4f777e440b2ba235_paper51_taming_tb_timing_FINAL_fixes.pdf)
15. Stuart Sutherland, Don Mills, Chris Spear, "Gotcha Again: More Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know," SNUG San Jose 2007: https://sutherland-hdl.com/papers/2007-SNUG-SanJose_gotcha_again_paper.pdf
16. Stu Sutherland, "SystemVerilog Assertions and Assertion Planning" tutorial, 2015: https://sutherland-hdl.com/papers/2015-DVClub-Austin_SVA-tutorial_and_SVA-planning.pdf
17. Clifford E. Cummings, "SystemVerilog Assertions – Bindfiles & Best Known Practices for Simple SVA Usage," 2016: https://dvcon-proceedings.org/wp-content/uploads/SW_5A_2_SVA_BindFiles.pdf
18. Dave Rich, "Are Program Blocks Necessary?", Verification Horizons, 2009: https://blogs.sw.siemens.com/verificationhorizons/2009/05/07/programblocks/
19. Nicolae Tusinschi, "Understanding Formal Verification", Verification Horizons, 2024: https://blogs.sw.siemens.com/verificationhorizons/2024/09/05/understanding-formal-verification/
20. Doulos, "UVM Verification Primer": https://www.doulos.com/knowhow/systemverilog/uvm/uvm-verification-primer
21. Doulos, "Detailed Explanation of the Easier UVM Coding Guidelines": https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-coding-guidelines/detailed-explanation-of-the-easier-uvm-coding-guidelines/
22. Doulos, "Coverage-Driven Verification Methodology": https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-deeper-explanations/coverage-driven-verification-methodology/
23. Doulos, "Testbench Automation and Constraints Tutorial": https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/testbench-automation-and-constraints-tutorial/
24. Google, *Verilog Style Guide*: https://google.github.io/styleguide/verilogguide.html
25. Pavona, *SystemVerilog Coding Style Guide for Design Verification*: https://docs.pavona.org/book/doc/contributing/style_guides/dv_coding_style.html

### Practitioner forum threads

26. Verification Academy forum thread 42568, "Where to put directed tests in a structured class-based systemVerilog testbench?": https://verificationacademy.com/forums/t/where-to-put-directed-tests-in-a-structured-class-based-systemverilog-testbench/42568
27. Verification Academy forum thread 50276, "Testbench Timeout": https://verificationacademy.com/forums/t/testbench-timeout/50276
28. Verification Academy forum thread 50422, "UVM Simulation is not ending": https://verificationacademy.com/forums/t/uvm-simulation-is-not-ending/50422
29. Verification Academy forum thread 36808, "Heartbeat Monitor Vs Watchdog timer": https://verificationacademy.com/forums/t/heartbeat-monitor-vs-watchdog-timer/36808
30. Verification Academy forum thread 34115, "Global timeout value": https://verificationacademy.com/forums/t/global-timeout-value/34115
31. Verification Academy forum thread 27767, "How to change random seed using command line parameter": https://verificationacademy.com/forums/t/how-to-change-random-seed-using-command-line-parameter/27767
32. Verification Academy forum thread 37214, "Back pressure check in scoreboard": https://verificationacademy.com/forums/t/back-pressure-check-in-scoreboard/37214
33. Verification Academy forum thread 39285, "Verifying reset": https://verificationacademy.com/forums/t/verifying-reset/39285

### Public code examples (pinned commits)

34. PULP `axi` — `test/tb_axi_lite_mailbox.sv`, commit `5210dd4`: https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/test/tb_axi_lite_mailbox.sv
35. PULP `axi` — `src/axi_intf.sv`, commit `5210dd4`: https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_intf.sv
36. PULP `axi` — `src/axi_test.sv`, commit `5210dd4`: https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_test.sv
37. PULP `common_cells` — `test/cc_cdc_2phase_tb.sv`, commit `1adcbe9`: https://github.com/pulp-platform/common_cells/blob/1adcbe9310df0486372aece00843cb9bb19e2278/test/cc_cdc_2phase_tb.sv
38. OpenHW `cva6` — `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv`, commit `7d2b978`: https://github.com/openhwgroup/cva6/blob/7d2b978773fc581087422eb3f7c90a8634202403/verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv
39. SVUnit — `examples/modules/apb_slave/apb_slave_unit_test.sv`, commit `8098b90`: https://github.com/svunit/svunit/blob/8098b909e7c7c0a0a836ac1c57cc2078466bd523/examples/modules/apb_slave/apb_slave_unit_test.sv
40. PULP `register_interface` — `src/test/tb_simple_registers.sv`, commit `0b1f7ee`: https://github.com/pulp-platform/register_interface/blob/0b1f7ee1cb70518de3cb9e192c24ce751ae5fcc5/src/test/tb_simple_registers.sv
41. ChipsAlliance `Cores-VeeR-EL2` — `testbench/tb_top.sv`, commit `cb91da8`: https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top.sv
42. ChipsAlliance `Cores-VeeR-EL2` — `testbench/tb_top_if.sv`, commit `cb91da8`: https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top_if.sv
43. lowRISC `uart-16550` — `hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv`, commit `90945e7`: https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv
44. lowRISC `uart-16550` — `hw/ip/uart16550/dv/seq_lib/uart16550_main_vseq.sv`, commit `90945e7`: https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/seq_lib/uart16550_main_vseq.sv
45. lowRISC `uart-16550` — `hw/ip/uart16550/dv/tb/tb.sv`, commit `90945e7`: https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tb/tb.sv
46. lowRISC `uart-16550` — `hw/ip/uart16550/dv/seq_lib/uart16550_base_vseq.sv`, commit `90945e7`: https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/seq_lib/uart16550_base_vseq.sv
47. lowRISC `uart-16550` — `README.md`, commit `90945e7`: https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/README.md
48. `shravanasangi/uart-tx-rx-systemverilog` — `tb_uart_tx.sv`, commit `e7b664c` (no license; 1 star on 2027-01-02): https://github.com/shravanasangi/uart-tx-rx-systemverilog/blob/e7b664c7c43d79ffb1a6751123ff0397d8fb5c9e/tb_uart_tx.sv
49. `alexforencich/verilog-uart` — `tb/test_uart_tx.v`, commit `1b867e5` (repository 599 stars on 2027-01-02): https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/test_uart_tx.v
50. `alexforencich/verilog-uart` — `tb/uart_tx/Makefile`, commit `1b867e5`: https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/uart_tx/Makefile
51. `ZipCPU/wbuart32` — `bench/` tree, commit `f43a6b8`: https://github.com/ZipCPU/wbuart32/tree/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench
52. `ZipCPU/wbuart32` — `bench/cpp/uartsim.cpp`, commit `f43a6b8`: https://github.com/ZipCPU/wbuart32/blob/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench/cpp/uartsim.cpp
53. lowRISC `ibex` — `dv/cs_registers/tb/tb_cs_registers.sv`, commit `8dab66b`: https://github.com/lowRISC/ibex/blob/8dab66b514ab57f9705cfbaaf70d272fa27c58cc/dv/cs_registers/tb/tb_cs_registers.sv
54. `freecores/uart16550` — `bench/verilog/uart_testbench.v`, commit `2b0ad80` (LGPL-2.1-or-later header; 2004): https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench.v
55. `freecores/uart16550` — `bench/verilog/uart_testbench_defines.v`, commit `2b0ad80`: https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench_defines.v
56. PULP `apb_uart` repository (checked for testbench files; none found): https://github.com/pulp-platform/apb_uart
57. PULP `apb_uart_sv` repository (checked for testbench files; none found): https://github.com/pulp-platform/apb_uart_sv

### Local sources (host repository)

58. Host repository `tb/tb_baud_rate_gen.sv`, `tb/tb_uart_tx.sv`, and `scripts/sim.sh` (read 2027-01-02).
