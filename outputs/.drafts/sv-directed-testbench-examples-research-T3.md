# T3 research notes: anti-patterns, self-checking techniques, and methodology placement

- Task: `outputs/.plans/sv-directed-testbench-examples-T3.md`
- Date: 2027-01-02
- Status: complete for research; synthesis into the final brief is left to the parent.
- Scope covered: testbench anti-patterns/pitfalls; self-checking techniques; directed vs constrained-random vs UVM vs formal vs cocotb; UVM directed sequences; testbench architecture; authoritative sources.
- Citation convention: `[n]` refers to the numbered source list/evidence table below. Claims marked **inference** are reasoned from cited sources or from standard SystemVerilog semantics, not directly quoted.
- Local repo: `tb/tb_baud_rate_gen.sv` and `tb/tb_uart_tx.sv` were not examined here (not part of the T3 brief).

## Evidence table / source list

| # | Source (author, year) | URL | Access status | Key use / claim | Type / confidence |
|---|---|---|---|---|---|
| 1 | IEEE Std 1800-2023, *IEEE Standard for SystemVerilog* (IEEE, 2023) | https://standards.ieee.org/ieee/1800/7743/ (local PDF: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`) | Read directly via `pdftotext` (clauses 6.5, 9.2.2.2/9.2.2.4, 16.3, 16.5, 20.2, 20.10, 21.6, 23.11, 24.3–24.4) | Assertions, severity tasks, plusargs, bind, program/clocking race rules, multi-driver semantics | Primary standard / high |
| 2 | Janick Bergeron, *Writing Testbenches using SystemVerilog* (Springer, 2006) | http://www.r-5.org/files/books/computers/hw-layers/hardware/verification/Janick_Bergeron-Writing_Testbenches_using_SystemVerilog-EN.pdf | Read directly (PDF; third-party copy, title page and copyright match Springer 2006) | Waveform-only checking, self-checking testbenches, hard-coded responses, data tagging, reference models, scoreboarding | Textbook / high |
| 3 | Clifford E. Cummings & Arturo Salz, *SystemVerilog Event Regions, Race Avoidance & Guidelines* (SNUG Boston 2006, Rev 1.2) | http://staff.ustc.edu.cn/~wyu0725/FPGA/snug_collection/Clifford%20E.%20Cummings'%20Paper/04.SystemVerilog/2006-SystemVerilog%20Event%20Regions,Race%20Avoidance%20&%20Guidelines.pdf | Read directly (PDF; university mirror) | Simulation-induced races, arbitrary event ordering, race-avoidance guidelines | Conference paper / high |
| 4 | Kevin Johnston & Jonathan Bromley, *Taming Testbench Timing: Time's Up for Clocking Block Confusion* (SNUG Austin 2012 Best Paper; Verilab) | https://www.verilab.com/post/snug-austin-2012-best-paper-taming-testbench-timing-times-up-for-clocking-block-confusion ; PDF: https://cdn.prod.website-files.com/63f4bb21bd5303fe472ad00e/64958c5c4f777e440b2ba235_paper51_taming_tb_timing_FINAL_fixes.pdf | Read directly (page + PDF) | Clocking blocks are error-prone; 11 concrete usage guidelines | Conference paper / high |
| 5 | Stuart Sutherland & Don Mills, *Standard Gotchas: Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know* (SNUG Boston 2006) | https://sutherland-hdl.com/papers/2006-SNUG-Boston_standard_gotchas_paper.pdf | Read directly (PDF) | Event-trigger race at time 0; `#0` is not a reliable fix; blocking assignments in sequential blocks; virtual-method and testbench gotchas | Conference paper / high |
| 6 | Stu Sutherland, *SystemVerilog Assertions and Assertion Planning* (tutorial, Austin TX, 2015-09-09) | https://sutherland-hdl.com/papers/2015-DVClub-Austin_SVA-tutorial_and_SVA-planning.pdf | Read directly (PDF) | Immediate vs concurrent assertion trade-offs; bind; only concurrent assertions can be directly bound; embedded vs bound assertions | Tutorial slides / high |
| 7 | Clifford E. Cummings, *SystemVerilog Assertions – Bindfiles & Best Known Practices for Simple SVA Usage* (2016; DVCon-hosted slides) | https://dvcon-proceedings.org/wp-content/uploads/SW_5A_2_SVA_BindFiles.pdf | Read directly (PDF) | Bindfile practice, 10 SVA guidelines, labels, concurrent vs immediate, binding to all module instances | Conference slides / high |
| 8 | Dave Rich, *Are Program Blocks Necessary?* (Verification Horizons blog, 2009-05-07; Siemens EDA) | https://blogs.sw.siemens.com/verificationhorizons/2009/05/07/programblocks/ | Read directly | Program blocks do not prevent testbench races; redundant with clocking blocks; false sense of security; legacy scheduling problems | Expert vendor blog / high for opinion, explicitly opinionated |
| 9 | Clifford E. Cummings, *uvmtb_template Files – An Efficient & Rapid Way To Create UVM Testbenches* (SNUG Silicon Valley 2025) | https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf | Read directly (PDF) | Drive stimulus 10–20% after the active edge; "program block mistake"; `top.sv` is a module | Conference paper / high for opinion |
| 10 | Doulos, *UVM Verification Primer* | https://www.doulos.com/knowhow/systemverilog/uvm/uvm-verification-primer | Read directly | Start with simple directed tests for bring-up, then constrained-random; directed/highly constrained tests too narrow alone | Training vendor guide / high |
| 11 | Doulos, *Coverage-Driven Verification Methodology* | https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-deeper-explanations/coverage-driven-verification-methodology/ | Read directly | Self-checking is critical; failed tests must not contribute to coverage; directed tests for hard-to-reach holes | Training vendor guide / high |
| 12 | Doulos, *Summary of the Easier UVM Coding Guidelines* | https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-coding-guidelines/summary-of-the-easier-uvm-coding-guidelines/ | Read directly | UVM coding/layout/messaging/objection guidelines; prefer modules over program blocks; generate clocks/resets in modules and never in programs | Training vendor checklist / high |
| 13 | Doulos, *Testbench Automation and Constraints Tutorial* | https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/testbench-automation-and-constraints-tutorial/ | Read directly | Directed, random and directed-random paradigms; SV supports all three | Training vendor guide / high |
| 14 | Accellera, *UVM 1.2 User's Guide* (2015-10-08) | https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf | Read directly (PDF) | UVM architecture (testbench/test/env/agent/sequencer/sequence/scoreboard), sequences/start, assertions + data checkers | Standard guide / high |
| 15 | Accellera/Verification Academy, *UVM 1.2 Class Reference: uvm_root* | https://verificationacademy.com/verification-methodology-reference/uvm/docs_1.2/html/files/base/uvm_root-svh.html | Read directly | `set_timeout`: absolute simulation-time limit before a FATAL; `+UVM_TIMEOUT`; `UVM_DEFAULT_TIMEOUT` | Standard API doc / high |
| 16 | Verification Academy forum, *Testbench Timeout* (thread 50276, May 2025) | https://verificationacademy.com/forums/t/testbench-timeout/50276 | Read directly | Per-sequence timeout using fork + `#1ms` + `uvm_fatal`; protection-fork/disable-fork refinement | Practitioner forum / medium |
| 17 | Verification Academy forum, *UVM Simulation is not ending* (thread 50422, June 2025) | https://verificationacademy.com/forums/t/uvm-simulation-is-not-ending/50422 | Read directly | Global timeout, `uvm_heartbeat`, per-test timeouts, scoreboard end-of-test checking, CI hang problem | Practitioner forum / medium-high (dave_59 answers) |
| 18 | Verification Academy forum, *Heartbeat Monitor Vs Watchdog timer* (thread 36808, Nov 2019) | https://verificationacademy.com/forums/t/heartbeat-monitor-vs-watchdog-timer/36808 | Read directly | Watchdog = simulation-time budget before fatal; heartbeat = watchdog plus activity check | Practitioner forum / medium-high (dave_59) |
| 19 | Verification Academy forum, *Global timeout value* (thread 34115, Feb 2018) | https://verificationacademy.com/forums/t/global-timeout-value/34115 | Read directly | UVM global timeout, `+UVM_TIMEOUT`, `set_timeout`; forum claims default 9200 s | Practitioner forum / medium (default value not independently verified) |
| 20 | Verilator docs, *Input Languages* (devel, footer 5.055, 2026) | https://www.verilator.org/guide/latest/languages.html | Read directly | Supported keywords incl. `program`, `$fatal/$error/$warning/$info`, `$test$plusargs/$value$plusargs`; `--timing` requirements; bind/assertion/class limitations | Official simulator docs / high |
| 21 | Verilator docs, *Errors and Warnings* | https://www.verilator.org/guide/latest/warnings.html | Read directly | `MULTIDRIVEN` warning; `MULTIDRIVENPROC` legal SV but usually synthesis error | Official simulator docs / high |
| 22 | Siemens EDA, *Questa SIM Command Reference Manual v2024.2* | https://ww1.microchip.com/downloads/aemDocuments/documents/FPGA/swdocs/questasim/questa_sim_ref_2024_2.pdf | Read directly (PDF; Microchip-hosted Questa manual) | `assertion fail -action {continue|break|exit}`; continue is default | Vendor manual / high |
| 23 | cocotb docs, *Welcome to cocotb* | https://docs.cocotb.org/en/stable/index.html | Read directly | Python coroutine-based cosimulation testbench; lower testbench overhead; reuse and randomized testing encouraged | Official project docs / high |
| 24 | cocotb docs, *Writing Testbenches* | https://docs.cocotb.org/en/stable/writing_testbenches.html | Read directly | Tests pass/fail via assertions/exceptions; `expect_fail`/`expect_error`; reset coroutine example; task cleanup | Official project docs / high |
| 25 | cocotb docs, *Library Reference* | https://docs.cocotb.org/en/stable/library_reference.html | Read directly | `cocotb.test(timeout_time=..., timeout_unit=...)` for deadlock protection; `with_timeout`; `SimTimeoutError`; `expect_fail` semantics | Official project docs / high |
| 26 | Nicolae Tusinschi, *Understanding Formal Verification* (Siemens Verification Horizons, 2024-09-05) | https://blogs.sw.siemens.com/verificationhorizons/2024/09/05/understanding-formal-verification/ | Read directly | Simulation covers specific scenarios; formal analyzes all possible states/input combinations; constrained by resources, applied selectively | Vendor technical article / medium-high |
| 27 | Google, *Verilog Style Guide* (Google Style Guides) | https://google.github.io/styleguide/verilogguide.html | Read directly | "Avoid Magic Numbers": use symbolically named constants (`localparam`); example `StartFrameDelimiter` | Corporate style guide / high |
| 28 | Pavona, *SystemVerilog Coding Style Guide for Design Verification* (adapted from lowRISC DV Coding Style Guide, CC BY 4.0) | https://docs.pavona.org/book/doc/contributing/style_guides/dv_coding_style.html | Read directly | DV structure/naming, DV_CHECK_* macros, end-of-test FIFO/queue checks, DV_SPINWAIT, bind to module not instance | Secondary style guide / medium |
| 29 | ChipVerify, *How to execute sequences via start( )* | https://chipverify.com/uvm/how-to-execute-sequences-via-start-method | Read directly | `start()` is a task; calls `pre_start`, optional `pre_body`, `body()`, optional `post_body`, `post_start`; returns when sequence finishes | Tutorial site / medium (consistent with UVM docs) |
| 30 | Verification Academy forum, *How to change random seed using command line parameter* (thread 27767, 2012) | https://verificationacademy.com/forums/t/how-to-change-random-seed-using-command-line-parameter/27767 | Read directly | Simulator seeding is tool-dependent; Questa `-sv_seed value|random`, prints seed for replay | Practitioner forum / medium-high (dave_59) |
| 31 | Verification Academy forum, *Back pressure check in scoreboard* (thread 37214, Feb 2020) | https://verificationacademy.com/forums/t/back-pressure-check-in-scoreboard/37214 | Read directly | Backpressure checks better done with assertions or transaction counting than scoreboard; example of valid & ~ready | Practitioner forum / medium |
| 32 | Verification Academy forum, *Verifying reset* (thread 39285, July 2021) | https://verificationacademy.com/forums/t/verifying-reset/39285 | Read directly | Check all resettable components/outputs reach reset state; reset belongs to functional interfaces; assertions can check reset signal; special reset phase not strictly required | Practitioner forum / medium |
| 33 | ARM, *AMBA 4 AXI4-Stream Protocol Specification v1.0* (ARM IHI 0051A, 2010) | https://documentation-service.arm.com/static/60d5e2510320e92fa40b4788?token= | Read directly (PDF; tokenized URL may expire) | Handshake: transfer when TVALID and TREADY asserted; master must not wait for TREADY to assert TVALID; TVALID and payload must remain stable until handshake | Primary protocol spec / high |
| 34 | Cadence, *Overview of Verilog System Tasks & related Xcelium TCL Commands* (RAK, 2024-06-13) | https://support1.cadence.com/public/docs/content/20513613.html | Landing page only; full document not available in the fetched view (`View Full Content` gated) | Not used for detailed claims (access blocked) | Vendor doc landing / low |
| 35 | Kurt Takara, *Reset Verification in SoC Designs* (Verification Horizons, Dec 2017) | https://verificationacademy.com/verification-horizons/december-2017-volume-13-issue-3/reset-verification-in-soc-designs/ | Abstract/tags only; full text members-only | Abstract: reset distribution/synchronization complexity; verifying reset under all modes is a significant challenge | Vendor article abstract / low |

## Findings tied to pitfalls and checklist

### 1. Race conditions and simulator-ordering dependence

- IEEE 1800-2023 [1, 24.4] identifies two major sources of nondeterminism: active events are processed in arbitrary order, and statements without time-control constructs in behavioral blocks do not execute as one event. From a testbench perspective, the standard says these are unimportant details when the testbench works at a cycle abstraction and samples stable/steady-state values.
- IEEE 1800-2023 [1, 24.4]: reading design values exclusively through clocking blocks whose clocks are design signals makes program code insensitive to read-write races, and program execution is scheduled in the Reactive region after design events (including clocks driven by NBA). However, simply sampling inputs (or using nonzero input skew) only addresses a single clocking block; with multiple clocks, the arbitrary order of overlapping/simultaneous clocks remains a potential race source.
- Cummings & Salz [3] explain that simulation-induced races are artifacts of event-driven simulation: same-time events are serialized by the simulator, and the language permits arbitrary region ordering while each implementation exhibits some order. Code can therefore appear to pass because of a particular simulator's ordering. Their race-avoidance guidelines are directed primarily at RTL but establish the underlying scheduling model that testbench code must respect.
- Sutherland & Mills [5] document a concrete testbench-style race: an event triggered at time 0 can be missed if the triggering `initial` runs before the waiting `always @(event)` process starts; the classic `#0` fix is itself unreliable (the paper says `#0` does not truly guarantee execution after all statements in a time step and recommends avoiding it). SystemVerilog's nonblocking event trigger and other synchronization mechanisms are offered as more predictable alternatives.
- **Pitfall:** testbench behavior depending on active-region ordering, on `#0` ordering, or on "drive at `@(posedge clk)` then hope it wins." **Do instead:** use clocking blocks with defined input sampling and output skews (IEEE 24.4 [1]; Verilab guidelines [4]; Cummings 2025 [9] recommends driving stimulus 10–20% after the active edge via the interface clocking block).
- **Inference from [1, 4, 9]:** fixed `#delay`-based synchronisation is fragile when clock period, DUT latency, or gate-level delays change; synchronize to the clocking event and let the clocking block apply skew. Do not treat `#delay` as a substitute for handshake/protocol waits.

### 2. Clocking-block misuse

Verilab [4] calls clocking blocks "surprisingly error-prone" despite years of use and gives 11 guidelines (read directly in the PDF):

1. Access only clockvars through a clocking block; never access the underlying clocking signals directly.
2. Synchronize to the clocking block's named clock event, not the raw clock event.
3. Write output clockvars with the clocking drive operator `<=`, never simple `=`.
4. Use `input #1step` unless there is a special reason otherwise (consistent with SVA sampling).
5. Use non-zero output skews (clearer waveforms; gate-level clock delays).
6. Never use `input #0`.
7. Avoid edge specifiers to determine clocking-block skew.
8. If a signal is driven by multiple clocking-block outputs (e.g., DDR), that signal should be a variable.
9. Declare clocking blocks in interfaces; expose them and related asynchronous signals through a modport; use a virtual interface to that modport in verification code.
10. Establish testbench-relative directions with the clocking block; do not add raw signals to a testbench-facing modport.
11. Access through a virtual interface variable pointing to the modport, using the three-part name `vif.cb.clockvar`.

Doulos's Easier UVM checklist [12] independently recommends clocking blocks inside a SystemVerilog interface and modports to force their use from UVM classes. Cummings [9] emphasizes that clocking-block input/output directions are from the testbench's point of view (testbench outputs drive DUT inputs), and that note is a common source of mistakes.

### 3. Missing self-checks / "print-and-pray" / waveform inspection

- Bergeron [2, pp. 220–224, 292–293] is blunt: visually inspecting simulation results is not an acceptable long-term correctness strategy; the intellectual process used to spot errors in waveforms must be coded into the testbench so it can declare success/failure autonomously. He also critiques waveform comparison: a "golden" waveform set is rarely truly golden, and waveforms are the wrong abstraction level.
- Bergeron [2, p. 293] lists typical correctness criteria to check: data transformation, data ordering, protocol correctness, data losses, and design state.
- Bergeron [2, p. 293] recommends assertions for design/interface-level properties and behavioral testbench code for higher-level data transformation, ordering, and end-to-end response checking, because the property language is not well suited to high-level checking.
- UVM 1.2 User's Guide [14, §4.9] states that a scoreboard is "a crucial element of a self-checking environment," and [14, §4.8] describes two auto-checking mechanisms: assertions (signal-level timing) and data checkers (overall device correctness).
- Doulos [11] warns that functional coverage is only meaningful with checking: "A feature can only be considered covered when the design works correctly: Failed tests should not contribute toward the cumulative coverage record." It calls self-checking environments critical and lists checks at multiple levels (interface assertions, end-to-end scoreboards, checks integrated with coverage).
- **Pitfall:** a directed test whose only output is `$display`/waveforms and whose pass/fail is decided by an engineer reading logs. **Do instead:** code expected behavior, assert/compare automatically, print a machine-readable verdict, and make the simulator exit non-zero on failure where the regression flow supports it.

### 4. Hard-coded magic numbers and hard-coded responses

- Google's Verilog style guide [27] explicitly says to avoid magic numbers and use symbolically named constants (e.g., `localparam logic [DataWidthBits-1:0] StartFrameDelimiter = 8'hD5;`) rather than repeating unnamed literals; obvious constants like `+ 1` for a counter are exempted.
- Doulos's Easier UVM summary [12] also calls for uppercase_underscore names for user-defined constants/parameters and for test behavior to be configurable from the command line rather than baked into code.
- Bergeron [2, pp. 293–296] addresses a related anti-pattern, the "hard-coded response" self-check: it only works for a known configuration/input stream, so it is applicable only to directed testcases; the response-checking code must be replicated per testcase, and errors outside the targeted feature can slip through. He presents data tagging, transfer functions, reference models, and scoreboarding as alternatives that scale better.
- **Inference from [2, 27]:** hard-coded expected values are acceptable in a small directed smoke test, but the literals should still be named and the test should say which feature it checks. As soon as multiple tests share a DUT or configuration changes, a reference model/scoreboard avoids duplicating and subtly diverging expected values.

### 5. Infinite/hanging waits and missing timeouts

- UVM's `uvm_root::set_timeout()` sets an absolute simulation-time limit; exceeding it raises a FATAL timeout [15]. The same page documents `+UVM_TIMEOUT` as the command-line override and `UVM_DEFAULT_TIMEOUT` as the default macro [15]. A forum answer states the default is 9200 s [19]; that specific number is a forum claim and was not independently verified in the UVM 1.2 guide.
- Verification Academy threads document the practical pattern for a stuck sequence: fork the sequence with a timeout branch that calls `uvm_fatal`, `join_any`, then `disable fork` (wrapped in a protection fork so unrelated forked threads are not killed) [16, 17]. A global timeout protects the whole run, but a per-operation timeout makes the failing operation obvious in logs [16].
- dave_59 recommends ending the test when sequences complete, using drain time to let in-flight transactions finish, and having the scoreboard check that all expected transactions arrived; `uvm_heartbeat` is an alternative when progress can be defined as activity over a period [17, 18]. Another reply summed up practical safeguards: global timeout, periodic progress messages, `uvm_heartbeat`, and localized watchdogs around points of interest that are reset by expected activity [17].
- One experienced participant cautions that a timeout is only a guard, not a fix: it is worth diagnosing the underlying objection or testbench logic defect that caused the hang [17]. Another notes that heartbeat/watchdog checks must be tailored to each interface, because a continuously-active interface can mask a hung one [17].
- cocotb has a built-in test timeout for deadlock protection: `@cocotb.test(timeout_time=..., timeout_unit=...)`; its docs say the test timeout is intended for deadlock protection and recommend `with_timeout` for general-purpose timeout mechanisms [25]. On expiry, cocotb raises `SimTimeoutError` and the test fails [25].
- IEEE [1, 20.10] defines `$fatal` as a run-time fatal error that terminates simulation with an error code (implicit `$finish`), whereas `$error` only generates a run-time error. Questa's default assertion-failure action is `continue`; `break` and `exit` must be requested [22].
- **Inference from [1, 15, 22, 25]:** a timeout process based on waiting for a clock edge or transaction event can itself hang if the clock or traffic stops, so the top-level watchdog should consume simulation time (a delay or simulator-level timeout). Logs/CI must check error counts or exit status, because `$error` and assertion failures do not necessarily end simulation or return failure.

### 6. `program` vs module, multiple drivers, and shared signal ownership

**Program blocks:**
- IEEE 1800-2023 [1, 24.3–24.4] defines the program construct for testbench use, with reactive-region scheduling and restrictions on what it can contain; the standard's stated main benefit is race-free testbench/design interaction when clocking blocks are used.
- Dave Rich [8] argues that a program block by itself only addresses two DUT race classes that a clocking block already covers, does nothing to prevent races inside the testbench, and creates a false sense of security; he lists additional problems with legacy BFMs whose scheduling shifts from active to reactive, mixed design/verification code, surprise simulation exit when the program thread ends, and added scheduling complexity.
- Cummings [9] is more absolute: "The SystemVerilog program keyword 'enhancement' was a mistake"; its only advantage over a module was applying stimulus on the active clock edge, "WHICH YOU SHOULD NEVER DO"; he recommends quitting program blocks in all testbenches and driving stimulus 10–20% after the active edge.
- Doulos's Easier UVM checklist [12] says: generate clocks and resets in a SystemVerilog module, never in a UVM class or a SystemVerilog program, and "Use SystemVerilog modules in preference to SystemVerilog programs."
- Verilator's current language documentation lists `program` among supported keywords [20]; it does not state the reactive-region caveats on the page inspected. **Caveat:** practitioners targeting Verilator should verify scheduling against the tool version in use; the documentation also notes timing and class support are partial (see §8).

**Multiple drivers:**
- IEEE [1, 6.5]: nets may have one or more continuous drivers whose values are resolved by the net type; variables may be written by one or more procedural statements, and "the last write determines the value." That makes multiple procedural drivers on a variable legal in general but order-dependent and race-prone.
- IEEE [1, 9.2.2.2, 9.2.2.4]: variables assigned in an `always_comb`/`always_ff` procedure have restrictions on assignments by other processes.
- Verilator [21] warns `MULTIDRIVEN` when a variable written in `always_ff`/`always_comb` is also written by another process; `MULTIDRIVENPROC` flags plain `always` blocks driving the same variable and notes it is legal SystemVerilog but typically a synthesis error because hardware cannot have two sequential drivers.
- Verilab guideline 8 [4]: if a signal is driven by more than one clocking-block output (e.g., DDR), declare it as a variable so the clocking drive operators can assign it.
- **Inference:** in a testbench, define one owner per driven signal (one driver process or one clocking-block output per signal; use clocking-block `output` direction per [4]) and avoid writing the same variable from both a driver and a test/task. For DUT nets, deliberately model resolved multi-driver buses as nets (e.g., `wire`/`tri`), not as variables.

### 7. Testbench coding standards and structure

- Doulos Easier UVM guidelines [12] (read as a checklist) include: one agent per interface with canonical sequencer/driver/monitor; checking and coverage in external checkers/scoreboards/subscribers connected via analysis ports; test classes configure/factory-override rather than generate stimulus directly; messaging through `uvm_info`/`uvm_error`/etc. rather than `$display`; thoughtful verbosity/severity; objections raised/dropped with a descriptive second argument; clock/reset generation in modules; clocking blocks in interfaces with modports.
- UVM 1.2 User's Guide [14, §1.1] gives the canonical architecture: the UVM testbench instantiates the DUT and UVM Test; the test creates the environment, configures it, and applies stimulus via sequences; the environment groups agents/scoreboards; an agent groups a sequencer, driver, and monitor; the monitor converts pin activity to transactions; the scoreboard receives transactions through analysis ports and compares expected vs actual (reference model/predictor). This is a useful template even for directed testbenches: interface/monitor/checker separation is not exclusive to UVM.
- Pavona's DV style guide [28] (adapted from the lowRISC DV style guide) adds concrete DV coding rules: sufficiently named top-level `tb.sv`; per-interface directory/packages; `DV_CHECK_*` macros instead of hand-written compare/report; end-of-test FIFO/queue-empty checks (`DV_EOT_PRINT_*`) in `check_phase`; `DV_SPINWAIT` for timeout-isolated waits; bind SVA modules to RTL modules rather than specific instances for reusability. Its license is CC BY 4.0 and it is secondary guidance, not a standard.
- Sutherland & Mills [5] demonstrate why some common testbench constructs are gotchas (e.g., event-trigger races, `#0`); avoid relying on informal ordering conventions and use defined synchronization.
- **Inference:** for a small standalone directed testbench without UVM, the same architecture can be implemented more cheaply: `tb_top` module + DUT + interface with clocking block; stimulus tasks; a monitor/scoreboard process fed by sampled clocking-block inputs; bound SVA checkers; a watchdog; plusargs for configuration.

### 8. Tool support caveats (simulator docs)

- Verilator [20]: `program` is listed as supported; `$fatal`, `$error`, `$warning`, `$info` and `$test$plusargs`/`$value$plusargs` are listed as supported. `$value$plusargs`/`$test$plusargs` require the C++/SystemC wrapper to call `VerilatedContext::commandArgs(argc, argv)` before use, or use `--binary`/`--main`. Bind supports only a target module name, not an instance path. Assertions are "partially" supported. Classes are limited but in active development. Timing controls require `--timing` (C++20 coroutine-capable compiler, e.g., Clang 5+/GCC 10+); without it many timing constructs error or are ignored. Warning `MULTIDRIVEN`/`MULTIDRIVENPROC` as above [21].
- Questa [22]: `assertion fail -action {continue|break|exit}`; default is `continue`, so assertion failure logging does not by itself stop simulation. `-limit` can disable an assertion after N failures.
- Cadence Xcelium [34]: the RAK landing page was readable, but the full document was not available in the fetched view (`View Full Content` was gated); no Xcelium-specific behavior claims are made here.
- cocotb [23–25]: runs as a coroutine-based Python testbench co-simulating with a supported simulator; tests are Python coroutines that pass/fail by assertion or exception, with decorator options `expect_fail`, `expect_error`, `skip`, and `timeout_time`/`timeout_unit`.
- **Access limitation:** no VCS manual was read directly; a third-party copy surfaced in search only (`https://studylib.net/doc/28607901/vcs-user-guide-2019`) and was intentionally excluded. Do not make VCS-specific claims (e.g., `-exitstatus` codes) without checking the installed VCS manual.

## Self-checking techniques: concrete patterns with citations

All code below is **illustrative** (written for this note from the cited principles; not copied verbatim from a single source). Compile/simulator syntax details were not run here.

### Pattern A — Clocking block interface and module top (sampling/driving discipline)

Sources: IEEE 24.4 [1]; Verilab guidelines 1–11 [4]; Cummings 2025 [9]; Doulos Easier UVM [12].

```systemverilog
interface dut_if(input logic clk);
  logic rst_n;
  logic req, ack;
  logic [7:0] data;

  clocking cb @(posedge clk);
    default input #1step output #1ns;  // choose a non-zero output skew (e.g. 10-20% period)
    input  ack, data;                  // DUT outputs sampled by TB
    output req;                        // DUT input driven by TB
  endclocking
endinterface

module tb_top;
  localparam time CLK_HALF = 5ns;
  logic clk = 1'b0;
  always #CLK_HALF clk = ~clk;         // clocks/resets belong in a module, not a program/class

  dut_if vif(clk);
  dut u_dut(.clk(clk), .rst_n(vif.rst_n), .req(vif.req),
            .ack(vif.ack), .data(vif.data));

  initial begin
    vif.rst_n = 1'b0;
    vif.cb.req <= 1'b0;                // output clockvar via clocking drive operator
    repeat (4) @(vif.cb);
    vif.rst_n <= 1'b1;
    // ...
  end
endmodule
```

Notes: clocking-block inputs/outputs are testbench-relative [4, 9]; wait on `vif.cb` (clocking event), not raw `@(posedge clk)`; never use `input #0` [4].

### Pattern B — Watchdog and per-operation timeout

Sources: `uvm_root::set_timeout()` / `+UVM_TIMEOUT` [15]; `$fatal` terminates with an error code [1, 20.10]; per-sequence fork pattern [16]; progress/heartbeat caveats [17, 18]; cocotb timeout decorator [25].

```systemverilog
localparam time MAX_SIM_TIME = 10ms;
localparam int  OP_TIMEOUT_NS = 2000;

// Global, simulation-time watchdog (independent of clocks/traffic)
initial begin
  #MAX_SIM_TIME;
  $fatal(1, "WATCHDOG: simulation exceeded %0t", MAX_SIM_TIME);
end

// In UVM, prefer the standard mechanism:
// initial uvm_root::get().set_timeout(MAX_SIM_TIME);
// or run with +UVM_TIMEOUT=10000000 (time units per simulator docs)

// Per-operation timeout around a blocking sequence (adapted from [16])
fork
  begin : protect_one_op
    fork
      seq.start(m_seqr);
      begin
        #OP_TIMEOUT_NS * 1ns;
        `uvm_fatal(get_name(), "sequence timeout")
      end
    join_any
    disable fork;                     // kill whichever branch lost
  end
join
```

For a plain-SV directed test, the same fork/join_any/disable fork structure works with `$fatal` in the timeout branch. **Inference:** the watchdog must not depend on a clock edge or handshake that may itself be dead.

### Pattern C — Reference model / scoreboard with end-of-test drain

Sources: Bergeron scoreboard definition and data structures [2, pp. 300–302]; UVM scoreboard concept [14, §4.9]; end-of-test queue checks [17, 28]; 4-state mismatch checking / X handling via assertions [1, 16.3].

```systemverilog
typedef struct packed { logic [7:0] data; logic last; } item_t;
item_t expected_q[$];
int unsigned errors = 0;

function automatic item_t reference_model(item_t in);
  item_t out;
  out.data = in.data ^ 8'hA5;         // stand-in for the spec's transformation
  out.last = in.last;
  return out;
endfunction

function void sb_sent(item_t in);
  expected_q.push_back(reference_model(in));
endfunction

function void sb_observed(item_t act);
  item_t exp;
  if (expected_q.size() == 0) begin
    errors++;
    $error("SB: unexpected observed item %p", act);
    return;
  end
  exp = expected_q.pop_front();
  if (act !== exp) begin            // case inequality flags X/Z mismatches too
    errors++;
    $error("SB: mismatch exp=%p act=%p", exp, act);
  end
endfunction

function void sb_end_of_test();
  if (expected_q.size() != 0) begin
    errors++;
    $error("SB: %0d expected items never observed", expected_q.size());
  end
  if (errors != 0) $fatal(1, "TEST FAILED: %0d scoreboard errors", errors);
  else             $display("TEST PASSED");
endfunction
```

Notes: Bergeron's scoreboard is the expected-data data structure, with a queue when ordering matters and associative arrays/lookup when order is not deterministic [2]. At end of simulation, leftover expected items indicate lost data, which may or may not be an error depending on the spec [2]. The UVM implementation packages the same idea as `uvm_scoreboard` fed by monitor analysis ports [14].

### Pattern D — Immediate assertion in procedural checking

Sources: IEEE immediate assertions [1, 16.3]; Sutherland pros/cons [6]; default fail action `$error` [1, 20.10].

```systemverilog
// After sampling via the clocking block in a test/checker task
assert (vif.cb.ack === expected_ack)
  else $error("ack mismatch: exp=%b act=%b at %0t", expected_ack, vif.cb.ack, $time);

// Fatal variant for invariants that make continuing pointless
if ($isunknown(vif.cb.data))
  $fatal(1, "data is X/Z after reset");
```

Sutherland [6] summarizes immediate assertions as easy to write, close to the checked code, able to check asynchronous values between clock edges, but unable to bind directly, harder to disable during reset/low power, and requiring ordinary good practices to avoid races. Concurrent assertions are cycle-based, bindable, and simulation/formal friendly, but cannot detect intra-cycle glitches [6].

### Pattern E — Concurrent assertions bound as a checker module

Sources: IEEE concurrent assertions/sampling [1, 16.5]; bind [1, 23.11]; Sutherland only-concurrent-can-bind and embedded-vs-bound trade-offs [6]; Cummings bindfile guidelines [7]; AXI4-Stream handshake rules [33]; Verilator bind/assertion limitations [20].

```systemverilog
module valid_ready_sva #(parameter int MAX_STALL = 64) (
  input logic clk, rst_n,
  input logic valid, ready,
  input logic [31:0] data
);
  a_valid_held: assert property (
    @(posedge clk) disable iff (!rst_n)
    (valid && !ready) |-> ##1 valid
  ) else $error("valid dropped before handshake");

  a_payload_stable: assert property (
    @(posedge clk) disable iff (!rst_n)
    (valid && !ready) |-> ##1 $stable(data)
  ) else $error("payload changed while stalled");

  a_eventual_handshake: assert property (
    @(posedge clk) disable iff (!rst_n)
    valid |-> ##[0:MAX_STALL] ready
  ) else $error("no handshake within %0d cycles", MAX_STALL);
endmodule

// Bind by module type so every instance is checked; avoids RTL edits and instance-path coupling
bind dut valid_ready_sva u_valid_ready_sva (
  .clk(clk), .rst_n(rst_n), .valid(valid), .ready(ready), .data(data)
);
```

Guidance:
- Prefer binding checker modules from verification files: Cummings recommends bindfiles, binding to all DUT modules rather than specific instances, descriptive labels, and avoiding `$error`/`$display` in assertion action blocks (use labels for debug) [7]. Pavona similarly recommends binding to the RTL module type for reusability [28].
- IEEE [1, 23.11]: bind can instantiate a module, interface, program, or checker into a target module/interface scope or specific instance without modifying the target code; a browser example binds a program, but bind supports checker/module/interface/program instantiations.
- Sutherland [6]: only concurrent assertions can be directly bound into other modules; immediate assertions cannot.
- IEEE [1, 16.5]: concurrent assertion expressions use sampled values (Preponed region) and are evaluated in the Observed region; the clocking event should be glitch-free and transition once per time step, otherwise behavior is undefined.
- Tool caveats: Verilator supports only bind to a target module name, not an instance path, and assertions are partially supported [20]; Questa's default assertion-fail action is `continue` [22]; verify simulator behavior in CI.

### Pattern F — Plusargs for seed and configuration

Sources: IEEE 21.6 [1]; Verilator plusargs wrapper requirement [20]; tool-dependent seed switches and logging [30]; `srandom`/`$urandom` seeding [1, 18.13].

```systemverilog
int unsigned seed;
string test_name;

initial begin
  seed = 1;                              // default before reading plusargs
  test_name = "smoke";
  if ($value$plusargs("SEED=%d", seed)) ;       // variable unchanged if absent [1]
  if ($value$plusargs("TEST=%s", test_name)) ;  // %s is a valid format [1]
  void'($urandom(seed));                 // seed the process RNG (IEEE 18.13.1)
  $display("[TB] test=%s seed=%0d time=%0t", test_name, seed, $time);
  // ... dispatch on test_name ...
end
```

Notes: `$test$plusargs` performs prefix matching against command-line plusargs [1]; `$value$plusargs` parses the remainder per format string [1]. Simulator-level seeding switches are tool-dependent (e.g., Questa `-sv_seed value|random`) [30]; log both the test name and seed. For Verilator, the wrapper must pass `argc/argv` via `VerilatedContext::commandArgs` or use `--binary`/`--main` [20].

### Pattern G — UVM directed sequence and test

Sources: UVM architecture and sequences [14, §1.1, §3.10.3]; `start()` behavior and objections guidance [12, 29]; clocking/module-top guidance [12].

```systemverilog
class smoke_seq extends uvm_sequence #(bus_item);
  `uvm_object_utils(smoke_seq)
  function new(string name = "smoke_seq"); super.new(name); endfunction
  task body();
    bus_item req = bus_item::type_id::create("req");
    start_item(req);
    req.addr = 'h10;
    req.data = 'hA5;
    finish_item(req);
  endtask
endclass

class smoke_test extends uvm_test;
  `uvm_component_utils(smoke_test)
  bus_env env;
  function new(string name, uvm_component parent); super.new(name, parent); endfunction
  function void build_phase(uvm_phase phase);
    super.build_phase(phase);
    env = bus_env::type_id::create("env", this);
  endfunction
  task run_phase(uvm_phase phase);
    smoke_seq seq = smoke_seq::type_id::create("seq");
    phase.raise_objection(this);
    seq.start(env.agent.sequencer);
    phase.drop_objection(this);
  endtask
endclass
```

Facts from sources: UVM Test applies stimulus by invoking sequences through the environment to the DUT [14, §1.1.2]; a sequence is an object containing stimulus-generating behavior, not part of the component hierarchy [14, §1.1.7]; sequencers do not start anything by default—`start()` must be called, either manually or via a `uvm_config_db` phase-based default sequence [14, §3.10.3]. `start()` is a task that returns when the sequence finishes and calls `pre_start`, optionally `pre_body`, `body()`, optionally `post_body`, then `post_start` [29]. Raise/drop an objection around `start()` so the run phase does not end early (consistent with [12, 17, 29]). A directed UVM test is still a UVM test with a deterministic sequence—UVM does not imply random stimulus.

### Pattern H — cocotb expected-fail / timeout

```python
@cocotb.test(timeout_time=100, timeout_unit="us")   # deadlock protection [25]
async def test_invalid_frame_rejected(dut):
    await reset_dut(dut.rst_n)
    drive_frame(dut, bad_crc=True)
    assert dut.err.value == 1, "DUT must flag invalid frame"

@cocotb.test(expect_fail=True)   # known-failing regression entry; runner counts as pass [24, 25]
async def test_known_bug_repro(dut):
    ...
```

Sources: cocotb tests are Python coroutines; pass/fail is determined by assertions/exceptions [24]; `expect_fail` makes a functional-check failure count as a pass, and `expect_error` handles expected exceptions [24, 25]. `timeout_time`/`timeout_unit` protects against deadlock and raises `SimTimeoutError` [25]. The docs encourage reuse and randomized testing for larger testbenches [23].

## Methodology placement

| Approach | What it is good at | Limits / trade-offs | Key sources |
|---|---|---|---|
| **Directed standalone SV testbench** (module top + interface + tasks/checkers) | Bring-up, reset, basic transactions, must-hit scenarios, deterministic reproduction, small designs with manageable scenario lists | Narrow coverage if used alone; risk of hard-coded expected responses that miss unexpected interactions; stimulus values tied to test author's assumptions; maintenance grows with number of configurations | Doulos UVM Primer [10] (start with simple directed tests for bring-up, then random); Doulos CDV [11] (directed tests for hard-to-reach holes); Bergeron [2] (hard-coded response limits); Doulos constraints [13] (SV supports directed, random, directed-random) |
| **Constrained-random (SV/UVM)** | Broad state-space exploration, parallel regression throughput, coverage-driven closure; constraints enforce legal stimulus | Requires complete self-checking and coverage model before it is trustworthy; coverage holes remain; much engineering effort moves from writing tests to checkers/coverage | Doulos UVM Primer [10]; Doulos CDV [11]; Doulos constraints [13] |
| **UVM with directed sequences** | Reusable agent/sequencer/monitor/scoreboard architecture, standard phasing/factory/config, same infrastructure runs directed and random tests; directed sequences pin exact scenarios | More infrastructure/boilerplate than a one-off directed TB; requires following conventions; objection/timeout discipline still needed | UVM 1.2 User's Guide [14]; ChipVerify start() [29]; Doulos Easier UVM [12]; Verification Academy timeouts [16, 17] |
| **Formal verification** | Exhaustive analysis of all possible states/input combinations for written properties, under assumptions; good complement to simulation; shares concurrent SVA with simulation | Resource/state-space limits mean not every assertion can be fully proven; needs properties/assumptions; formal typically applied selectively to critical blocks while simulation covers the rest | Siemens/Tusinschi [26]; Sutherland concurrent-assertion pros [6] |
| **cocotb (Python)** | Lower overhead to create testbenches, Python ecosystem, coroutine concurrency for reset/parallel stimulus, simulator-agnostic co-simulation, reuse/randomized testing encouraged; built-in test timeout and expected-fail decorators | Requires a supported simulator and Python toolchain; testbench benefits/syntax differ from SV/UVM; no claim here of performance parity (not measured) | cocotb docs [23–25] |
| **Hybrid (recommended default)** | Directed tests for bring-up and hard-to-reach cases; constrained-random for breadth; assertions bound to interfaces sharing simulation/formal; coverage only counts when self-checking | Needs discipline: checkers first, coverage model, timeouts/watchdogs, clear pass/fail contract | Doulos UVM Primer [10]; Doulos CDV [11]; Siemens formal [26]; UVM guide [14] |

Additional placement notes:
- UVM is orthogonal to stimulus style: directed tests are written as sequences with deterministic content and started from tests [14, 29]. The UVM guide's test applies stimulus via sequences, and the environment provides agents/scoreboards [14, §1.1].
- Doulos [11] gives the coverage-driven sequence explicitly: create verification plan, create coverage model, debug env/checkers/coverage, run tests with multiple random seeds until coverage flattens, annotate results, close holes with modified constraints, analyze unverified features, and "Run directed tests for particularly hard-to-reach coverage holes."
- Doulos [10]: start with simple directed (non-random) tests to bring up the design, then move to fully random tests, then constrain/shape random stimulus for corner cases; pure random is nonsensical and needs constraints to make it legal; directed/highly constrained tests are too narrow for overall coverage.
- Doulos [13]: directed testing uses specific data values and can miss error classes; random testing may need long runs; directed-random controls randomness with constraints and also uses functional coverage to check adequacy. SystemVerilog supports all three.
- Bergeron [2, pp. 297–299]: reference models are rarely available; transfer functions approximate expected behavior and are not golden by definition; scoreboarding holds expected data for comparison. This is a reminder that the checking component itself must be validated/tested (also implied by Doulos [11]: "checkers should be complete and debugged before starting" coverage runs).

## Anti-pattern → replacement checklist

| # | Anti-pattern / pitfall | Replacement / check | Sources |
|---|---|---|---|
| 1 | Driving or sampling DUT signals directly on the active clock edge | Drive through interface clocking block with nonzero output skew (e.g., 10–20% hold); sample with `input #1step`; wait on clocking event | [1, 4, 9] |
| 2 | Accessing raw signals instead of clockvars, using `=` on clocking outputs, `input #0`, raw clock event waits | Follow Verilab guidelines 1–11 | [4] |
| 3 | Relying on `#0`, event-trigger order, or simulator event ordering | Use defined synchronization/SVA/clocking; avoid `#0`; use nonblocking event triggers where needed | [1, 3, 5] |
| 4 | Program block for new testbenches or clock/reset generation | Module-based top + interface/clocking block; module-based UVM top; avoid program blocks unless legacy/justified | [8, 9, 12] |
| 5 | Waveform/log inspection as the pass criterion | Automated assertions, scoreboards/reference models, pass/fail verdict; waveforms only for debug | [2, 11, 14] |
| 6 | Print-only test with no final verdict or non-zero exit | Count errors; print `TEST PASSED/FAILED`; use `$fatal`/simulator error count/exit status in CI | [1, 2, 15, 22] |
| 7 | Infinite wait, missing timeout | Global simulation-time watchdog; per-operation timeout with fork/disable fork; `uvm_heartbeat` or cocotb `timeout_time` where applicable | [15, 16, 17, 18, 25] |
| 8 | Hard-coded magic numbers/delays and hard-coded responses | Named `localparam` constants; plusargs/config for test parameters; reference model/scoreboard/data tagging; keep hard-coded response only for small directed tests | [1, 2, 12, 27] |
| 9 | Multiple procedural drivers on one variable/signal | One owner/driver per signal; use nets only for resolved buses; watch Verilator `MULTIDRIVEN`; DDR multi-output case per Verilab #8 | [1, 4, 21] |
| 10 | Only happy-path tests | Include reset tests, negative/invalid-input tests, backpressure/stall tests, boundary values; check DUT rejects bad input per spec and runner handles expected failures | [2, 24, 25, 31, 32, 33] |
| 11 | Skipping checks because coverage is high | Coverage only counts with self-checking; debug checkers first; do not count failed tests | [11, 14] |
| 12 | Bind every checker to a specific hierarchical instance / inline SVA in RTL | Bind checker module to module type from verification files; descriptive labels; avoid action-block messages when labels suffice | [6, 7, 28] |
| 13 | Assuming all simulators support full SV/UVM/SVA | Check tool docs/portability: Verilator partial assertions/class/bind-to-module-only/plusargs wrapper; Questa assertion default continue | [20, 21, 22] |
| 14 | Random seed not reproducible / not logged | Set seed explicitly; log seed and test name; use plusargs or tool seed switch; default values before `$value$plusargs` | [1, 30] |
| 15 | Signals/labels only visible via waveform; no traceability | Report macros with IDs/verbosities; plusargs for verbosity; concise logs for regression and detailed logs on failure | [12, 14] |

## Reset and backpressure test notes (for the checklist)

- **Reset:** Verification Academy [32] says what to verify is that all resettable components/modules actually reset, not merely that the reset signal toggles; reset belongs to functional interfaces and is normally handled by the interface's driver; assertions can check reset-signal behavior, and a dedicated reset phase is not strictly required. The article abstract [35] notes reset distribution/synchronization is complex and verifying reset across all modes of operation is a significant challenge (full article is members-only). cocotb's writing guide shows a simple reset coroutine driving reset low for a duration then high, run either blocking or concurrently [24]. **Checklist:** assert reset, hold for a defined interval, check outputs/state reach the reset values, deassert synchronously (per protocol/tool guidance), verify recovery and operation; add a mid-operation reset test if the spec allows it. (Mid-operation reset is standard practice; marked inference from [32, 35] because the gated article body was not read.)
- **Backpressure:** ARM AXI4-Stream [33] defines transfer on `TVALID && TREADY`; the master must not wait for `TREADY` before asserting `TVALID`; once `TVALID` is asserted it must remain asserted until handshake; data/control must remain unchanged while stalled. Verification Academy [31] suggests backpressure checks are better handled with assertions or transaction counters than with a scoreboard alone (e.g., count outstanding transactions / detect `valid && !ready` at the limit). **Checklist:** generate stalls (fixed, random, long), verify handshake stability and eventual progress, count accepted/emitted transactions, ensure no loss/duplication/reordering, and add watchdog for stall-never-ending. The SVA in Pattern E is the concrete protocol-check pattern.

## Caveats, conflicts, and unresolved points

1. **Program block: standard vs practitioner opinion.** IEEE 1800-2023 defines `program` as a legal testbench construct and describes its reactive-region benefit with clocking blocks [1, 24.3–24.4]. However, Dave Rich [8] and Cummings [9] argue against using it in new testbenches, and Doulos's UVM guidance [12] recommends modules. Verilator lists `program` as supported syntax [20]. Treat the anti-program guidance as strong practitioner consensus/opinion, not a language deprecation; legacy code or deliberately simple tests targeting a known simulator may still use it.
2. **Clocking blocks are recommended but are themselves a known source of bugs.** IEEE [1] calls clocking blocks key to race-free testbench interaction, while Johnston & Bromley [4] document 11 common mistakes and call their use "surprisingly error-prone." The resolution is disciplined adherence to the guidelines, not avoiding clocking blocks.
3. **Immediate vs concurrent assertions.** Sutherland [6] and Cummings [7] recommend concurrent assertions for design SVA and note immediate assertions cannot be bound; Sutherland nevertheless lists immediate assertions as useful for asynchronous between-edge checks, and IEEE [1, 16.3] defines them for procedural code. The conflict is a style/context split, not a universal ban: immediate in procedural TB checks, concurrent/bound for clocked protocol and design properties.
4. **Hard-coded expected values vs reference models.** Bergeron [2] says hard-coded response checking is only suitable for directed tests and can miss unexpected interactions; reference models "rarely exist" and transfer functions are not golden by definition. For small directed tests with a simple spec, hard-coded expectations are acceptable if named and scoped to the tested feature; for larger designs, validate the reference model/scoreboard itself.
5. **`$error` vs `$fatal` and CI failure detection.** IEEE [1, 20.10] makes `$error` a run-time error without requiring simulation termination; Questa's assertion-fail default is `continue` [22]. A regression flow that only greps for "TEST PASSED" can miss `$error`s; a flow that relies on process exit status must verify that the simulator was configured to return non-zero (Questa `-action exit`/assertion fail action; VCS specifics not verified here). Use `$fatal` for unrecoverable failures and/or configure tool error-exit behavior.
6. **Timeout values/tool defaults.** `uvm_root::set_timeout()` is documented [15], but the reported default 9200 s comes from a forum reply [19] and was not cross-checked in the UVM 1.2 User's Guide. Always set an explicit timeout matched to the test's expected duration; do not rely on defaults. Per-thread timeouts in UVM are often implemented with `fork`/`disable fork` [16], which requires care not to kill unrelated child threads (hence the protection fork).
7. **Simulator coverage varies.** Verilator's documented limitations (bind only to module name, partial assertions, limited class support, `--timing` requirement, plusargs wrapper requirement) [20, 21] mean an example/testbench may be portable in intent but not directly runnable on every tool. Questa's assertion actions and options are vendor-specific [22]; Xcelium docs were inaccessible [34]; VCS docs were not read. No claim is made that the illustrative code compiles as-is on any specific tool.
8. **Forum-source quality.** Verification Academy answers from dave_59 are widely used practitioner guidance, but threads are still informal; treat them as secondary (medium confidence) where they conflict with the standard or vendor documentation. Low-authority/undated SEO sites surfaced in search (e.g., DenseChip, ASIC Point, VLSI Mentor, interface-silicon blogs) were not used for evidence claims.
9. **Cocotb/framework trade-offs not benchmarked.** The placement table describes documented features and intent [23–25]; no independent performance/scale study was found or evaluated, so claims like "lower overhead" are the project's own documentation.
10. **Reset details.** The main Verification Horizons reset article is members-only; the reset checklist therefore rests on a forum answer [32], the abstract [35], the cocotb reset example [24], and standard protocol reasoning (inference).
11. **Search truncation.** Several early multi-query `web_search` calls had their output truncated by the host's context-mode and could not be paged with the tools available in this session. Those queries are still listed below for completeness, and the important ones were re-run as single-query searches. No evidence claim rests on a truncated result alone.

## Exact search queries used

Web search queries issued (in order; `web_search` with `includeContent: false` unless noted; providers used: exa and openai):

1. `SystemVerilog testbench race conditions sampling clock edge delay anti-pattern self-checking`
2. `SystemVerilog directed testbench self-checking scoreboard golden reference model best practices`
3. `SystemVerilog testbench watchdog timeout $fatal assertion bind`
4. `directed test vs constrained random UVM when to use directed tests verification`
5. `UVM directed sequence test how to write directed tests UVM`
6. `SystemVerilog directed testbench vs cocotb vs formal verification tradeoffs`
7. `SystemVerilog testbench race condition clocking block sampling avoid #delay`
8. `SystemVerilog testbench race clocking block`
9. `self-checking SystemVerilog testbench best practices scoreboard`
10. `SystemVerilog testbench timeout watchdog $fatal $finish`
11. `site:verificationacademy.com testbench timeout watchdog $fatal`
12. `site:verificationacademy.com directed test vs constrained random`
13. `site:verificationacademy.com self-checking testbench scoreboard`
14. `Clifford Cummings SNUG SystemVerilog testbench paper self-checking`
15. `Stuart Sutherland SystemVerilog testbench race condition paper`
16. `Doulos SystemVerilog testbench guidelines self-checking`
17. `site:verificationacademy.com testbench timeout watchdog`
18. `site:verificationacademy.com directed test constrained random`
19. `Clifford Cummings SNUG SystemVerilog testbench paper`
20. `Doulos SystemVerilog testbench self-checking guidelines`
21. `Stuart Sutherland SystemVerilog testbench paper SNUG`
22. `directed testing vs constrained random verification when to use directed tests`
23. `SystemVerilog assertion bind SVA bind statement verification academy`
24. `SystemVerilog plusargs $value$plusargs random seed testbench`
25. `site:verificationacademy.com "directed" "constrained random" test`
26. `UVM start sequence directed test sequence body`
27. `Verilator $fatal $error system tasks documentation`
28. `cocotb documentation introduction when to use cocotb testbench Python`
29. `SystemVerilog bind assertion verification academy best practice`
30. `SystemVerilog multiple drivers wire logic error verification academy`
31. `formal verification vs simulation when to use formal verification`
32. `SystemVerilog testbench anti-patterns hard-coded delays magic numbers`
33. `SystemVerilog negative test expect error testbench checking`
34. `immediate vs concurrent assertions SystemVerilog when to use verification academy`
35. `Sutherland SystemVerilog coding guidelines paper testbench`
36. `Verilator MULTIDRIVEN warning multiple drivers documentation`
37. `systemverilog reset test verify reset behavior testbench verification academy`
38. `SystemVerilog backpressure test random stall ready valid verification`
39. `Xcelium $fatal $error system task Cadence documentation`
40. `site:verificationacademy.com backpressure ready valid stall testbench`
41. `site:verificationacademy.com +ntb_random_seed seed`
42. `SystemVerilog testbench coding guidelines magic numbers hard-coded delays localparam`
43. `cocotb test timeout_time timeout_unit documentation`
44. `site:verificationacademy.com/forums directed test constrained random`
45. `SystemVerilog +ntb_random_seed UVM seed command line`
46. `uvm_root set_timeout UVM 1.2 class reference`
47. `Synopsys VCS $fatal $error exit status simulation documentation`
48. `Siemens Questa $fatal simulation system task documentation`
49. `ARM AMBA AXI4-Stream protocol specification TVALID TREADY handshake pdf`

Direct fetches/reads (for reproducibility; `curl` + `lynx -dump` for HTML, `pdftotext -layout` for PDFs, or local `pdftotext` for IEEE 1800-2023):

- IEEE 1800-2023 local PDF `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`
- Verilator docs `languages.html`, `warnings.html` (also `exe_verilator.html` downloaded, not used for claims)
- Sutherland `2006-SNUG-Boston_standard_gotchas_paper.pdf`, `2015-DVClub-Austin_SVA-tutorial_and_SVA-planning.pdf`
- Cummings 2006 event-regions PDF; Cummings 2025 `uvmtb_template` PDF; DVCon `SW_5A_2_SVA_BindFiles.pdf`
- Verilab article page and `paper51_taming_tb_timing_FINAL_fixes.pdf`
- Bergeron *Writing Testbenches using SystemVerilog* PDF (r-5.org copy)
- Accellera `uvm_users_guide_1.2.pdf`; Verification Academy `uvm_root-svh.html`; ChipVerify `/uvm/how-to-execute-sequences-via-start-method`
- Doulos pages: `easy-testbench-speedups` (downloaded, not used for claims), `uvm-verification-primer`, `coverage-driven-verification-methodology`, `testbench-automation-and-constraints-tutorial`, `summary-of-the-easier-uvm-coding-guidelines`
- Siemens Verification Horizons: Dave Rich program-block post; `understanding-formal-verification`
- Verification Academy threads 50276, 50422, 36808, 34115, 27767, 37214, 39285 (plus reset article page)
- Questa SIM Command Reference v2024.2 PDF (Microchip-hosted); Cadence RAK landing page 20513613
- cocotb docs: `index.html`, `writing_testbenches.html`, `library_reference.html`
- Google Verilog style guide; Pavona DV coding style page; ARM AMBA 4 AXI4-Stream PDF

## Access failures and limitations

- `https://www.chipverify.com/uvm/uvm-sequences` returned a 404 page ("Oops! that page cannot be found"). Used the linked page `/uvm/how-to-execute-sequences-via-start-method` instead.
- Cadence support RAK `https://support1.cadence.com/public/docs/content/20513613.html`: public landing page fetched, but the full document was not available in the fetched view (`View Full Content` gated). No Xcelium-specific claims made.
- Verification Academy *Reset Verification in SoC Designs* article: full content is members-only; only abstract and tags were visible. No body details used.
- VCS User Guide: no first-party copy was fetched; a third-party copy at `https://studylib.net/doc/28607901/vcs-user-guide-2019` appeared in search results but was not read/used. VCS exit-status details remain unverified.
- Questa 2026.1 User Manual not downloaded; the 2024.2 Command Reference PDF was used for the `assertion fail` command behavior.
- Early multi-query `web_search` calls returned truncated outputs in the host context viewer and could not be fully re-opened with the available tools; single-query reruns were used. Their queries are listed above.
- No paid simulation run or compilation of the illustrative code was performed; code patterns are untested excerpts synthesized from the cited rules and must be compiled by the implementation stage.

## Coverage status

- **Done:** authoritative standard clauses for assertions, severity tasks, plusargs, bind, program/clocking semantics, and multi-driver semantics read directly from local IEEE 1800-2023; Bergeron textbook chapters on self-checking and scoreboarding read directly; SNUG/tutorial papers on clocking blocks, race avoidance, SVA/bindfiles, and UVM template read directly; Doulos UVM/verification guides, UVM 1.2 guide, Verilator docs, cocotb docs, Questa command reference, Google and Pavona style guides, ARM AXI4-Stream spec read directly; Verification Academy threads on timeouts, heartbeat, seeding, backpressure, and reset read directly.
- **Uncertain / blocked:** Xcelium full docs (login), Verification Horizons reset article body (members-only), VCS manual (not fetched), Questa 2026.1 manual (not fetched; 2024.2 command reference used), exact UVM default timeout value (forum claim only), independent performance comparison of cocotb vs SV/UVM (not found), and compilation/portability of the illustrative code snippets (not run).
- **Not covered by T3:** concrete public example repositories and local UART testbenches (allocated to T1/T2 / parent synthesis).
