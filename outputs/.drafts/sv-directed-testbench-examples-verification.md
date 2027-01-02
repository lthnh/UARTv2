# Verification: `outputs/.drafts/sv-directed-testbench-examples-cited.md`

Date: 2027-01-02
Mode: verification pass (evidence integrity, not peer review)
Candidate: `outputs/.drafts/sv-directed-testbench-examples-cited.md` (355 lines, 58 numbered sources)

## Summary

I re-checked the candidate's factual claims against the cited primary sources: the local IEEE 1800-2023 PDF, the pinned GitHub commits, the cited PDFs (Cummings 2025; Verilab 2012; Gotcha 2007; Cummings & Salz 2006; UVM 1.2 Guide), local textbook PDFs (Bergeron, VMM, Spear & Tumbush), live vendor/tool docs (Questa, Verilator, Doulos, Cocotb, UVM class reference, SVA papers), all 60 URLs in the Sources list, and Crossref/OpenAlex metadata. I also read the local host-repo files cited as [58].

Most code observations and quotes reproduce exactly. No fatal issue was found. Two MAJOR evidence problems remain: (1) the "simulation-time watchdog" recommendation cites two examples that do not contain one, and (2) the executive summary claims coverage points recur across "real public repositories" when none of the inspected example files contains functional coverage. Several minor citation, snippet-fidelity, and process-note overstatements are listed below.

## Strengths (verified evidence)

- **IEEE 1800-2023 claims reproduce.** `$fatal` is defined as generating "a run-time fatal error, which terminates the simulation with an error code"; `$error` "shall generate a run-time error" (§20.10). Default clocking skews ("default input skew is 1step and default output skew is 0") and `#1step` sampling match. Race text matches: active events are processed in arbitrary order; statements without time controls "do not execute as one event" (§24.4). The one wording difference is "atomically" vs "as one event" (paraphrase, acceptable).
- **Questa claim verified.** The *Questa SIM Command Reference Manual v2024.2* `assertion fail` entry states `continue — (default) No action taken`. [6]
- **Verilator claims verified.** Language page: `Bind` "only supports bind to a target module name, not to an instance path"; `Class` support "is limited"; `Assertions` are "partially" supported; timing controls without `--timing`/`--no-timing` raise NEEDTIMINGOPT; `$test$plusargs`/`$value$plusargs` require the wrapper to call `commandArgs`. Warnings page documents `MULTIDRIVEN`. [4, 5]
- **PULP AXI-Lite snippet reproduced line-for-line** (including `32'hFEEDC0DE`, `"Unexpected result"`, `test_failed[0]++`); end-of-test prints per-master counts and calls `$fatal(1, ...)` after the `wait (&end_of_sim)` barrier, then `$stop()`; no timeout exists in the file. [34] Interfaces/modports [35] and `axi_lite_rand_master` `TA`/`TT` parameters [36] verified.
- **PULP CDC example reproduces.** Queue `expected_q`, `$isunknown` checks on handshake/data, `TIMEOUT_CYCLES` loops around `send_word`/`wait_scoreboard_empty`/`wait_src_ready`/`wait_dst_valid`, printed derived seed, named scenarios, final check on `num_errors` and `expected_q.size()`, `$fatal(1, ...)`. [37] (Exception noted in W1: these are cycle-counted waits, not a simulation-time watchdog.)
- **CVA6 excerpt reproduced exactly** (`task automatic check_match`, `#1`, `$fatal(1, "%s: expected page_offset_matches=%0b, got %0b", ...)`); SPDX `Apache-2.0 WITH SHL-2.0`; 219-line file. [38]
- **SVUnit APB example reproduced.** `setup`/`teardown`, `SVTEST(...)` named tests, `FAIL_IF`, `write_wo_psel` and `write_wo_write` negative tests that check memory is not corrupted; no timeout in the file. [39] Substance of the license is Apache-2.0 (file is `LICENSE.txt`; see W7).
- **Register-interface example reproduced.** `$error` checks on `error`/`data`, single address/value, ends `$stop()`, no timeout. [40] Header is Solderpad 0.51.
- **VeeR excerpt reproduced.** `MAX_CYCLES` watchdog prints `TEST_FAILED` then `$fatal` (or `$finish` under `TB_SILENT_FAIL`), `$value$plusargs` for program/mem-signature/mailbox, `[SVA] ... else $fatal(1, ...)` assertions; file is 5,676 lines. [41, 42]
- **lowRISC UART-16550 claims verified.** `directed_c` pins exactly the 8 bytes shown; main vseq has `csr_wr(LCR/DLL/DLM)` and `csr_rd(...)`; base vseq `poll_lsr` contains a `uvm_fatal` on timeout; `tb.sv` asserts (`ASSERT_KNOWN`, `ASSERT`); README says verbatim "The design for this IP is incomplete and the RTL will change significantly. This IP is also not well verified."; LICENSE is Apache-2.0; 0 stars. [43–47]
- **Personal UART testbench verified.** 1 star, no license, monitor/queue scoreboard/bit-time-based checks, directed scenarios (`send_back_to_back`, `send_start_while_busy`, `reset_mid_frame`), watchdog `#(BIT_TIME * 10 * 100); $fatal(1, "UART TX SIMULATION TIMEOUT")`, and a failure path that prints "UART TX VERIFICATION FAILED" then `$finish`. [48]
- **Other UART findings verified.** alexforencich file is a `$from_myhdl`/`$to_myhdl` wrapper and `tb/test_uart_tx.py` exists; ZipCPU tree at the pinned commit has no `.sv` files and `bench/formal/*.sby` plus `bench/cpp/uartsim.cpp`; PULP `apb_uart`/`apb_uart_sv` HEAD trees have no testbench files; ibex `tb_cs_registers.sv` calls DPI and drives clock/reset; freecores header is LGPL-2.1-or-later (2000–2004), latest commit 2004-11-22. [49–57]
- **Quotes/facts from books/PDFs reproduced:** Bergeron quotes ("The stimulus is manually crafted...", "Never trust a testbench...", UART parity error-injection example); VMM "all symptoms of failures can be verified at all times", Recommendation 2-26, Rule 2-17, Recommendation 2-25 end-of-test conditions; Spear & Tumbush "The last few bugs may only be found with directed tests, but the vast majority of bugs will be found with random tests..."; Cummings 2025 ("you will be reinventing the wheel", "UVM is SystemVerilog Verification", program block "was a mistake", 10–20% drive delay, `Tdrive`); Verilab Guidelines #1–#11; Gotcha 2007 static-task/watchdog and `@(cb)` not `@(posedge cb)`; UVM guide "pass thru sequence ... without randomizing it", `+UVM_TESTNAME`, `uvm_root::set_timeout`; Cocotb `timeout_time`/`expect_fail`/`expect_error`; Doulos directed-first, start-from-randomization, modules/clock-reset guidance, coverage/checking statements; Dave Rich program-block redundancy; formal-verification selective application. [1, 2, 3, 7, 9–15, 18–22]
- **URL and DOI checks.** 59 of 60 URLs in the Sources list returned HTTP 200 on 2027-01-02 with a normal HTTP client; only `https://standards.ieee.org/ieee/1800/7743/` returned 403 to curl (see W10). Crossref/OpenAlex titles and years match for all three DOI cross-checks (VMM OpenAlex 2005-12-29, Crossref 2006, matching the note).
- **Local context [58] verified.** `tb/tb_baud_rate_gen.sv` has immediate `assert ... else $error` checks on expected clocks and ends with `$finish`; `tb/tb_uart_tx.sv` is only a DUT instantiation.

## Weaknesses (verification findings)

### FATAL

None.

### MAJOR

- **[W1] MAJOR — "simulation-time watchdog" cites examples that do not contain one.** Section 5 item 6 says: "Use per-operation timeout loops (`TIMEOUT_CYCLES`) and a global simulation-time watchdog that does not depend on the DUT clock continuing [29, 37, 41]." The anti-pattern table repeats "[29, 37]" for "Watchdog that consumes simulation time (delay or simulator timeout)", and Section 1.6 says "plain SystemVerilog testbenches need an equivalent watchdog plus per-operation timeout loops [27, 37]."
  - `pulp-platform/common_cells` `cc_cdc_2phase_tb.sv` [37] has **no global watchdog** and **no simulation-time timeout**: every bounded wait is a `for (i=0; i<TIMEOUT_CYCLES; i++) @(posedge ...)` loop (or a `repeat` cycled wait). Its clocks are generated in the testbench (`forever #(tck_src/2)`), so these loops do fire if the DUT core stalls but they are cycle-counted, not simulation-time.
  - `Cores-VeeR-EL2` `tb_top.sv` [41] implements `cycleCnt <= cycleCnt+1` in `always @(negedge core_clk or negedge rst_l)`, then `if (cycleCnt == MAX_CYCLES)` prints `TEST_FAILED` and calls `$fatal`. It is a cycle-count watchdog on the testbench clock, not a simulation-time watchdog.
  - The one true simulation-time watchdog in the surveyed examples is in [48] (`initial begin #(BIT_TIME * 10 * 100); $fatal(1, ...); end`), yet [48] is not cited in this recommendation. The recommendation itself is sound (and [29] may discuss it), but the cited evidence does not establish it. Fix: cite [48] for the `#delay` watchdog, cite [37] only for per-operation bounds, and cite [41] only as a cycle-count watchdog, or add a source that explicitly prescribes a simulation-time watchdog.
  - Related overstatement: "every wait has a bounded timeout loop" [37] (executive summary and table row 2) is not literal — `wait_src_cycles`/`wait_dst_cycles` are fixed `repeat` waits, and the critical waits are only bounded because the testbench-generated clocks keep running.

- **[W2] MAJOR — Executive-summary convergence claim overstates the repository evidence (functional coverage).** Line 7: "Across textbooks, practitioner papers, and real public repositories, the same qualities recur: ... **coverage points proving the test still exercises its target** [9, 22], and **negative/error-injection tests** [9, 34, 39]."
  - I grepped all seven inspected example files (AXI-Lite, common_cells, CVA6, SVUnit APB, register_interface, VeeR, personal UART) for `covergroup`/`coverpoint`/`cover property`: **0 matches in all seven**. The only coverage statement in the examples is the AXI-Lite header's code-coverage target ("branch coverage to 96.25%"), which is code coverage, not the functional-coverage points Bergeron [9] and Doulos [22] recommend. No example in the survey embodies this quality, so it does not "recur across ... real public repositories".
  - Negative/error-injection is present in 2 of 7 files (AXI-Lite [34], SVUnit [39]) plus the textbook [9]; that is a weaker "recurrence" than the sentence implies.
  - Fix: scope the sentence ("textbooks and methodology guides recommend ...; none of the surveyed repository examples implements functional coverage") or drop it from the "recur" list. This matters because the deliverable's bottom line recommends "prove coverage" as if examples support it.

### MINOR

- **[W3] MINOR — Two PDF code snippets are not faithful to the cited source, while the verification note claims code examples were verified.**
  - The Verilab snippet (lines 130–143) prints `clocking passive_cb @(posedge CLOCK);`; the paper (Code Example 8-1) has `default clocking passive_cb @(posedge CLOCK);`. The `default` keyword is what gives the interface's concurrent assertion its clock; dropping it changes the semantics and the snippet as printed is not equivalent to the cited example. [14]
  - The Cummings snippet (lines 152–158) omits the signal declarations (`logic [15:0] dout, din; logic rst_n;`) and `` `include "CYCLE.sv" `` from the paper's Example 2; as printed the snippet would not compile. [13]
  - The note "Code examples were verified against the pinned-commit file contents" is true for the GitHub examples but not for these two PDF-derived snippets. Mark them as abridged or restore the source text.

- **[W4] MINOR — "lists 11 clocking-block guidelines" followed by only 8 items.** Line 56 enumerates 8 rules while saying the paper "lists 11"; Guidelines #7 (avoid edge specifiers to determine skew) and #8 (multi-driven clocking outputs need a variable) are omitted, and #10's restriction ("Do not add the raw signals to a testbench-facing interface's modport") is compressed into "expose them through modports". The paper does list 11, so the claim is true, but the colon list reads as exhaustive. Fix: say "includes" or list all 11.

- **[W5] MINOR — CVA6 "config-derived constants instead of magic numbers" is overstated.** Table row 3 and the executive summary describe the CVA6 testbench as deriving constants from "the real configuration". In the file, `SAME_ADDRESS = 12'h000`, `SAME_BLOCK_OTHER_WORD = 12'h008`, `NEXT_BLOCK = 12'h010` are hard-coded literals for a selected 16-byte-line configuration; the configuration dependency is enforced only by runtime `$fatal` precondition checks (`Cfg.DCACHE_LINE_WIDTH != 128`, `Cfg.DCACHE_OFFSET_WIDTH != 4`), and `BASE_ADDR = 'h1000` is also a literal. Widths/types (`Cfg.PLEN`, typedefs) are config-derived. Fix: "named localparams with runtime precondition checks on the selected configuration" rather than "config-derived constants". [38]

- **[W6] MINOR — ibex characterization is reductive.** "lowRISC/ibex checks registers through C++/DPI models; its SV file `tb_cs_registers.sv` is a clock/reset harness [53]." The SV file is the Verilator-facing harness around the DPI register driver/monitor: it generates/selects clock and reset, instantiates `ibex_cs_registers`, calls `env_dpi`/`reg_dpi`/`rst_dpi`, drives CSR inputs with NBAs, and exports `test_passed_o`. Also the cited file does not contain the C++ register model itself (only calls to DPI), so the C++ side is asserted but not directly cited. Fix: "SV harness that clocks/resets the DUT and invokes the C++/DPI register driver and monitor; the C++ checker itself is not shown in the cited file."

- **[W7] MINOR — SVUnit license filename.** "(Apache-2.0, per repository LICENSE) [39]" — at the pinned commit the file is `LICENSE.txt`, not `LICENSE`; content is Apache-2.0. The cited URL is the testbench, not the license. Fix wording or cite the license file.

- **[W8] MINOR — `freecores/uart16550` "Verilog-2001" not evidenced by [54, 55].** The cited testbench header shows LGPL-2.1-or-later and copyright 2000–2004; it does not declare Verilog-2001 conformance. "Verilog (not SystemVerilog)" is directly supported; "Verilog-2001" is an inference. Fix or cite a file that states the language revision.

- **[W9] MINOR — Quote accuracy for VMM.** Section 1.2 quotes an "independent checker can 'verify all symptoms of failures at all times' [10]". The VMM text is: "By separating the checking from the stimulus, all symptoms of failures can be verified at all times." The fragment in quotation marks reorders wording. (The substance is correct.) Use the exact wording or drop the quotation marks.

- **[W10] MINOR — Process-note overclaims.** (a) "matched title and first author in both Crossref and OpenAlex" [line 345]: Crossref's record for `10.1007/b135575` contains the title but **no author field**; first-author matching holds only in OpenAlex. (b) "Every URL in this list was fetched with `fetch_content` on 2027-01-02 and returned content (HTTP 200)" vs "the IEEE landing page was reachable on re-check (HTTP 200...)": a direct curl (with browser UA) to `https://standards.ieee.org/ieee/1800/7743/` returned **403** on 2027-01-02, so the 200 is fetch-tool-dependent and not reproducible with an ordinary HTTP client. (c) "all code observations come from static reading at pinned commits" (Section 6) should exclude the PDF-derived snippets. These are verification/process descriptions, not findings about the subject, but they should be accurate.

- **[W11] MINOR — Overstated or slightly overreaching phrasing.**
  - "This is strong practitioner consensus" (modules vs `program`, line 59): supported by three practitioner sources ([13], [18], [21]) plus the observed examples, but no adoption data exists; "consensus among the practitioner sources cited here" is the defensible claim.
  - "Reputable UART projects use UVM ..., cocotb ..., C++/Verilator plus formal ..., or ship no testbench at all [43–52, 54–57]" (lines 16, 261): this is a generalization from the six UART repositories sampled (T2 notes several discovery searches were truncated and the search was not systematic). Scope it to "the reputable UART projects surveyed here". "No reputable ... was found" is fine because it is search-scoped; "reputable" is undefined.
  - "conflicts with Doulos/VMM/Spear guidance that lightweight directed testbenches are appropriate for bring-up and small blocks [10, 11, 20, 21]": [21] (Easier UVM) says to start from randomization and keep directed sequences as one choice; [11] says the last few bugs may need directed tests; neither directly endorses "lightweight directed testbenches for small blocks". [20] (directed tests to bring up) and [10] (trivial tests) carry that claim.
  - Table row 8's "prints FAILED then `$finish` (exit status 0)" states a simulator-dependent exit code as fact. Section 1.6 appropriately says "may exit with status 0"; no simulator was run (Section 6). See Q1.

## Single-source / unverified critical claims

- **CI exit-status chain (`$finish`/`$stop` → status 0)** is the critical premise behind "false-pass-proof" advice. IEEE 1800-2023 §20.2 describes `$finish`/`$stop` as exiting/suspending without specifying the process exit status; the "error code" language applies to `$fatal` (§20.10). Questa's `assertion fail` default `continue` concerns SVA assertion directives, not `$finish`/`$stop` exit status. The claim is plausible and hedged ("may"), but rests on [1, 6] plus unstated tool behavior and was not tested. It should either cite first-party documentation for exit-code semantics or carry an explicit "simulator-dependent, verify in your flow" qualifier wherever stated (including table row 8).
- **Simulation-time watchdog (W1)** — cited support is missing; [37] and [41] do not demonstrate it.
- **UART negative finding** — rests on one researcher's repository survey with partially truncated searches (per T2 notes). The claim as worded ("was found") is properly bounded; the unqualified "Reputable UART projects use..." is not.
- **"Strong practitioner consensus"** — three opinion sources plus seven examples; no measured adoption.
- **Forum-thread citations [26–33]** — all eight URLs returned HTTP 200, but the thread bodies are JS-rendered and could not be read with a plain fetch; I did not independently verify the specific claims attributed to threads [26, 27, 28, 29, 30, 31, 32, 33] (e.g., the heartbeat-vs-watchdog advice behind [29]). The research log reports they were read with a web-fetch tool; that is single-source process evidence only.
- **Questa/Verilator docs** are first-party and verified; VCS/Xcelium behavior is explicitly not claimed (fine).

## Questions for Authors

- [Q1] Was the `$finish`/`$stop` exit-status behavior tested on any simulator? If not, can the table row 8 parenthetical "(exit status 0)" be changed to "may exit 0 depending on the tool" to match Section 1.6?
- [Q2] Which source was intended to support the "simulation-time watchdog" citation? Would you add [48]'s `#(BIT_TIME * 10 * 100)` watchdog and drop [37]/[41] from that specific claim?
- [Q3] Are the Verilab and Cummings snippets intentionally abridged? If not, restore `default clocking passive_cb` and the signal declarations.
- [Q4] Do you intend the executive-summary sentence "Across ... real public repositories, the same qualities recur" to include coverage points? No sampled repository contains functional coverage.
- [Q5] Should the UART-qualified "Reputable UART projects use..." be limited to the surveyed repositories?

## Verdict

**PASS WITH REVISIONS.** No fabricated sources or fatal factual errors were found; the core recommendations and almost all code/text observations reproduce at the pinned sources. The deliverable needs correction of two evidence-support problems (W1 watchdog citations; W2 coverage-recurrence claim), one unverified but hedged critical premise (exit status, S1/table row 8), and a short list of minor citation/snippet/process-note fixes. Confidence in this verification: **high** for the primary-source checks I could rerun; **medium** for the forum-thread claims and any tool-specific exit-status behavior (not independently verified).

## Revision Plan

1. **W1:** Rewrite the watchdog citations: [37] = per-operation cycle-counted bounds; [41] = cycle-count watchdog on `core_clk`; [48] = the only simulation-time (`#delay`) watchdog. Correct "every wait has a bounded timeout loop" to "the critical blocking waits have `TIMEOUT_CYCLES` bounds".
2. **W2:** Split the executive-summary "recur" sentence: keep the qualities that methodology sources state, and state explicitly that none of the surveyed examples implements functional coverage (AXI-Lite only records a branch-coverage target). Optionally add a coverage example or mark coverage as a recommended gap.
3. **S1 / W11 (exit status):** Qualify all exit-status statements as simulator-dependent and add a tool-specific citation or a note that it is untested in this survey; soften table row 8.
4. **W3:** Restore `default` in the Verilab snippet and note both PDF snippets as abridged; reword the verification note to say GitHub examples were matched to pinned files, PDF snippets were transcribed/abridged.
5. **W4–W9:** Fix the "11 guidelines" phrasing (add #7/#8 or say "includes"); correct CVA6 "config-derived" to "named localparams + runtime precondition checks"; describe ibex file accurately; correct SVUnit license filename; soften "Verilog-2001" for freecores; correct the VMM quotation.
6. **W10:** Correct the Crossref author claim (VMM record has no author field in Crossref); qualify the IEEE HTTP 200 note (curl returned 403 on 2027-01-02; 200 only via the fetch tool); scope "pinned commits" wording for PDF sources.
7. **W11:** Scope the "reputable UART projects" sentence and the "[21] lightweight directed" attribution; change "strong practitioner consensus" to "consensus among the cited practitioner sources".
8. Strip the internal "Removed Unsupported Claims" and "Verification notes" sections if this draft is promoted to the final deliverable, or move them to a provenance sidecar.

## Inline Annotations

> "Across textbooks, practitioner papers, and real public repositories, the same qualities recur: ... **coverage points proving the test still exercises its target** [9, 22], and **negative/error-injection tests** [9, 34, 39]."
**[W2] MAJOR:** None of the seven inspected example files contains `covergroup`/`coverpoint`/`cover property` (grep = 0); AXI-Lite only mentions a branch-coverage target. Functional coverage does not "recur" across the surveyed repositories; scope this to methodology sources or mark it as absent from the examples. Negative tests appear in 2/7 examples.

> "PULP `pulp-platform/common_cells` — `test/cc_cdc_2phase_tb.sv` [37]: the best self-checking mechanics. A queue scoreboard, `$isunknown` protocol checks, every wait bounded by a timeout loop, a logged reproducible seed, and a final check that both error count and leftover scoreboard entries are zero [37]."
**[W1] MAJOR:** Verified except "every wait bounded by a timeout loop": the timeout loops are cycle-counted (`for (i < TIMEOUT_CYCLES) @(posedge ...)`), `wait_src_cycles`/`wait_dst_cycles` are fixed `repeat` waits, and there is no global simulation-time watchdog.

> "Use per-operation timeout loops (`TIMEOUT_CYCLES`) and a global simulation-time watchdog that does not depend on the DUT clock continuing [29, 37, 41]."
**[W1] MAJOR:** [37] has no global watchdog and no simulation-time timeout; [41]'s `MAX_CYCLES` is `cycleCnt` incremented in `always @(negedge core_clk ...)`. The only simulation-time watchdog in the survey is [48]'s `#(BIT_TIME * 10 * 100)` initial block; cite it here or qualify the evidence.

> "| Watchdog that depends on a clock edge that may have stopped [29] | Watchdog that consumes simulation time (delay or simulator timeout) [29, 37] |"
**[W1] MAJOR:** Repeats the same citation mismatch: [37] contains no delay or simulator timeout watchdog.

> "plain SystemVerilog testbenches need an equivalent watchdog plus per-operation timeout loops [27, 37]."
**[W1] MAJOR:** [37] supplies per-operation cycle bounds, not "an equivalent [to UVM global] watchdog".

> "  clocking passive_cb @(posedge CLOCK);"
**[W3] MINOR:** The Verilab paper's Code Example 8-1 uses `default clocking passive_cb @(posedge CLOCK);`. Dropping `default` alters which clocking block clocks the concurrent assertion in the same snippet. Restore the keyword and mark the snippet as abridged.

> "Cummings' 2025 DUT interface uses the same idea with a timed output skew [13]:"
**[W3] MINOR:** The snippet that follows omits the `logic [15:0] dout, din; logic rst_n;` declarations and `` `include "CYCLE.sv" `` from Example 2 of the paper; as printed it would not compile. Mark as abridged or include the declarations.

> "lowRISC/ibex checks registers through C++/DPI models; its SV file `tb_cs_registers.sv` is a clock/reset harness [53]."
**[W6] MINOR:** The file is the SV/harness side of the DPI testbench (clock/reset + DUT instantiation + `env_dpi`/`reg_dpi` tick calls + CSR drive via NBA + `test_passed_o`); the C++ register model is not in the cited file. Characterize accordingly.

> "Small task-per-check unit TB; config-derived constants instead of magic numbers; scenario matrix; descriptive `$fatal` with expected/actual [38]"
**[W5] MINOR:** The offset constants are hard-coded (`SAME_ADDRESS = 12'h000`, `SAME_BLOCK_OTHER_WORD = 12'h008`, `NEXT_BLOCK = 12'h010`, `BASE_ADDR = 'h1000`), guarded by runtime `$fatal` precondition checks on `Cfg.DCACHE_LINE_WIDTH`/`Cfg.DCACHE_OFFSET_WIDTH`. Widths/types use `Cfg`; the offsets do not.

> "prints FAILED then `$finish` (exit status 0); uses `#delay` sampling; 1-star personal repo [48]"
**[W11] MINOR / S1:** The file does print "UART TX VERIFICATION FAILED" then `$finish` (line 297/303), and separately has a `$fatal(1)` timeout watchdog (line 309). The "(exit status 0)" is simulator-dependent and untested; Section 1.6 rightly says "may". Qualify or remove.

> "an independent checker can "verify all symptoms of failures at all times" [10]."
**[W9] MINOR:** VMM's exact text: "By separating the checking from the stimulus, all symptoms of failures can be verified at all times." Fix the quoted fragment or remove quotation marks.

> "Jonathan Bromley and Kevin Johnston's Verilab paper lists 11 clocking-block guidelines: access only clockvars, synchronize to the clocking block's event rather than raw `@(posedge clock)`, write output clockvars with `<=`, use `input #1step` unless there is a reason not to, never use `input #0`, use non-zero output skews, declare clocking blocks in interfaces and expose them through modports, and access them through `vif.cb.clockvar` [14]."
**[W4] MINOR:** The paper has 11 guidelines; the colon list gives 8 and omits #7 (avoid edge specifiers for skew) and #8 (multi-driven output signal should be a variable). Say "includes" or complete the list.

> "SVUnit — `apb_slave_unit_test.sv` (Apache-2.0, per repository LICENSE) [39]"
**[W7] MINOR:** At the pinned commit the file is `LICENSE.txt` (Apache-2.0 text verified); the cited URL is the testbench, not the license.

> "Verilog-2001, not SystemVerilog; stale (last commit 2004-11-22) [54]"
**[W8] MINOR:** The 2004 date and LGPL-2.1-or-later header are verified; "Verilog-2001" is not stated in [54, 55] (the file is Verilog, no 2001 conformance marker). Use "Verilog (not SystemVerilog)" or cite the language revision.

> "Every URL in this list was fetched with `fetch_content` on 2027-01-02 and returned content (HTTP 200)"
**[W10] MINOR:** 59/60 URLs returned HTTP 200 via curl on 2027-01-02; `https://standards.ieee.org/ieee/1800/7743/` returned 403 to curl (browser UA). The 200 is fetch-tool-specific; qualify. (The other 59 are confirmed.)

> "matched title and first author in both Crossref and OpenAlex"
**[W10] MINOR:** For `10.1007/b135575`, the Crossref record has title but no author field; first-author matching is only via OpenAlex. The other two DOIs matched in both.

> "the IEEE landing page was reachable on re-check (HTTP 200 on 2027-01-02)"
**[W10] MINOR:** Not reproducible via ordinary HTTP GET (403); see above. Clause text was verified from the local IEEE 1800-2023 PDF.

> "This is strong practitioner consensus, not language deprecation [1, 13, 18, 21]."
**[W11] MINOR:** Three practitioner sources ([13], [18], [21]) and the surveyed examples support a default; "strong consensus" implies broader adoption evidence than exists. Say "consensus among the practitioner sources cited here".

> "Reputable UART projects use UVM [43–47], cocotb [49, 50], C++/Verilator plus formal [51, 52], or ship no testbench at all [56, 57]; the historical OpenCores `uart16550` testbench is Verilog-2001 [54, 55]."
**[W11] MINOR:** Scope to "the reputable UART projects surveyed here" (six repositories; T2 notes truncated/non-systematic discovery searches). Also see W8 on "Verilog-2001".

> "It conflicts with Doulos/VMM/Spear guidance that lightweight directed testbenches are appropriate for bring-up and small blocks [10, 11, 20, 21]."
**[W11] MINOR:** [20] (directed first for bring-up) and [10] (trivial tests first) support the claim; [21] says start from randomization/directed as one choice, and [11] says the last few bugs may need directed tests, so they do not directly endorse "lightweight directed testbenches for small blocks".

## Sources

Additional sources inspected during this verification (direct URLs):

- IEEE Std 1800-2023 local PDF: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`; landing page https://standards.ieee.org/ieee/1800/7743/ (HTTP 403 to curl, 2027-01-02).
- Questa SIM Command Reference Manual v2024.2: https://ww1.microchip.com/downloads/aemDocuments/documents/FPGA/swdocs/questasim/questa_sim_ref_2024_2.pdf
- Verilator Input Languages: https://www.verilator.org/guide/latest/languages.html ; Errors and Warnings: https://www.verilator.org/guide/latest/warnings.html
- Cummings 2025: https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf
- Cummings & Salz 2006: https://rfsoc.mit.edu/6S965/_static/F24/lectures/CummingsSNUG2006Boston_SystemVerilog_Events.pdf
- Verilab 2012: https://cdn.prod.website-files.com/63f4bb21bd5303fe472ad00e/64958c5c4f777e440b2ba235_paper51_taming_tb_timing_FINAL_fixes.pdf
- Gotcha Again 2007: https://sutherland-hdl.com/papers/2007-SNUG-SanJose_gotcha_again_paper.pdf
- SVA bind paper: https://dvcon-proceedings.org/wp-content/uploads/SW_5A_2_SVA_BindFiles.pdf ; SVA tutorial: https://sutherland-hdl.com/papers/2015-DVClub-Austin_SVA-tutorial_and_SVA-planning.pdf
- UVM 1.2 User's Guide: https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf ; UVM root class reference: https://verificationacademy.com/verification-methodology-reference/uvm/docs_1.2/html/files/base/uvm_root-svh.html
- Cocotb: https://docs.cocotb.org/en/stable/writing_testbenches.html ; https://docs.cocotb.org/en/stable/library_reference.html
- Doulos: https://www.doulos.com/knowhow/systemverilog/uvm/uvm-verification-primer ; https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-coding-guidelines/detailed-explanation-of-the-easier-uvm-coding-guidelines/ ; https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-deeper-explanations/coverage-driven-verification-methodology/
- Dave Rich, "Are Program Blocks Necessary?": https://blogs.sw.siemens.com/verificationhorizons/2009/05/07/programblocks/ ; Formal article: https://blogs.sw.siemens.com/verificationhorizons/2024/09/05/understanding-formal-verification/
- Google Verilog Style Guide: https://google.github.io/styleguide/verilogguide.html ; Pavona DV style guide: https://docs.pavona.org/book/doc/contributing/style_guides/dv_coding_style.html
- Pinned GitHub files re-read: pulp-platform/axi (commit 5210dd4) `test/tb_axi_lite_mailbox.sv`, `src/axi_intf.sv`, `src/axi_test.sv`; pulp-platform/common_cells (1adcbe9) `test/cc_cdc_2phase_tb.sv`; openhwgroup/cva6 (7d2b978) `verif/tb/unit/store_buffer/store_buffer_cbo_hazard_test.sv`; svunit/svunit (8098b90) `examples/modules/apb_slave/apb_slave_unit_test.sv`, `LICENSE.txt`; pulp-platform/register_interface (0b1f7ee) `src/test/tb_simple_registers.sv`; chipsalliance/Cores-VeeR-EL2 (cb91da8) `testbench/tb_top.sv`, `LICENSE`; lowRISC/uart-16550 (90945e7) `hw/ip/uart16550/dv/tests/uart16550_smoke_test.sv`, `.../seq_lib/uart16550_main_vseq.sv`, `.../seq_lib/uart16550_base_vseq.sv`, `.../dv/tb/tb.sv`, `README.md`, `LICENSE`; shravanasangi/uart-tx-rx-systemverilog (e7b664c) `tb_uart_tx.sv`; alexforencich/verilog-uart (1b867e5) `tb/test_uart_tx.v`, `tb/uart_tx/Makefile`, repo tree; ZipCPU/wbuart32 (f43a6b8) tree, `bench/cpp/Makefile`; lowRISC/ibex (8dab66b) `dv/cs_registers/tb/tb_cs_registers.sv`; freecores/uart16550 (2b0ad80) `bench/verilog/uart_testbench.v`, commit list; pulp-platform/apb_uart and apb_uart_sv HEAD trees.
- Crossref API: https://api.crossref.org/works/10.1007/0-387-31275-7 , https://api.crossref.org/works/10.1007/b135575 , https://api.crossref.org/works/10.1007/978-1-4614-0715-7 ; OpenAlex API: https://api.openalex.org/works/doi:10.1007/0-387-31275-7 , https://api.openalex.org/works/doi:10.1007/b135575 , https://api.openalex.org/works/doi:10.1007/978-1-4614-0715-7 ; GitHub API repo/tree/commit endpoints for star counts, licenses, and commit dates.
- Local books: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/uvm/Writing Testbenches using SystemVerilog (Janick Bergeron) (z-library.sk, 1lib.sk, z-lib.sk).pdf`; `.../Verification Methodology Manual for SystemVerilog.pdf`; `.../SystemVerilog for Verification A Guide to Learning the Testbench Language Features (Chris Spear, Greg Tumbush (auth.)) (z-library.sk, 1lib.sk, z-lib.sk).pdf`.
- Host repo: `tb/tb_baud_rate_gen.sv`, `tb/tb_uart_tx.sv`.
- Forum threads [26–33]: indexed by title and returned HTTP 200; bodies are JS-rendered and were not text-verified in this pass.

```acceptance-report
{
  "criteriaSatisfied": [
    {
      "id": "criterion-1",
      "status": "satisfied",
      "evidence": "Wrote verification report to the required subagent-artifacts path. It records checks performed, 2 MAJOR findings (W1 watchdog citation mismatch; W2 coverage-recurrence overstatement), minor findings, single-source claims, exact inline quotations, and residual risks."
    }
  ],
  "changedFiles": [
    "/home/thomasle/.pi/agent/sessions/--home-thomasle-Personal-projects-tangnano20k-uart--/subagent-artifacts/outputs/b18896d8-460d-44de-8e2d-a5e97f88eb16/outputs/.drafts/sv-directed-testbench-examples-verification.md"
  ],
  "testsAddedOrUpdated": [],
  "commandsRun": [
    {
      "command": "pdftotext + grep on local IEEE 1800-2023 PDF",
      "result": "passed",
      "summary": "$fatal/$error, $finish/$stop, race, and clocking-skew text verified; 'executes as one event' vs 'atomically' paraphrase"
    },
    {
      "command": "curl raw.githubusercontent.com at pinned commits + grep",
      "result": "passed",
      "summary": "AXI-Lite, common_cells, CVA6, SVUnit, register_interface, VeeR, lowRISC, personal UART, alexforencich, ibex, freecores files verified; snippets match except noted PDF snippets"
    },
    {
      "command": "curl + text extraction on Questa/Verilator/Doulos/UVM/Cocotb/Cummings/Verilab/Gotcha PDFs and pages",
      "result": "passed",
      "summary": "All key tool/guideline claims verified; Verilab snippet found missing 'default', Cummings snippet omits declarations"
    },
    {
      "command": "python curl sweep over all 60 URLs in Sources section",
      "result": "passed",
      "summary": "59/60 returned HTTP 200; IEEE landing page returned 403 to curl"
    },
    {
      "command": "pdftotext + grep on Bergeron/VMM/Spear local PDFs",
      "result": "passed",
      "summary": "Book quotes and rules verified; VMM quoted fragment slightly reworded"
    },
    {
      "command": "Crossref/OpenAlex API queries for three DOIs",
      "result": "passed",
      "summary": "Titles/dates match; VMM Crossref record has no author field"
    }
  ],
  "validationOutput": [
    "No FATAL issues; 2 MAJOR (W1, W2), 12 MINOR findings documented with file/line and source evidence.",
    "Only non-200 URL in a 60-URL sweep: https://standards.ieee.org/ieee/1800/7743/ -> 403."
  ],
  "residualRisks": [
    "Forum threads [26-33] returned 200 but are JS-rendered; their attributed claims were not text-verified.",
    "Exit-status behavior of $finish/$stop/$error was not tested on a simulator; the report flags it as simulator-dependent.",
    "The IEEE landing-page HTTP 200 claim in the candidate could not be reproduced with curl (403)."
  ],
  "noStagedFiles": true,
  "diffSummary": "Added only the verification report; no edits to the reviewed draft or repo source.",
  "reviewFindings": [
    "major: W1 - simulation-time watchdog citations [29, 37, 41] not supported by [37] or [41]; only [48] has a time-based watchdog",
    "major: W2 - 'qualities recur' claim includes functional coverage, but 0/7 surveyed example files contain covergroups/coverpoints",
    "minor: W3-W11 - snippet fidelity, guideline-count phrasing, CVA6 config-derived wording, ibex characterization, SVUnit license filename, freecores Verilog-2001, VMM quote, process-note overclaims, overgeneralizations"
  ],
  "manualNotes": "Verification pass, not peer review. Primary source re-fetch performed for IEEE 1800-2023, Questa, Verilator, Cummings 2025, Verilab 2012, Gotcha 2007, UVM 1.2 guide, Doulos, Cocotb, all GitHub examples at pinned commits, local textbooks, and all 58 source URLs. No fatal issues; two major evidence-support problems should be fixed before promotion of the draft."
}
```
