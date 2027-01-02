# Examples of Good SystemVerilog Directed Testbenches

*Research brief — 2027-01-02*

## Executive summary

A good SystemVerilog directed testbench is not just hand-written stimulus. Across textbooks, practitioner papers, and real public repositories, the same qualities recur: a deliberately specified scenario with **declared acceptance criteria**, **self-checking that is independent of the stimulus**, **disciplined timing** (usually a `module` top plus clocking blocks or explicit drive/sample offsets), **a false-pass-proof reporting contract** (failure counters and a non-zero exit such as `$fatal(1, ...)`), **bounded run time** (timeouts and a watchdog), **coverage points proving the test still exercises its target**, and **negative/error-injection tests**.

The strongest public examples found in this survey are:

- **PULP `pulp-platform/axi` — `test/tb_axi_lite_mailbox.sv`**: the best complete "directed verification testbench" shape. A header test plan, reusable interfaces and class driver, per-check immediate assertions with failure counters, explicit error-response tests, an end-of-test barrier and `$fatal(1)` on failure. Weaknesses: generic assertion messages, no timeout.
- **PULP `pulp-platform/common_cells` — `test/cc_cdc_2phase_tb.sv`**: the best self-checking mechanics. A queue scoreboard, `$isunknown` protocol checks, every wait bounded by a timeout loop, a logged reproducible seed, and a final check that both error count and leftover scoreboard entries are zero.
- **OpenHW `cva6` — `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv`**: the best small unit-level directed testbench. Task-per-check, constants derived from the real configuration, and actionable `$fatal` diagnostics with description, expected value, and actual value.
- **SVUnit `apb_slave_unit_test.sv`**: the best unit-test organization: named tests, setup/teardown isolation, bus tasks (`write`/`read`), and a real negative protocol test.

For a UART specifically, no reputable simple SystemVerilog directed testbench was found. Reputable UART projects use UVM, cocotb, C++/Verilator plus formal, or ship no testbench at all. The closest UART-relevant references are lowRISC's `uart-16550` UVM environment (directed byte patterns and CSR polling, but the README says the IP is incomplete and not well verified) and a 1-star personal UART repository whose *patterns* (pin-level monitor, queue scoreboard, bit-boundary check, timeout) are useful but whose code is unlicensed and must not be copied.

Bottom line: build a module-based testbench with a clocking-block interface, an independent pin-level monitor and scoreboard, named stimulus tasks, negative tests, bounded waits, a simulation-time watchdog, loggable seeds, and a single unambiguous pass/fail verdict. Borrow structure from the four examples above; do not copy the unlicensed UART code.

## 1. What makes a directed testbench "good"

The term "directed test" covers several things: a manually written stimulus script, a self-checking test with hard-coded expected values, a constrained UVM sequence that pins a scenario, or an unrandomized pass-through sequence. This brief uses "directed" in the verification-methodology sense: a test whose scenario is chosen deliberately to exercise a feature or corner case, as opposed to letting constrained-random generation explore the space.

### 1.1 Declared purpose and acceptance criteria

Janick Bergeron's *Writing Testbenches using SystemVerilog* defines the directed approach as verifying individual features with individual testbenches where "the stimulus is manually crafted to exercise that feature" and "the response is verified against the symptoms that would appear should the feature not be correctly implemented." He requires a testcase specification to state the stimulus, the acceptance criteria (expected values, timing, protocol), and the errors to look for. He also warns that directed tests remain valid only if they still exercise their target after design changes, so each test should include functional coverage points.

This is why the best repository examples (the PULP AXI-Lite mailbox testbench, the PULP CDC testbench, the UART-style personal testbenches) open with a short header that lists the scenarios being tested and, in the AXI-Lite case, the reporting contract ("Simulation end tells the number of failed assertions").

### 1.2 Self-checking independent of the stimulus

The Verification Methodology Manual (VMM) recommends keeping response checking separate from stimulus. If checking is hard-coded into the same directed test that generated the stimulus, it tends to check only the symptom the test was written for and can miss unrelated faults; an independent checker can "verify all symptoms of failures at all times." The UVM architecture encodes this separation: driver converts transactions to pin stimulus, monitor converts pin activity back to transactions, and a scoreboard predicts expected output and compares it with actual output.

Two practical consequences run through the examples:

- **Pin-level monitoring.** A testbench should decode what actually appears on the DUT pins rather than trusting that the driver's intent made it through. The PULP CDC testbench queues expected words and compares independently observed handshakes; the personal UART testbench has a separate monitor decode serial frames and compare them against a queue.
- **End-of-test accounting.** A mismatch counter alone is not enough if expected transactions never arrive. The PULP CDC testbench fails if either the error count or the leftover scoreboard queue is non-zero; the SVUnit/APB and AXI-Lite examples check final state explicitly.

### 1.3 Coverage proves the directed test still hits its target

A directed test can silently stop exercising its intended feature after an RTL change (for example, a FIFO-fill test stops filling a FIFO if its depth changes). Bergeron's remedy is to include functional coverage points that confirm the directed test did what it claims. Doulos makes the same point from the coverage-driven methodology side: functional coverage is only meaningful with checking, and failed tests should not contribute to coverage.

### 1.4 Negative tests and error injection

"Never trust a testbench that does not produce error messages," Bergeron argues, recommending that every test include error injection and declare success only if the expected error is reported. His example is directly UART-relevant: a test verifying UART parity generation should deliberately misconfigure parity so the checker detects wrong parity — and the testbench must not abort before the error is observed.

Public examples follow this advice unevenly. The PULP AXI-Lite testbench exercises an empty-FIFO read returning `RESP_SLVERR`, FIFO overflow, threshold truncation, and unmapped accesses. The SVUnit APB example includes a malformed write (`write_wo_psel`) and checks that memory is not corrupted. Many personal-repo testbenches test only happy paths.

### 1.5 Timing discipline and race avoidance

IEEE 1800-2023 states the core race problem: active events may be processed in arbitrary order, and statements without time controls in behavioral blocks do not execute atomically. Clocking blocks identify clock signals and capture timing and synchronization requirements; default input skew is `1step` and default output skew is `0` unless specified. `#1step` samples the value immediately before the clock edge.

Practitioner guidance adds concrete rules:

- Stuart Sutherland, Don Mills, and Chris Spear's "Gotcha Again" paper documents testbench timing traps, including static tasks not being re-entrant (a watchdog called twice needs `task automatic`) and clocking-block event syntax (`@(cb)`, not `@(posedge cb)`).
- Jonathan Bromley and Kevin Johnston's Verilab paper lists 11 clocking-block guidelines: access only clockvars, synchronize to the clocking block's event rather than raw `@(posedge clock)`, write output clockvars with `<=`, use `input #1step` unless there is a reason not to, never use `input #0`, use non-zero output skews, declare clocking blocks in interfaces and expose them through modports, and access them through `vif.cb.clockvar`.
- Clifford Cummings and Arturo Salz recommend driving stimulus on the inactive edge or via clocking blocks so a testbench works on both zero-delay RTL and back-annotated gate-level timing. Cummings' 2025 UVM-template paper recommends driving 10–20% after the active edge and using a clocking block with `default input #1step output #(0.2*CYCLE)`.

The practical baseline adopted in the real directed testbenches surveyed is a **`module` testbench top**, not a `program` block. The standard defines `program` as a legal testbench construct with reactive-region scheduling, but Dave Rich (Siemens) argues it does not prevent testbench races and is redundant with clocking blocks, Cummings calls it a mistake, and Doulos's Easier UVM guidelines prefer modules and require clocks/resets to be generated in modules. This is strong practitioner consensus, not language deprecation.

There is one unresolved methodological tension worth noting: Verilab says testbench code should access *only* clockvars, never the underlying clocking signals, while Cummings' 2025 monitor reads DUT inputs directly from the virtual interface on the active edge and samples DUT outputs through the clocking block at the end of the cycle. Both are internally consistent if the driver never changes inputs at the active edge; a directed testbench author should pick one discipline and document it.

### 1.6 Diagnostics, end-of-test conditions, and failure semantics

Good diagnostics name the scenario and include expected and actual values. The CVA6 unit testbench's `$fatal(1, "%s: expected ... got ...")` pattern is a clean model. The PULP AXI-Lite testbench prints a timestamped header per step and counts failures per master, but its repeated `"Unexpected result"` messages are a missed opportunity.

End-of-test conditions must be explicit. VMM recommends defining the conditions under which a test ends (error count, coverage, watchdog timeout, design idle) rather than "running for a constant amount of time or data," which can hide problems. The UVM `uvm_root::set_timeout()` API and `+UVM_TIMEOUT` provide a global simulation-time timeout; plain SystemVerilog testbenches need an equivalent watchdog plus per-operation timeout loops.

Failure exit semantics are a common trap. IEEE 1800-2023 defines `$fatal` as a run-time fatal error that terminates simulation with an error code; `$error` only reports an error. Questa's documented default for assertion failures is `continue`, and `break`/`exit` must be requested. Therefore a testbench that prints "FAILED" and calls `$finish`, or only calls `$error` and `$stop`, may exit with status 0 and silently pass a CI job that relies on exit status. Use `$fatal(1, ...)` for the final verdict, and configure the simulator to treat assertion failures as failures where needed.

## 2. Annotated public examples

All examples below were read from source at the pinned commits; none were compiled or simulated in this survey. HTTP status and commit pins were checked on 2027-01-02. Licenses are noted for reuse.

| # | Example | Why it is good | Caveats |
|---|---------|----------------|---------|
| 1 | PULP `axi` — `test/tb_axi_lite_mailbox.sv` (Solderpad 0.51) | Explicit test plan header; interfaces + modports + reusable class driver with TA/TT timing; immediate `assert ... else` with per-master failure counters; error responses tested; end-of-test barrier, failure summary, `$fatal(1)` | Verbose generic failure messages; no timeout; ends with `$stop()` after summary |
| 2 | PULP `common_cells` — `test/cc_cdc_2phase_tb.sv` (Solderpad 0.51) | Queue scoreboard; `$isunknown` X/Z checks; every wait has a bounded timeout loop; logged seed; named scenarios from fixed to backpressure to randomized ready; final check of error count and leftover scoreboard; `$fatal(1)` | No interface/clocking blocks/SVA; mixes helper modules; includes seeded random ready |
| 3 | OpenHW `cva6` — `store_buffer_cbo_hazard_test.sv` (Apache-2.0 WITH SHL-2.0) | Small task-per-check unit TB; config-derived constants instead of magic numbers; scenario matrix; descriptive `$fatal` with expected/actual | Fails fast on first mismatch; no timeout or final counter; preconditions are runtime `$fatal` |
| 4 | SVUnit — `apb_slave_unit_test.sv` (Apache-2.0) | Named independent unit tests with setup/teardown; `write`/`read` driver tasks; `FAIL_IF` checks; real negative protocol test | SVUnit-specific macros; more test infrastructure than DUT; no timeout observed |
| 5 | PULP `register_interface` — `tb_simple_registers.sv` (Solderpad 0.51) | Minimal CSR test bench with generated register block, interface, class driver, separate bus-error checking | Uses `$error` and ends `$stop()`; one address/value; no timeout |
| 6 | ChipsAlliance `Cores-VeeR-EL2` — `testbench/tb_top.sv` (Apache-2.0) | Large-harness patterns: `MAX_CYCLES` watchdog printing `TEST_FAILED` then `$fatal`; plusargs for program image/signature addresses; named SVA `assert property ... else $fatal(1, "[SVA] id: ...")`; trace interface | 5,676-line monolithic module; heavy generated setup; not a small-block template |
| 7 | lowRISC `uart-16550` UVM env (Apache-2.0) | UART-relevant directed test: exact TX/RX byte patterns via a `directed_c` constraint; CSR read/write sequence for LCR/DLL/DLM; LSR polling with `uvm_fatal` timeouts; interface assertions | Requires full UVM/register/TL-UL collateral; README says IP is incomplete and "not well verified" |
| 8 | `shravanasangi/uart-tx-rx-systemverilog` — `tb_uart_tx.sv` (no license) | UART-specific patterns: independent serial monitor, queue scoreboard, bit-boundary timing check, directed scenarios (back-to-back, start-while-busy, reset-mid-frame), timeout `$fatal(1)` | **No license — do not copy code**; prints FAILED then `$finish` (exit status 0); uses `#delay` sampling; 1-star personal repo |
| 9 | `freecores/uart16550` (LGPL-2.1-or-later, 2004) | Historical UART BFM + error macro structure | Verilog-2001, not SystemVerilog; stale |

### 2.1 What the top examples look like in code

**Directed sequence with per-check counters and a hard failure at the end** (PULP AXI-Lite mailbox testbench):

```systemverilog
$display("%0t MST_0> Read register MBOXW ", $time());
lite_axi_master.read(MBOXW, axi_pkg::prot_t'('0), data, resp);
assert (data == data_t'(32'hFEEDC0DE)) else begin test_failed[0]++; $error("Unexpected result"); end
assert (resp == axi_pkg::RESP_OKAY) else begin test_failed[0]++; $error("Unexpected result"); end
```

At the end, after both masters signal completion, the testbench waits for an end barrier, prints each master's failure count, and calls `$fatal(1, ...)` if any failed. This "continue and tally failures, fail at the end" pattern is useful when you want to see all mismatches in one run.

**Bounded waits and queue scoreboard** (PULP CDC testbench):

```systemverilog
for (int unsigned i = 0; i < TIMEOUT_CYCLES; i++) begin
  ...
end
if ((num_errors != 0) || (expected_q.size() != 0)) begin
  $fatal(1, "%m: failed with %0d errors and %0d pending scoreboard items",
         num_errors, expected_q.size());
end
```

This example also checks handshake and data signals with `$isunknown(...)`, prints the derived random seed, and runs named scenarios ("basic fixed-ready transfer", "destination backpressure", "randomized ready transfer").

**Actionable unit-test diagnostics** (CVA6 store-buffer hazard testbench):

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

**Clocking-block and assertion discipline in an interface** (Verilab 2012 example):

```systemverilog
interface syncBus_intf (input CLOCK, RESET_async_n,
                        inout VALID, inout READY, inout [31:0] DATA);
  clocking master_cb @(posedge CLOCK);
    default input #1step output #1;
    input  READY;
    output VALID, DATA;
  endclocking
  clocking passive_cb @(posedge CLOCK);
    default input #1step;
    input READY, VALID, DATA;
  endclocking
  modport master_mp(clocking master_cb, input RESET_async_n);
  modport passive_mp(clocking passive_cb, input RESET_async_n);
  p_data_stable_throughout_VALID: assert property (
    VALID && !READY |=> VALID && $stable(DATA));
endinterface
```

Verilab exposes this as an example of putting the clocking block, per-role modports, and protocol assertions in the interface. Cummings' 2025 DUT interface uses the same idea with a timed output skew:

```systemverilog
`define Tdrive #(0.2*`CYCLE)
interface dut_if (input clk);
  clocking cb1 @(posedge clk);
    default input #1step output `Tdrive;
    input  dout;
    output din;
    output rst_n;
  endclocking
endinterface
```

Note the testbench-relative directions: DUT outputs are clocking inputs and DUT inputs are clocking outputs.

**Directed values inside UVM** (lowRISC `uart-16550` smoke test):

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

The UVM User's Guide likewise distinguishes a "pass thru sequence" that sends a single item in a directed fashion without randomizing it.

### 2.2 UART-specific findings

The survey of UART repositories found no reputable, simple, self-checking SystemVerilog directed UART testbench:

- `alexforencich/verilog-uart` (599 stars) has a Verilog-2001 wrapper file `tb/test_uart_tx.v` that only bridges to cocotb (`$from_myhdl`/`$to_myhdl`); checks live in Python.
- `ZipCPU/wbuart32` has no `.sv` files at all; verification is C++/Verilator plus formal scripts.
- `lowRISC/ibex` uses UVM and C++/DPI register models; its SV file `tb_cs_registers.sv` is a clock/reset harness.
- PULP's `apb_uart` and `apb_uart_sv` repositories contain no testbench files.
- `lowRISC/uart-16550` uses a full UVM environment. It is the most credible UART-domain reference, but its README warns "The design for this IP is incomplete and the RTL will change significantly. This IP is also not well verified."
- The only UART-specific self-checking SV directed testbench found is `shravanasangi/uart-tx-rx-systemverilog` (1 star, no LICENSE). Its useful patterns are: a monitor that decodes the serial line independently, a queue of expected bytes, a bit-boundary checker, directed scenarios (back-to-back frames, start-while-busy, reset-mid-frame), and a timeout `$fatal(1)`. Its weaknesses are the missing license, a FAILED path that ends with `$finish` instead of `$fatal`, and `#delay`-based sampling.

### 2.3 Applying the patterns to the host UART repository (local context)

This repository's `tb/tb_baud_rate_gen.sv` already checks an expected clock with an immediate assertion and `$error`, but it ends with `$finish` and has no explicit fail exit; `tb/tb_uart_tx.sv` is currently only a DUT instantiation. The most directly reusable external structures are:

- From PULP `common_cells`: a queue scoreboard and bounded waits, plus `$fatal(1)` at the end.
- From the personal UART testbench: the *pattern* of an independent serial monitor and bit-boundary checker (not the code, because it is unlicensed).
- From PULP `axi`: a scenario-list header, failure counters, and explicit error-response tests.
- From lowRISC `uart-16550`: the UART register/LSR/busy terminology if register-level tests are added.
- From CVA6: `$fatal(1, "%s: expected ... got ...")` diagnostics in a reusable check task.

## 3. Anti-patterns and replacements

The anti-pattern list below is compiled from the practitioner sources and the public examples surveyed.

| Anti-pattern | Better practice |
|---|---|
| Pass/fail decided by reading waveforms or logs | Self-checking assertions/scoreboard with a printed verdict and machine-visible failure |
| Printing "FAILED" then calling `$finish`, or checking with `$error` only | End with `$fatal(1, ...)` for failures, or configure simulator behavior so failures produce non-zero exit |
| Driving or sampling DUT signals directly on the active clock edge | Drive via clocking-block outputs with nonzero skew (or inactive edge), sample with `input #1step` |
| Raw `@(posedge clk)` waits or `#0` to "fix" ordering | Synchronize to the clocking-block event; avoid `#0`; use defined synchronization |
| `program` block for new testbenches; clock/reset generation in class/program | Module top, interfaces with clocking blocks, clock/reset in a module |
| Input `#0`, writing clocking outputs with `=`, accessing raw signals instead of clockvars | Follow Verilab guidelines 1–11 |
| Unbounded `wait(...)`, `forever`, or no global timeout | Per-operation timeout loops plus a simulation-time watchdog; per-sequence UVM timeout or `+UVM_TIMEOUT` |
| Watchdog that depends on a clock edge that may have stopped | Watchdog that consumes simulation time (delay or simulator timeout) |
| Wrong/missing expected-value check on last items | Check leftover scoreboard entries at end of test |
| Hard-coded magic numbers and delays scattered through the test | Named `localparam` constants, config-derived values, plusargs for test parameters |
| Hard-coded response checking duplicated per test | Reference model/scoreboard/data tagging; hard-coded expected values only for small single-feature tests, with names |
| Only happy-path tests | Reset tests, negative/invalid input tests, error injection, backpressure/stall tests, boundary values |
| `$error` without counting or summary | Error counter plus end-of-test summary; check both errors and missing expected transactions |
| Multiple procedural drivers on the same signal; race-prone testbench state | One owner/driver per signal; resolved nets only for deliberate multi-driver buses; watch Verilator `MULTIDRIVEN` |
| Unseeded or unlogged randomness inside a directed test | Explicit seed (`$urandom(seed)`), print test name and seed; tool seed switch where applicable |
| Assertions in RTL or bound to one specific instance | Bound checker modules to the module type (where supported), descriptive labels, no smoke-and-mirrors action blocks |
| Assuming SV/UVM/SVA support is identical across simulators | Check tool docs; Verilator supports bind only to module names, assertions partially, classes limited, timing requires `--timing`, plusargs require `commandArgs` |
| Coverage counted without checking | Only count coverage from self-checking passing tests; debug checkers before coverage closure |

## 4. Directed tests in the verification landscape

Sources agree on a mixed strategy, though they disagree about the default:

- **Directed tests are the right starting point for bring-up, smoke tests, trivial operations, and deterministic bug reproduction.** Doulos's UVM primer recommends simple directed tests first, then random tests for breadth. VMM Rule 2-17 calls for identifying "trivial tests" that run first and check basic operation.
- **Constrained-random verification is the default for exploring design state space and finding unanticipated bugs.** Doulos's Easier UVM guidelines say to start from randomization and treat directed sequences as one choice among many, not the default, reserving them for specific scenarios or bug reproduction. Its coverage-driven page recommends tightening constraints before writing very specific directed tests.
- **Directed tests are still needed for rare scenarios and negative/error-injection tests.** VMM notes directed sequences can be embedded in a random stream when the case is unlikely to be randomly generated. Spear & Tumbush summarize: most bugs are found by random tests, but the last few may require directed tests, and a random testbench can always be constrained into directed tests while a directed testbench cannot be turned into a true random one.
- **UVM does not imply random.** A UVM directed test is a sequence with deterministic content started by a test; the UVM User's Guide's "pass thru sequence" sends one item without randomizing it. Test selection via `+UVM_TESTNAME` avoids recompiling per test. Doulos cautions not to treat virtual sequences as directed tests and to keep sequences generic.
- **Cummings' 2025 paper takes the strongest position:** it argues against writing simple SystemVerilog testbenches even for simple blocks ("you will be reinventing the wheel") and states "UVM is SystemVerilog Verification." This is an experience-based methodological opinion, not a measured result, and it conflicts with Doulos/VMM/Spear guidance that lightweight directed testbenches are appropriate for bring-up and small blocks. Treat it as one position in the debate.
- **Formal verification complements directed simulation:** formal analyzes all possible states selected by properties/assumptions, but is resource-limited and typically applied selectively to critical blocks, while simulation covers specific scenarios. Concurrent assertions can be shared between simulation and formal.
- **cocotb** is a Python coroutine-based testbench environment with built-in per-test timeouts and expected-fail/expected-error decorators; it is an alternative to SV directed testbenches, not a replacement for the principles above.

No controlled empirical study comparing defect detection of directed versus constrained-random testbenches was read in this survey. Statements about which approach "finds most bugs" are practitioner/textbook experience claims; treat them as guidance, not measured fact.

## 5. Practical checklist for a good directed SystemVerilog testbench

1. **Write the test plan in the header.** List each scenario, features under test, acceptance criteria, and the reporting contract.
2. **Put timing in one place.** Use a module top with clock/reset generation, an interface with a clocking block (`input #1step`, nonzero output skew), and testbench-relative directions. Alternatively use a documented TA/TT driver style.
3. **Build task-level stimulus.** Named tasks such as `send_byte`, `recv_byte`, `csr_write`, `poll_status` keep scenarios readable and separate transport from checking.
4. **Write an independent monitor and scoreboard.** Decode pin activity independently, predict expected results with a reference model or hard-coded expected queue for small tests, compare with case inequality (`!==`) or scoreboard compare, and check leftover expected items at the end.
5. **Test failures, not just success.** Include reset values, invalid/bad inputs, protocol violations, backpressure, boundary values, and error injection. For expected failures, verify the checker reports the error and does not corrupt state.
6. **Bound every wait.** Use per-operation timeout loops (`TIMEOUT_CYCLES`) and a global simulation-time watchdog that does not depend on the DUT clock continuing. In UVM, set an explicit timeout per test/sequence as well as a global one.
7. **Make failures unmistakable.** Continue and tally mismatches where useful, then call `$fatal(1, ...)` at the end; or fail fast with description/expected/actual. Do not print "FAILED" and call `$finish`. Confirm that assertion failures/`$error` affect exit status in your simulator flow.
8. **Log what ran.** Print test name, seed, timestamped step headers, and pass/fail counts. Use plusargs (`$value$plusargs`) with defaults and log their values.
9. **Use assertions where they fit.** Immediate assertions for procedural/async checks; bound concurrent checkers for clocked protocol properties (handshake stability, eventual completion, no X/Z). Prefer descriptive labels.
10. **Prove coverage.** Add functional coverage points/covers that demonstrate the directed scenario actually occurred (e.g., FIFO depth reached, parity error injected, back-to-back frames observed), and count coverage only with passing self-checks.
11. **Avoid magic numbers and races.** Use named constants/config-derived values; one driver per signal; no `#0` ordering; no reliance on active-region evaluation order.
12. **Check portability.** If targeting Verilator or another open-source simulator, verify supported subset (timing, classes, assertion coverage, bind-to-module, plusargs wrapper) and run the testbench on the flow used by CI.

## 6. Open questions and evidence gaps

- **No example was simulated.** All code observations come from static reading at pinned commits; "good" and "weak" judgments are not backed by compilation or simulation runs.
- **No empirical defect-detection comparisons.** No controlled study of directed vs constrained-random effectiveness was read; practitioner claims are expert opinion.
- **No gold-standard simple SV directed UART testbench was found.** Reputable UART projects use UVM, cocotb, C++, or formal; the only pure-SV directed UART example found is unlicensed and low-trust.
- **Program-block and clocking-block guidance remains contested in detail** (standard vs practitioner opinion; Verilab clockvar-only vs Cummings' direct input read).
- **Simulator specifics vary.** Questa's assertion default and Verilator limitations are documented, but VCS/Xcelium behavior was not verified from first-party manuals; no claim is made that illustrative snippets compile as-is on any tool.
- **Source-access gaps:** IEEE 1800-2023 was read from a local PDF; the IEEE landing page returned HTTP 403 to `curl`; some Verification Academy cookbook/Cadence pages were JS-only; Verification Horizons reset article was abstract-only; the personal UART repository's README claims were not independently reproduced.
- **Doulos pages are undated vendor guidance**, and the UVM User's Guide is dated 2015 and predates IEEE 1800.2; they remain canonical descriptions of methodology but are not current standards.

## 7. Sources

### Primary standards and official guides

- IEEE Std 1800-2023, *IEEE Standard for SystemVerilog* (IEEE, 2024). Publisher page: https://standards.ieee.org/ieee/1800/7743/ (read via local PDF at `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`).
- Accellera, *Universal Verification Methodology (UVM) 1.2 User's Guide* (2015). https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf
- Verification Academy / UVM 1.2 class reference, `uvm_root` timeout: https://verificationacademy.com/verification-methodology-reference/uvm/docs_1.2/html/files/base/uvm_root-svh.html
- Verilator documentation, *Input Languages* and *Errors and Warnings*: https://www.verilator.org/guide/latest/languages.html , https://www.verilator.org/guide/latest/warnings.html
- Siemens EDA, *Questa SIM Command Reference Manual v2024.2*: https://ww1.microchip.com/downloads/aemDocuments/documents/FPGA/swdocs/questasim/questa_sim_ref_2024_2.pdf
- cocotb documentation: https://docs.cocotb.org/en/stable/index.html , https://docs.cocotb.org/en/stable/writing_testbenches.html , https://docs.cocotb.org/en/stable/library_reference.html
- ARM, *AMBA 4 AXI4-Stream Protocol Specification* (IHI 0051A, 2010).

### Practitioner papers and textbooks

- Janick Bergeron, *Writing Testbenches using SystemVerilog*, Springer, 2006. DOI: https://doi.org/10.1007/0-387-31275-7
- Janick Bergeron, Eduard Cerny, Alan Hunter, Andrew Nightingale, *Verification Methodology Manual for SystemVerilog*, Springer, 2006. DOI: https://doi.org/10.1007/b135575
- Chris Spear, Greg Tumbush, *SystemVerilog for Verification*, 3rd ed., Springer, 2012. DOI: https://doi.org/10.1007/978-1-4614-0715-7
- Clifford E. Cummings, Arturo Salz, "SystemVerilog Event Regions, Race Avoidance & Guidelines," SNUG Boston 2006: https://rfsoc.mit.edu/6S965/_static/F24/lectures/CummingsSNUG2006Boston_SystemVerilog_Events.pdf
- Clifford E. Cummings, "uvmtb_template Files – An Efficient & Rapid Way To Create UVM Testbenches," SNUG Silicon Valley 2025: https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf
- Jonathan Bromley, Kevin Johnston, "Taming Testbench Timing: Time's Up for Clocking Block Confusion," SNUG Austin 2012: https://www.verilab.com/post/snug-austin-2012-best-paper-taming-testbench-timing-times-up-for-clocking-block-confusion
- Stuart Sutherland, Don Mills, Chris Spear, "Gotcha Again: More Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know," SNUG San Jose 2007: https://sutherland-hdl.com/papers/2007-SNUG-SanJose_gotcha_again_paper.pdf
- Stu Sutherland, "SystemVerilog Assertions and Assertion Planning" tutorial, 2015: https://sutherland-hdl.com/papers/2015-DVClub-Austin_SVA-tutorial_and_SVA-planning.pdf
- Clifford E. Cummings, "SystemVerilog Assertions – Bindfiles & Best Known Practices for Simple SVA Usage," 2016: https://dvcon-proceedings.org/wp-content/uploads/SW_5A_2_SVA_BindFiles.pdf
- Dave Rich, "Are Program Blocks Necessary?", Verification Horizons, 2009: https://blogs.sw.siemens.com/verificationhorizons/2009/05/07/programblocks/
- Nicolae Tusinschi, "Understanding Formal Verification", Verification Horizons, 2024: https://blogs.sw.siemens.com/verificationhorizons/2024/09/05/understanding-formal-verification/
- Doulos, "UVM Verification Primer": https://www.doulos.com/knowhow/systemverilog/uvm/uvm-verification-primer
- Doulos, "Detailed Explanation of the Easier UVM Coding Guidelines": https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-coding-guidelines/detailed-explanation-of-the-easier-uvm-coding-guidelines/
- Doulos, "Coverage-Driven Verification Methodology": https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-deeper-explanations/coverage-driven-verification-methodology/
- Doulos, "Testbench Automation and Constraints Tutorial": https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/testbench-automation-and-constraints-tutorial/
- Google, *Verilog Style Guide*: https://google.github.io/styleguide/verilogguide.html
- Pavona, *SystemVerilog Coding Style Guide for Design Verification*: https://docs.pavona.org/book/doc/contributing/style_guides/dv_coding_style.html
- Verification Academy forum threads: 42568 (directed tests in class-based TB), 50276 (testbench timeout), 50422 (UVM simulation not ending), 36808 (heartbeat vs watchdog), 34115 (global timeout), 27767 (random seed), 37214 (scoreboard backpressure), 39285 (verifying reset).

### Public code examples (pinned commits)

- PULP `axi` — `test/tb_axi_lite_mailbox.sv`, commit `5210dd4`: https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/test/tb_axi_lite_mailbox.sv
- PULP `axi` — `src/axi_intf.sv`: https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_intf.sv
- PULP `axi` — `src/axi_test.sv`: https://github.com/pulp-platform/axi/blob/5210dd43453c63c596d5bad32c4e751dec1396e3/src/axi_test.sv
- PULP `common_cells` — `test/cc_cdc_2phase_tb.sv`, commit `1adcbe9`: https://github.com/pulp-platform/common_cells/blob/1adcbe9310df0486372aece00843cb9bb19e2278/test/cc_cdc_2phase_tb.sv
- OpenHW `cva6` — `store_buffer_cbo_hazard_test.sv`, commit `7d2b978`: https://github.com/openhwgroup/cva6/blob/7d2b978773fc581087422eb3f7c90a8634202403/verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv
- SVUnit — `apb_slave_unit_test.sv`, commit `8098b90`: https://github.com/svunit/svunit/blob/8098b909e7c7c0a0a836ac1c57cc2078466bd523/examples/modules/apb_slave/apb_slave_unit_test.sv
- PULP `register_interface` — `src/test/tb_simple_registers.sv`, commit `0b1f7ee`: https://github.com/pulp-platform/register_interface/blob/0b1f7ee1cb70518de3cb9e192c24ce751ae5fcc5/src/test/tb_simple_registers.sv
- ChipsAlliance `Cores-VeeR-EL2` — `testbench/tb_top.sv`, commit `cb91da8`: https://github.com/chipsalliance/Cores-VeeR-EL2/blob/cb91da8001375666fed826181dcb07ae0fe2dd7b/testbench/tb_top.sv
- lowRISC `uart-16550` — smoke test, vseq, tb, README, commit `90945e7`: https://github.com/lowRISC/uart-16550/blob/90945e7ce53e4116c7d9816ffd1604df43f4bcfd/hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv (and sibling `seq_lib/uart16550_main_vseq.sv`, `dv/tb/tb.sv`)
- `shravanasangi/uart-tx-rx-systemverilog` — `tb_uart_tx.sv`, commit `e7b664c` (no license): https://github.com/shravanasangi/uart-tx-rx-systemverilog/blob/e7b664c7c43d79ffb1a6751123ff0397d8fb5c9e/tb_uart_tx.sv
- `alexforencich/verilog-uart` — `tb/test_uart_tx.v`, commit `1b867e5`: https://github.com/alexforencich/verilog-uart/blob/1b867e53af738e4a8bc7c839ca2f1c07f40382dc/tb/test_uart_tx.v
- `ZipCPU/wbuart32` — `bench/` tree, commit `f43a6b8`: https://github.com/ZipCPU/wbuart32/tree/f43a6b83c3a70fb2ac0696a45c5545b233fb860b/bench
- `freecores/uart16550` — `bench/verilog/uart_testbench.v`, commit `2b0ad80`: https://github.com/freecores/uart16550/blob/2b0ad80d0968f201f95506854ad769c8a44abe2b/bench/verilog/uart_testbench.v

### Local sources (host repository and filesystem)

- Host repository `tb/tb_baud_rate_gen.sv`, `tb/tb_uart_tx.sv`, `scripts/sim.sh` (read 2027-01-02).
- Local IEEE 1800-2023 PDF: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`.
