# T1 research notes: authoritative guidance on directed SystemVerilog testbenches

- Task: T1 of `outputs/.plans/sv-directed-testbench-examples.md`
- Written: 2027-01-02
- Scope: authoritative, citable guidance on what makes a *directed* SystemVerilog testbench good, and canonical code patterns. Concrete repository examples are T2; anti-pattern catalogue and directed-vs-methodology depth are T3.
- Status legend: **direct** = source fetched and the cited text read; **partial** = source opened but only some sections available/read; **metadata-only** = identity/access checked but not used for claims; **failed** = could not read.

## 1. Source list (evidence table)

| # | Source (title, author, year) | URL | Access status |
|---|---|---|---|
| 1 | *IEEE Std 1800-2023 — IEEE Standard for SystemVerilog: Unified Hardware Design, Specification, and Verification Language* (IEEE, approved 2023-12-06, published 2024-02-28) | https://standards.ieee.org/ieee/1800/7743/ (local copy: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`) | **direct** via local PDF (`pdftotext`); publisher landing page returned HTTP 403 to `curl` |
| 2 | "SystemVerilog Event Regions, Race Avoidance & Guidelines", Clifford E. Cummings (Sunburst Design) & Arturo Salz (Synopsys), SNUG Boston 2006 (Rev 1.2, Dec 2007) | https://rfsoc.mit.edu/6S965/_static/F24/lectures/CummingsSNUG2006Boston_SystemVerilog_Events.pdf | **direct** (PDF; MIT-hosted copy — original gstitt mirror was DNS-unreachable) |
| 3 | "uvmtb_template Files – An Efficient & Rapid Way To Create UVM Testbenches", Clifford E. Cummings (Paradigm Works / Sunburst Design), SNUG Silicon Valley 2025 (2nd-place Best Technical Paper) | https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf | **direct** (PDF) |
| 4 | "Taming Testbench Timing: Time's Up for Clocking Block Confusions", Jonathan Bromley & Kevin Johnston (Verilab), SNUG Austin 2012 (Best Paper) | https://www.verilab.com/post/snug-austin-2012-best-paper-taming-testbench-timing-times-up-for-clocking-block-confusion (PDF: https://cdn.prod.website-files.com/63f4bb21bd5303fe472ad00e/64958c5c4f777e440b2ba235_paper51_taming_tb_timing_FINAL_fixes.pdf) | **direct** (PDF) |
| 5 | "Gotcha Again: More Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know", Stuart Sutherland (Sutherland HDL), Don Mills (LCDM Engineering), Chris Spear (Synopsys), SNUG San Jose 2007 | https://sutherland-hdl.com/papers/2007-SNUG-SanJose_gotcha_again_paper.pdf | **direct** (§3.1 and §3.10 read) |
| 6 | "UVM Verification Primer", Doulos (undated; site footer © 2005, retrieved 2027-01-02) | https://www.doulos.com/knowhow/systemverilog/uvm/uvm-verification-primer | **direct** (HTML text) |
| 7 | "Detailed Explanation of the Easier UVM Coding Guidelines", Doulos (undated; retrieved 2027-01-02) | https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-coding-guidelines/detailed-explanation-of-the-easier-uvm-coding-guidelines/ | **direct** (HTML text) |
| 8 | "Coverage-Driven Verification Methodology", Doulos (undated; retrieved 2027-01-02) | https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-deeper-explanations/coverage-driven-verification-methodology/ | **direct** (HTML text) |
| 9 | "Testbench Automation and Constraints Tutorial", Doulos (undated; retrieved 2027-01-02) | https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/testbench-automation-and-constraints-tutorial/ | **direct** (HTML text) |
| 10 | *Universal Verification Methodology (UVM) 1.2 User's Guide*, Accellera Systems Initiative, 2015-10-08 | https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf | **direct** (PDF; entire text searched, key sections read) |
| 11 | *Writing Testbenches using SystemVerilog*, Janick Bergeron, Springer, 2006, DOI 10.1007/0-387-31275-7 | https://doi.org/10.1007/0-387-31275-7 | **direct** via local PDF copy; bibliographic data confirmed in Crossref |
| 12 | *Verification Methodology Manual for SystemVerilog*, Janick Bergeron, Eduard Cerny, Alan Hunter, Andrew Nightingale, Springer, 2006, DOI 10.1007/b135575 | https://doi.org/10.1007/b135575 | **direct** via local PDF copy; DOI confirmed in Crossref |
| 13 | *SystemVerilog for Verification: A Guide to Learning the Testbench Language Features* (3rd ed.), Chris Spear & Greg Tumbush, Springer, 2012, DOI 10.1007/978-1-4614-0715-7 | https://doi.org/10.1007/978-1-4614-0715-7 | **direct** via local PDF copy; DOI confirmed in Crossref |
| 14 | Verification Academy forum thread 42568, "Where to put directed tests in a structured class-based systemVerilog testbench?" (poster `peter.gorman`, reply `dave_59`, 2023-10-15/16) | https://verificationacademy.com/forums/t/where-to-put-directed-tests-in-a-structured-class-based-systemverilog-testbench/42568 | **direct** (page text fetched) |
| 15 | UVM Cookbook, "Testbench Architecture", VM Team (Siemens EDA); search metadata date 2018-03-21 | https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/testbench-architecture/ | **partial** (chapter intro fetched; rest is navigation/JS-rendered) |
| 16 | *Universal Verification Methodology (UVM) Cookbook*, Functional Verification Methodology Team, Siemens EDA (Siemens Digital Industries Software), 2021 | https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/ (local PDF copy: `.../uvm/Universal Verification Methodology (UVM) Cookbook - ... - Siemens EDA -- 2021 -- ....pdf`) | **direct** via local PDF; online cookbook pages partly JS-rendered |

Located but not used for substantive claims (do not cite as read):

- "Standard Gotchas: Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know", Stuart Sutherland & Don Mills, SNUG Boston 2006 — https://sutherland-hdl.com/papers/2006-SNUG-Boston_standard_gotchas_paper.pdf — **metadata/TOC only** (downloaded and extracted; no substantive section read).
- "HDVL += (HDL & HVL) SystemVerilog 3.1", Stuart Sutherland & Don Mills, SNUG San Jose 2003 — https://sutherland-hdl.com/papers/2003-SNUG-paper_SystemVerilog.pdf — **partial** (first page/abstract only; historical program-block description not used).
- UVM Cookbook "Sequences" — https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/sequences/ — **failed** to extract useful text via `curl`/`fetch_content` (page body is JS-rendered; only chapter title returned). Do not attribute content to it.
- "Testbench Automation and Constraints Tutorial" — see [9] (used).
- "Cadence community forum: Directed vs Random Testing" — https://community.cadence.com/cadence_technology_forums/f/functional-verification/10231/directed-vs-random-testing — **failed** (page returned only 60 characters of text to `curl`; JS-required). Not used.
- Cadence SystemVerilog guide on Scribd — not accessed (login/paywall-style host). Not used.
- Verification Horizons articles: targeted searches returned no directly relevant, directly readable directed-testing article in this pass. Not used.
- `Ahlawat & Shukla, "Performance Analysis of Verilog Directed Testbench vs Constrained Random SystemVerilog Testbench", IJCA 2015` — found in search, **not read**; not used, no claims made.

### Evidence table (claim-level summary)

| # | Source | URL | Key claim | Type | Confidence |
|---|---|---|---|---|---|
| 1 | IEEE Std 1800-2023 | https://standards.ieee.org/ieee/1800/7743/ | Clocking-block skew semantics, assertion/severity semantics, scheduling regions, program/clocking race guidance, plusargs, final procedures | primary standard | high |
| 2 | Cummings & Salz 2006 | https://rfsoc.mit.edu/6S965/_static/F24/lectures/CummingsSNUG2006Boston_SystemVerilog_Events.pdf | Inactive-edge stimulus and clocking-block timing avoid hold-time/race issues and work across RTL and GLS | practitioner paper | high (for what it claims) |
| 3 | Cummings 2025 | https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf | Drive stimulus 10–20% after active edge; UVM template architecture; module top; scoreboard split; anti-`program` | practitioner paper (opinion-heavy) | medium-high |
| 4 | Bromley & Johnston 2012 | https://www.verilab.com/post/snug-austin-2012-best-paper-taming-testbench-timing-times-up-for-clocking-block-confusion | Clocking-block guidelines #1–#11 (clockvars only, sync to clocking event, `<=`, `#1step`, no `input#0`, non-zero output skew, interface/modport) | practitioner paper | high |
| 5 | Sutherland, Mills & Spear 2007 | https://sutherland-hdl.com/papers/2007-SNUG-SanJose_gotcha_again_paper.pdf | `@(cb)` not `@(posedge cb)`; static tasks not re-entrant (watchdog gotcha; use `automatic`) | practitioner paper | high for language semantics |
| 6 | Doulos, UVM Verification Primer | https://www.doulos.com/knowhow/systemverilog/uvm/uvm-verification-primer | Start with simple directed tests for bring-up, then constrained random for breadth | vendor tutorial | medium |
| 7 | Doulos, Easier UVM Coding Guidelines (detailed) | https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-coding-guidelines/detailed-explanation-of-the-easier-uvm-coding-guidelines/ | Keep sequences generic; directed sequences as one choice among many, not default; don't treat virtual sequences as directed tests | vendor guideline | medium |
| 8 | Doulos, Coverage-Driven Verification Methodology | https://www.doulos.com/knowhow/systemverilog/uvm/easier-uvm/easier-uvm-deeper-explanations/coverage-driven-verification-methodology/ | Prefer feature-based verification plan and tightened constraints over very specific directed tests | vendor guidance | medium |
| 9 | Doulos, Testbench Automation and Constraints Tutorial | https://www.doulos.com/knowhow/systemverilog/systemverilog-tutorials/testbench-automation-and-constraints-tutorial/ | Directed testing uses specific values; exhaustive directed testing impractical; directed-random constrains randomness | vendor tutorial | medium |
| 10 | Accellera UVM 1.2 User's Guide | https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf | UVM test/sequence/sequencer/agent/monitor/scoreboard roles; `+UVM_TESTNAME`; virtual sequences; checks in classes vs interfaces; pass-thru directed sequence | official (2015) methodology guide | high for UVM architecture |
| 11 | Bergeron, *Writing Testbenches using SystemVerilog* | https://doi.org/10.1007/0-387-31275-7 | Directed-testbench approach: feature grouping, acceptance criteria, errors to look for, error injection, coverage points, log review | textbook | medium-high |
| 12 | Bergeron et al., *VMM for SystemVerilog* | https://doi.org/10.1007/b135575 | Trivial tests; directed sequences for unlikely stimuli; end-of-test conditions/watchdog; response checking separate from stimulus | methodology book | medium-high |
| 13 | Spear & Tumbush, *SystemVerilog for Verification* (3rd ed.) | https://doi.org/10.1007/978-1-4614-0715-7 | Directed testing limits; random finds unexpected bugs; directed can be constrained from random but not vice versa; test-specific code separate from common testbench | textbook | medium-high |
| 14 | Verification Academy forum 42568 | https://verificationacademy.com/forums/t/where-to-put-directed-tests-in-a-structured-class-based-systemverilog-testbench/42568 | In UVM, directed scenarios are addressed via sequence/factory constraints (dave_59) | practitioner forum | medium |
| 15 | UVM Cookbook, "Testbench Architecture" | https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/testbench-architecture/ | UVM testbench = dynamic class objects + static interfaces/modules in a hierarchy around the DUT | vendor documentation | high for architecture intro |
| 16 | Siemens EDA UVM Cookbook (2021) | https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/ | Sequences with `rand` fields can be randomized or given directed values; `+UVM_TIMEOUT` global timeout | vendor reference | medium-high |

## 2. Access failures / limitations

- `www.gstitt.ece.ufl.edu` (mirror of Cummings 2006): DNS resolution failed from this environment. Used the MIT-hosted copy [2].
- `standards.ieee.org` landing page for 1800-2023: HTTP 403 to `curl`; used the local PDF copy [1] for all clause text.
- Verification Academy cookbook pages and the Cadence forum thread: body text is JS-rendered and was not extractable via `curl`; a forum thread [14] was successfully fetched through the web-fetch tool.
- `verificationacademy.com/cookbook/.../sequences/` could not be read (only title/navigation). Its claims are therefore not used.
- Publication dates shown for Verification Academy cookbook pages (table entries [15] and the `Sequences` page) came from search-result metadata, not from visible page text; treat them as metadata rather than verified page dates.
- Local book PDFs [11][12][13] come from the user's library (filenames include archive-site names). Their titles/authors/DOIs match Crossref records, and the text cited here comes from those PDFs; editions/printings were not independently verified beyond the PDF title pages.
- Doulos pages show no author or publication date in the fetched HTML; treated as vendor/consultancy guidance, not peer-reviewed literature.
- The task brief mentions cocotb/directed hybrids only if directly relevant; I did not investigate cocotb or formal-verification hybrids in T1 (left to T3 / out of scope).
- No empirical/controlled study of directed-test defect detection was read; see caveat in §5.

## 3. Key findings tied to the plan's questions

### 3.1 What makes a directed SystemVerilog testbench "good"?

The sources converge on a definition in which a directed test is not merely a script of hand-written stimulus: it is a deliberately specified scenario with declared acceptance criteria, self-checking, timing discipline, coverage proof, and diagnostics.

**(a) Directed means deliberate stimulus plus a known expected response — but it still needs explicit acceptance criteria.**

- Bergeron defines the approach: "With directed testbenches, individual features are verified using individual testbenches. The stimulus is manually crafted to exercise that feature. The response is verified against the symptoms that would appear should the feature not be correctly implemented." [11, "Directed Testbenches Approach", p. 96]
- He requires a testcase specification to "Specify the testcase stimulus", "Specify the acceptance criteria" (expected values, timing, protocol), and "Specify what errors to look for" [11, p. 97].
- VMM notes the same: "With traditional directed testcases, because the stimulus and functionality of the design are known, the expected response may be intellectually derived up front and hard-coded as part of the directed test." [12, §2, response checking discussion]
- Spear & Tumbush characterize the traditional practice as writing vectors, simulating, and "manually review[ing] the resulting log files and waveforms" [13, §1.4] — which is exactly the ad-hoc style that the other sources say to upgrade with self-checking and coverage.

**(b) Self-checking must be independent of the stimulus.**

- VMM's Recommendation 2-26: "Response checking should be separate from stimulus." Reason given: checking hard-coded with a directed test "tends to focus on the symptoms of failure of the feature targeted by the directed test", so "a test targeting a specific feature may happen to exercise an unrelated fault" and miss it; separating checking "all symptoms of failures can be verified at all times." [12, Rec. 2-26]
- VMM also warns: "The response-checking structure ... can only identify problems. Correctness is inferred from the failure to find inconsistencies." [12]
- The UVM architecture encodes this separation: the scoreboard "runs the input transactions through some kind of a reference model (also known as the predictor) to produce expected transactions, and then compares the expected output versus the actual output" [10, §1.1.4]; driver converts items to pin stimulus, monitor converts pin activity back to transactions [10, §1.1.8–1.1.9].
- Cummings' UVM template implements the same split in small files: `sb_calc_exp()` "basically becomes the reference model for this block-level test" [3, §6.1.6], and `sb_comparator` calls `out_tr.compare(exp_tr)` and counts pass/error [3, §6.1.9, Example 9].
- (Inference from the above): even a directed scoreboard normally needs a reference model/predictor, state, and compare; Cummings argues UVM scoreboards with `do_compare()` are easier than ad-hoc SystemVerilog scoreboards [3, §7.1].

**(c) Directed tests must prove they actually exercise what they claim (coverage).**

- Bergeron: "The purpose of a directed testcase is implicit in its directness. The stimulus of a directed testcase is hard-coded. Therefore you know what it will do. ... But what if the design changes in a way that the targeted function is no longer exercised without producing an error?" His example: "a directed testcase designed to fill a FIFO would no longer accomplish its goal should the size of the FIFO be increased." Remedy: "Directed testcases should include functional coverage points to positively confirm that they continue to accomplish what they were intended to do." [11, p. 97]
- Doulos's coverage-driven methodology page makes the contrast explicit: coverage-driven verification enumerates features in a coverage model, whereas directed testing writes tests for specific features; "Where practical, it is preferable to adjust the knobs used in the constraints to tighten up random distributions rather than resorting to very specific directed tests." [8]
- VMM's Recommendation 2-24 likewise says directed sequences can be embedded in a random stream ("They may be randomly injected as part of a random stimulus stream") rather than replacing the stimulus framework [12].

**(d) Negative tests and error injection are part of a good directed testbench.**

- Bergeron: "Never trust a testbench that does not produce error messages. Every testcase should include some error injection mechanism to make sure that errors are detected and reported by the testbench. The absence of an error message would be a failure condition for that testcase." He gives a UART example: "a testcase verifying the parity generation in a UART should purposefully misconfigure the parity in the UART to make sure that the testbench detects a wrong parity. Of course, the testbench must not abort the simulation as soon as the error message is issued and must declare success if and only if the error message is issued." [11, p. 97]
- The IEEE severity tasks support graded failure reporting: `$error` generates a runtime error, `$warning` a warning, `$info` an informational message, and `$fatal` terminates the simulation with an error code (implicit `$finish`); their messages include file/line, hierarchical scope, and simulation time [1, §20.10].
- Immediate assertions fail on `x`, `z`, or `0`; if no `else` clause is present, "the tool shall, by default, call `$error`" [1, §16.3].

**(e) Disciplined timing and race avoidance.**

- IEEE defines the race problem directly: the assignment `assign p = q;` plus `initial begin q = 1; #1 q = 0; $display(p); end` may legally display either 1 or 0 [1, §4.8]. It separates the active and reactive region sets [1, §4.4.1].
- Clocking blocks are the standard mechanism for cycle-based testbench timing: they "identify clock signals and capture the timing and synchronization requirements"; a clocking block "separates the timing and synchronization details from the structural, functional, and procedural elements of a testbench" [1, §14.2]. Default input skew is `1step` and default output skew is `0` unless specified [1, §14.3].
- `#1step` means "the value sampled is always the signal's last value immediately before the corresponding clock edge" [1, §14.4]. Inputs are sampled at the clocking event and clocking outputs are driven with the synchronous-drive operator `<=`; nonzero-skew drives update later [1, §14.13, §14.16].
- Cummings & Salz recommend applying stimulus on the inactive clock edge (or using a clocking block to enforce that timing) so the same testbench works on 0-delay RTL and back-annotated gate-level timing, avoiding hold-time violations and simulator slowdown from NBAs with RHS `#1` delays [2, §6.1–6.2].
- Cummings 2025 is stronger: "Testbench sourced stimulus should never be driven on the active clock edge"; drive "after holding the last vector for 10-20% of the clock period" to allow hold time and 80–90% of the cycle for combinational settling in GLS [3, §5.3.1]. His interface uses `default input #1step output \`Tdrive;` with `\`Tdrive = #(0.2*\`CYCLE)` [3, §6.1.2].
- Verilab gives concrete clocking-block usage rules, including: access only clockvars, never the raw clocking signals; synchronize to the clocking block's event rather than `@(posedge clock)`; write output clockvars with `<=`; use `input #1step` unless there is a special reason; never use `input #0`; use non-zero output skews; expose the clocking block through an interface modport [4, Guidelines #1–#11].
- Programs (IEEE 1800 Clause 24) are the standard's other race-reduction construct: a program provides reactive-region scheduling and, with clocking blocks, race-free interaction [1, §24.2, §24.4]. In practice, modern UVM guidance recommends modules with clocking blocks and warns against `program` [3, §5.3.2]. Detailed program-block trade-offs were the subject of a separate research task; for directed-testbench construction the practical baseline is a module testbench plus interfaces/clocking blocks.

**(f) Structure, reuse, and maintainability.**

- Spear & Tumbush's methodology principles: "Constrained-random stimulus; Functional coverage; Layered testbench using transactors; Common testbench for all tests; Test case-specific code kept separate from testbench" [13, §1.5]. (Synthesis: this common-testbench / test-specific separation can be applied to directed tests as well — configure/reuse the infrastructure rather than fork a new testbench per scenario; contrast Bergeron's description of the traditional directed approach, where "individual features are verified using individual testbenches" [11, p. 96].)
- UVM organizes this as: `uvm_test` instantiates/configures the top environment and invokes sequences [10, §1.1.2]; `uvm_sequence` is a stimulus behavior object (not a component) bound to a sequencer [10, §1.1.6–1.1.7]; drivers/monitors span abstraction levels [10, §1.1.8–1.1.9]; environments group agents and scoreboards [10, §1.1.3].
- The UVM Cookbook summarizes the architecture as "SystemVerilog (dynamic) class objects interacting with SystemVerilog (static) interfaces and modules in a structured hierarchy" [15].
- Test selection should not require editing the testbench: in UVM, a test is chosen by `run_test()` or `+UVM_TESTNAME` so "multiple tests can be run without having to recompile or re-elaborate the testbench or underlying design" [10, §4.5.3]. (General SystemVerilog `$test$plusargs`/`$value$plusargs` provide command-line configuration as well [1, §21.6].)

**(g) Diagnostics and end-of-test reporting.**

- Bergeron: "the testbench should produce regular notice messages. It should state what stimulus is about to be generated, and what error or response is being checked. The output log should ultimately contain, in a bullet form, the specification of the testcases that have been executed." [11, p. 98]
- VMM Recommendation 2-25 requires defining end-of-test conditions (error count, coverage, watchdog timeout, design idle) and how simulation ends gracefully; "Running for a constant amount of time or data may hide a problem..." [12, Rec. 2-25].
- VMM Rule 2-17: trivial tests shall be identified. These run first and check basic operation (e.g., write then read, single packet, null opcodes) before exhaustive testing [12, Rule 2-17].
- IEEE `final` procedures execute at end of simulation, without delays, when `$finish` is called; they are limited to function-legal statements, execute in an "arbitrary but deterministic sequential order", and are "typically used to display statistical information about the simulation" [1, §9.2.3].

### 3.2 Methodology placement: directed vs constrained-random vs UVM

**When sources recommend directed tests**

1. **Bring-up / smoke / trivial tests.** Doulos: "The best way to approach the verification process is to start with simple directed (non-random) tests to bring up the design, then move to fully random tests to explore the state space in a broad fashion and flush out as many bugs as possible..." [6]. VMM Rule 2-17 likewise recognizes trivial initial tests [12].
2. **Specific or rare scenarios that random generation will not hit.** VMM Recommendation 2-24: sequences "unlikely to be randomly generated" may be easier to specify as directed stimulus; such directed sequences need not cover the whole simulation and "may be randomly injected as part of a random stimulus stream" [12]. Doulos: directed or highly constrained tests can be too narrow for overall coverage, but constrained random alone may miss corner cases; the verification plan's priorities guide the mix [6].
3. **Late-stage bugs.** Spear & Tumbush: "The last few bugs may only be found with directed tests, but the vast majority of bugs will be found with random tests." Also: "If you create a random testbench, you can always constrain it to created directed tests, but a directed testbench can never be turned into a true random testbench." [13, §1.4]
4. **Proving the testbench can detect failure.** Negative/error-injection tests are by nature directed: misconfigure parity and require the checker to report an error [11, p. 97].
5. **Small, feature-partitioned verification efforts.** Bergeron: directed approach "can be managed and completed if the total number of testcases is in the low hundreds", but "A project with over a thousand identified testcases would require over a year to complete using a directed approach"; for larger sets, coverage-driven random is needed [11, p. 96].

**When sources push back on directed tests**

- Doulos Easier UVM guidelines (UVM-specific): "For constrained random verification, start from the assumption of randomization. Where directed sequences are required they should be selected as one choice amongst many, not the default." Also "Keep sequences as generic as possible. Avoid writing directed sequences except where absolutely necessary" with an exception for a sequence that "generates the specific conditions needed to reproduce a bug" [7]. And "For constrained random verification, virtual sequences should not be thought of as being directed tests. Avoid having virtual sequences that generate very specific scenarios except where absolutely necessary." [7]
- Spear & Tumbush: directed testing covers features incrementally but linearly; when design complexity doubles, effort doubles; random finds bugs you never anticipated, and directed tests find the bugs you expect [13, §1.4].
- VMM recommends random generators to avoid writing a large number of directed testcases, falling back to directed stimulus only when constraints cannot make the sequence likely [12, §2 opening of directed-stimulus discussion].
- Cummings 2025 goes further than any other source: he argues against writing simple SystemVerilog testbenches at all, even for simple blocks: "If you test simpler blocks using SystemVerilog, you will use your own, nonstandard methodology, and you will be reinventing the wheel. ... This is a bad idea." He also writes "UVM is SystemVerilog Verification!" [3, §4.1–4.2].
- Doulos's coverage-driven page: directed tests can be too narrow; feature-based verification plans are better than "a list of directed test descriptions" [8].
- Doulos's Testbench Automation tutorial: in a directed testing approach, "you might select some appropriate data values and write them into some selected memory locations and then read them out again. One problem with this approach is that you could miss certain types of system error – for example errors with certain addresses or when using certain data values." In directed-random, "you control how random the data values are using constraints" so that "corner cases" such as minimum and maximum address values "are definitely tested" [9].

**How UVM expresses directed tests**

- A UVM test applies stimulus by invoking sequences through the environment [10, §1.1.2]. Sequences can be randomized or given directed values: the Siemens UVM Cookbook comments that setting data members to `rand` values allows a sequence "to either be randomized or set to a directed set of values in the controlling thread" [16, sequence article]. The UVM User's Guide also notes that a specific sequence instance "may be randomized and/or specific parameters set explicitly or constrained as needed" before it is started [10, §3.10.3.2], and its sequence example uses a `rand` field with a constraint [10, §3.10.1].
- The UVM User's Guide's only occurrence of "directed" is a "pass thru sequence" that "executes a single sequence item in a directed fashion, without randomizing it" [10, §6.5.2.4]. This is a concrete canonical pattern for embedding a non-random item in a layered UVM driver stack.
- For directed scenarios, Dave Rich (`dave_59`) in the Verification Academy forum: "If you were using the UVM, I could show you how to use its class factory to override the sequence with constraints that match your directed test scenarios." [14]
- For multi-interface sequences, UVM virtual sequences coordinate sequences running on multiple sequencers [10, §4.7.1–4.7.2]; virtual sequences use `uvm_do_on`/`uvm_do_on_with` to invoke sequences on subsequencers. Doulos's Easier UVM guidance cautions not to treat virtual sequences as directed tests and to keep them generic [7].
- Tests are selected at run time with `+UVM_TESTNAME` rather than recompiled per directed test [10, §4.5.3].

**Module-based style / program blocks**

- The mainstream testbench shape in the sources is: a module testbench top owning clock/reset, DUT instance, interface instances, and the call to `run_test()`; interfaces contain clocking blocks; classes/sequences/components do the verification work [3, §6.1.1; 4, Code Example 8-1; 10, §4.5.3].
- `program` blocks are legal and standardized for testbenches, with reactive-region scheduling and clocking-block synergy [1, §24.2, §24.4], but Cummings 2025 calls the keyword a mistake and says "Quit using the program statement in all testbenches (not just UVM testbenches)" [3, §5.3.2]. A module-based directed testbench can use the same clocking-block timing discipline without `program`; that is an inference from [1][3][4], not a direct comparative experiment.

### 3.3 Concrete patterns and idioms with citations

All code below is verbatim from the cited source (line breaks preserved where practical; `...` marks omissions by me).

#### Pattern 1 — Interface with clocking blocks, modports, and an SVA protocol check (Verilab 2012)

Source: [4, Code Example 8-1]. This is presented as an example of "a simple synchronous bus" and recommended structure: clocking block in the interface, one modport per testbench role, protocol assertions in the interface.

```systemverilog
interface syncBus_intf     // Bus signals visible through ports
     (input CLOCK, RESET_async_n,
     inout VALID, inout READY, inout [31:0] DATA);
  // Use this clocking block for TB code that stimulates the bus:
  clocking master_cb @(posedge CLOCK);
     default input #1step output #1;
     input READY;
     output VALID, DATA;
  endclocking
  // Use this clocking block for passive monitoring TB code
  default clocking passive_cb @(posedge CLOCK);
     default input #1step;
     input READY, VALID, DATA;
  endclocking
  // One modport for each testbench role
  modport master_mp(clocking master_cb, input RESET_async_n);
  modport passive_mp(clocking passive_cb, input RESET_async_n);
  // This is a good place for bus protocol assertion checks
  p_data_stable_throughout_VALID: assert property (
     VALID && !READY |=> VALID && $stable(DATA);
  );
endinterface
```

Verilab's companion guidelines: don't add raw synchronous signals to a testbench-facing modport (#10); expose the clocking block through a modport and use a virtual interface type (#9); access via three-part names `virtual_interface.clocking_block.clockvar` (#11) [4].

#### Pattern 2 — DUT interface clocking block with timed stimulus and `#1step` output sampling (Cummings 2025)

Source: [3, Example 2, `dut_if.sv`]. Here the clocking-block directions are from the testbench's point of view: DUT outputs are clocking inputs and DUT inputs are clocking outputs.

```systemverilog
`include "CYCLE.sv"
`define Tdrive #(0.2*`CYCLE)

interface dut_if (input clk);
  logic [15:0] dout;
  logic [15:0] din;
  logic         rst_n;

  clocking cb1 @(posedge clk);
    default input #1step output `Tdrive;
    input dout;
    output din;
    output rst_n;
  endclocking
endinterface
```

Cummings' timing rationale: input `#1step` samples DUT outputs at the end of the cycle after all outputs settle; output `` `Tdrive `` is 20% of the cycle after the active clock edge, allowing hold time and 80% of the cycle for combinational paths in GLS [3, §6.1.2]. He also stresses "testbench input and output directions are the opposite of design input and output directions" [3, §5.3.1].

#### Pattern 3 — Synchronize to the clocking-block event; drive with `<=` (Verilab 2012)

Source: [4, Code Examples 3-2 and 3-3, Guidelines #2–#3].

```systemverilog
// GOOD testbench procedural code – Wait on clocking block event
@ simple_CB
  valid_result = simple_CB.from_DUT;
```

```systemverilog
// BAD testbench procedural code – Wait on raw event
@(posedge clock) // DON’T DO THIS
  unreliable_result = simple_CB.from_DUT;
```

```systemverilog
valid_result = simple_CB.from_DUT;   // Get pre-clock values
... // compute new stimulus value (lots of code, runs in zero time)
simple_CB.to_DUT <= new_stimulus;    // Clocking drive
```

Guideline #2: "Testbench code should synchronize itself to a clocking block’s clock event"; Guideline #3: "Write to output clockvars using the clocking drive operator <=. Never try to write an output clockvar using simple assignment =." [4]

#### Pattern 4 — Module testbench top and UVM `run_test()` (Cummings 2025)

Source: [3, Example 1, `top.sv`, lines 1–20]. A `module top` owns the clock generator, DUT, and interface, sets the virtual interface handle, and calls `run_test()`.

```systemverilog
`include "CYCLE.sv"
`include "uvm_macros.svh"
module top;
  import uvm_pkg::*; // import uvm base classes
  import tb_pkg::*; // import testbench classes
  logic       clk;

  clkgen         ck (clk);

  dut            i1 (.dout(dif.dout), .din (dif.din),
                     .clk (clk),      .rst_n(dif.rst_n));
  // instantiate actual DUT here

  dut_if         dif (clk);

  initial begin
    uvm_resource_db#(virtual dut_if)::set("*", "vif", dif);
    run_test();
  end
endmodule
```

(Note: this template uses `uvm_resource_db` where many UVM environments use `uvm_config_db`; the source is specific to this template.)

#### Pattern 5 — Driver and monitor handshake / sampling (Cummings 2025)

Source: [3, Example 4 (`tb_driver.svh`) and Example 5 (`tb_monitor.svh`)].

Driver drives via clocking block and waits for the clock event after each item:

```systemverilog
  virtual task drive_item (trans1 tr);
    `uvm_info("drive_item", tr.input2string(), UVM_FULL)
    vif.cb1.rst_n <= tr.rst_n;
    vif.cb1.din    <= tr.din;
    @vif.cb1;          // @(posedge vif.clk);
  endtask
```

Monitor samples DUT inputs directly on the active clock edge (the same edge the DUT uses) and samples DUT outputs through the clocking block at the next clocking event:

```systemverilog
  task sample_dut (output trans1 tr);
    trans1 t;
    t = trans1::type_id::create("t");
    t.din    = vif.din;
    t.rst_n = vif.rst_n;
    @vif.cb1;                 // @(posedge vif.clk);
    if (!vif.rst_n) t.rst_n = '0;
    t.dout    = vif.cb1.dout;
    tr       = t;
    `uvm_info("sample_dut", tr.convert2string(), UVM_FULL)
  endtask
```

The accompanying text says inputs "are sampled directly from the virtual interface (vif) on the active clock edge", then the method "resynchronizes to the next active clock edge using the @vif.cb1 syntax", and "the output(s) are sampled using clocking block timing at the end of the cycle" [3, §6.1.5]. **This direct read of `vif.din` is in tension with Verilab Guideline #1** ("access only clockvars, never the clocking signals directly") — see §4.

#### Pattern 6 — UVM sequence and item execution (UVM 1.2 User's Guide)

Source: [10, §3.10.1].

```systemverilog
class simple_seq_do extends uvm_sequence #(simple_item);
  rand int count;
  constraint c1 { count >0; count <50; }
  // Constructor
  function new(string name="simple_seq_do");
    super.new(name);
  endfunction
  //Register with the factory
  `uvm_object_utils(simple_seq_do)
  // The body() task is the actual logic of the sequence.
  virtual task body();
    repeat(count)
    // Example of using convenience macro to execute the item
      `uvm_do(req)
  endtask : body
endclass

class simple_sequencer extends uvm_sequencer #(simple_item) ;
  // same parameter as simple_seq_do
  `uvm_component_utils(simple_sequencer)
  function new (string name=”simple_sequencer”, uvm_component parent) ;
     super.new(name,parent) ;
  endfunction
endclass
```

The guide describes `uvm_sequence` as "an object that contains a behavior for generating stimulus", not part of the component hierarchy, "eventually bound to a UVM Sequencer" [10, §1.1.7]. Starting a sequence is either a manual `start()` or a `default_sequence` configured through the config DB for a phase [10, §3.10.3]. Test-specific control is done through data-item constraints or sequence order [10, §4.6].

A more directed, non-random item can be sent through the `start_item`/`finish_item` route, as in the Cummings template's `do_item`:

```systemverilog
  task do_item (trans1 tr);
    `uvm_info("do_item", "executing", UVM_FULL)
    start_item(tr);
    if (!(tr.randomize() with {tr.rst_n=='1;}))
         `uvm_fatal("TR_S", "tr_sequence randomization failed")
    `uvm_info("do_item", tr.input2string(), UVM_FULL)
    finish_item(tr);
  endtask
```

Source: [3, Example 8, `tr_sequence.svh`]. For a purely directed sequence, the randomization step can be replaced by explicit field assignments (inference); the UVM guide's "pass thru sequence" is an explicit non-randomizing directed-item example [10, §6.5.2.4].

#### Pattern 7 — UVM virtual sequence controlling multiple sequencers

Source: [10, §4.7.2]. The guide defines virtual sequences for coordinating stimulus across multiple channels and shows:

```systemverilog
class simple_virt_seq extends uvm_sequence;
  ... // Constructor and UVM automation macros
  // A sequence from the cpu sequencer library
  cpu_config_seq conf_seq;
  // A sequence from the ethernet subsequencer library
  eth_large_payload_seq frame_seq;
  // A virtual sequence from this sequencer's library
  random_traffic_virt_seq rand_virt_seq;

  virtual task body();
    // Invoke a sequence in the cpu subsequencer.
    `uvm_do_on(conf_seq, p_sequencer.cpu_seqr)
    // Invoke a sequence in the ethernet subsequencer.
    `uvm_do_on(frame_seq, p_sequencer.eth_seqr)
    // Invoke another virtual sequence in this sequencer.
    `uvm_do(rand_virt_seq)
  endtask : body
endclass : simple_virt_seq
```

#### Pattern 8 — Watchdog/timeout with a re-entrant task and `disable`

Source: [5, §3.10 "Static tasks and functions are not re-entrant"]. This is the "bad" example (static `watchdog`), shown here because it also illustrates the watchdog idiom; the fix is to declare `task automatic watchdog` (also shown in that section).

```systemverilog
  initial begin: irq_test
    $display("Forking off two interrupt requests...");
    fork
      watchdog (0, 20); // must receive ack[0] within 20 cycles
      watchdog (1, 50); // must receive ack[1] within 50 cycles
      begin
         irq[0] = 1'b1;
         irq[1] = 1'b1;
         wait (ack)
         $display("Received ack at %0d, disabling watchdog", $time);
         disable watchdog; // ack received; kill both watchdog tasks
      end
    join_any
    $display("\At %0d, test completed or timed out", $time);
    $finish;    // abort simulation
  end: irq_test

  task watchdog (input int irq_num,       // GOTCHA: static storage
                  input int max_cycles    // GOTCHA: static storage
                 );
    ...
    repeat(max_cycles) @(posedge clock) ; // delay until max_cycles reached
    $display("Error at time %0d: IRQ[%0d] not received after %0d cycles",
             $time, irq_num, max_cycles);
  endtask: watchdog
```

The gotcha: because tasks are static by default, parallel calls share `irq_num`/`max_cycles`; the fix is `task automatic` [5, §3.10]. The same section also warns that `@(posedge cb)` where `cb` is a clocking block is a compile error; only `@(cb)` is legal [5, §3.1].

#### Pattern 9 — Scoreboard comparator with transaction `compare()`

Source: [3, Example 9, `sb_comparator.svh`].

```systemverilog
class sb_comparator extends uvm_component;
  `uvm_component_utils(sb_comparator)
  trans1 exp_tr, out_tr;
  static int VECT_CNT, PASS_CNT, ERROR_CNT;

  ...
  task run_phase(uvm_phase phase);
    // repeat (1) begin
    //    expfifo.get(exp_tr); // Throw away expected sample
    //    outfifo.get(out_tr); // Throw away output   sample
    // end
    forever begin
       `uvm_info("SB_CMP", "WAITING for expected output", UVM_FULL)
       expfifo.get(exp_tr);
       `uvm_info("SB_CMP", "WAITING for actual output", UVM_FULL)
       outfifo.get(out_tr);
       if (out_tr.compare(exp_tr)) PASS();
       else                        ERROR();
    end
  endtask
  ...
endclass
```

The transaction should provide a properly coded `compare()`/`do_compare()` method; conditional comparisons (e.g., FIFO `dataout` only when not empty) are easier there than with field macros [3, §7.1]. The reference model is a separate function predicting `dout` from `din` and saved state [3, §6.1.6].

#### Pattern 10 — Self-checking constructs in the language standard

- Immediate assertion: evaluates when executed; fails on `x`, `z`, `0`; default failure action is `$error` if no `else` [1, §16.3]. Pass/fail action blocks can call `$error`, `$fatal`, `$info`, etc. [1, §16.3, §20.10].
- Concurrent assertion: clocked, evaluated in the Observed region using sampled (Preponed) values; the clocking event should be glitch-free and transition once per time step or behavior is undefined [1, §16.5]. Example from [4, Code Example 8-1]: `p_data_stable_throughout_VALID: assert property (VALID && !READY |=> VALID && $stable(DATA));`.
- `final` block for an end-of-simulation summary: executes at end of simulation with no delays, only function-legal statements, in an "arbitrary but deterministic sequential order", when `$finish` is called [1, §9.2.3].
- Severity tasks report file/line/scope/simulation time [1, §20.10].
- Runtime configuration via command-line plusargs: `$test$plusargs` and `$value$plusargs` [1, §21.6]; at the UVM level, `+UVM_TESTNAME` selects the test [10, §4.5.3] and `+UVM_TIMEOUT=<timeout>,<overridable>` changes the UVM global timeout (value in ns; ms/us specifiers not supported in the documented 2021 command-line processor) [16].

#### Pattern 11 — Directed testcase specification checklist (Bergeron)

From [11, pp. 96–97], the directed-testbench approach prescribes:

1. Group features with similar configuration/granularity/strategy into testcases.
2. Cross-reference each testcase to the features it verifies.
3. Define dependencies (features assumed operational).
4. Specify stimulus, filling non-relevant/background data with random values where sensible.
5. Specify acceptance criteria (expected values, timing, protocol).
6. Specify what errors to look for.
7. Inject errors to make sure the testbench detects and reports them, and declare success only if the expected error is reported.
8. Define functional coverage points to prove the directed test still exercises its target after design changes.
9. Log what stimulus is generated and what response is checked so the output log is a bullet list of executed testcases.

This checklist is a good direct input for the final plan's Q1/Q5 (goodness criteria), though it is prescriptive methodology rather than empirically validated.

## 4. Caveats, conflicts, and unresolved questions

1. **Definition drift: "directed test" can mean (a) a manually authored stimulus script, (b) a self-checking test with a hard-coded expected response, (c) a UVM sequence constrained to a specific scenario, or (d) an unrandomized pass-through sequence.** Bergeron's directed testbenches [11] are closer to (a)+(b); UVM guidance [10][14] treats directed scenarios as sequences selected/constrained within a reusable testbench; VMM [12] embeds directed sequences inside random streams. The final article should define its usage explicitly.

2. **Directed-first vs random-default conflict.** Doulos's UVM primer says start with simple directed tests for bring-up, then move to random [6]. Doulos's Easier UVM guidelines say start from randomization, avoid directed sequences except where necessary, and select a directed sequence as one choice among many, not the default [7]. Spear & Tumbush reconcile this: most bugs come from random, but the last few may need directed tests, and a random testbench can be constrained into directed tests [13]. Treat "directed for bring-up/smoke and rare corners; random for broad exploration" as the working synthesis, not a settled rule.

3. **Cummings 2025's anti-simple-testbench claim is a strong methodological opinion.** His statement that bypassing UVM for simple blocks is "a bad idea" and his claim that "UVM is SystemVerilog Verification" [3, §4.1–4.2] are experience-based claims from a UVM-template paper, not measurements. It conflicts with the common practice (and Doulos/VMM/Spear guidance) of using lightweight directed or module-based testbenches for bring-up and small blocks. Keep it as a noted position, not as a consensus.

4. **Clocking-block access conflict (monitor direct read vs clockvar-only).** Verilab Guideline #1 says the testbench "must access only its clockvars and should never access the clocking signals directly" [4]. Cummings 2025's recommended monitor reads DUT inputs directly from `vif` on the active edge (`t.din = vif.din;`), then samples outputs through `vif.cb1.dout` [3, §6.1.5, Example 5]. Both are consistent with their own timing assumptions: Cummings' driver never changes inputs on the active edge, so a direct read at the active edge is stable; Verilab's rule is a general safety discipline. A directed testbench author should pick and document one discipline and check for races. Flag this as an unresolved methodological tension, not an erratum in either source.

5. **Clock-domain and GLS differences.** Cummings 2025's 10–20% output skew and `#1step` input sampling are motivated partly by gate-level setup/hold timing checks [3, §5.3.1–5.3.2]; Verilab's warnings about `input #0` and edge skew specs come from clock-tree/timing-annotation behavior [4, Guidelines #5–#7]. Recommendations that work in RTL may need re-validation in GLS.

6. **Doulos page provenance/date.** The Doulos pages do not show an author or publication date in the fetched HTML (site footer © 2005; retrieved 2027-01-02). Treat them as vendor tutorial/guideline material, not dated papers. The exact phrase "Where directed sequences are required..." is from the coding-guidelines page [7].

7. **UVM User's Guide age.** The UVM 1.2 User's Guide is dated 2015-10-08 and predates the IEEE 1800.2 standardization of UVM; it remains a canonical description of the UVM testbench/sequence architecture, but it is not the current standard. It does not contain a dedicated directed-testing chapter; its only literal "directed" usage is the pass-thru sequence [10, §6.5.2.4] (direct observation from full-text search of the PDF).

8. **Verification Horizons / Cadence / cocotb gaps.** No directly relevant Verification Horizons article was found and read; the Cadence forum "Directed vs Random Testing" page was inaccessible (JS-only); cocotb hybrids and formal-vs-directed comparisons were not investigated in T1. These should be noted as uncovered areas for T3 or the final synthesis.

9. **No empirical claim.** None of the sources read for T1 provides controlled evidence quantifying how often directed tests find bugs versus random tests. The IJCA 2015 paper title [found via search; not read] may be relevant, but it was not verified, so do not use it.

10. **Program blocks.** The T1 brief lists them under standard context, and [1, §24.2/24.4] gives their semantics, while [3, §5.3.2] strongly recommends against using them. This is a practitioner-opinion area, already covered in depth by the separate program-block research; T1 only records the practical module-based default and does not re-litigate the standard.

## 5. Search queries used (exact)

Web search queries (`web_search`, provider varies; some were issued in parallel batches):

1. `Clifford Cummings SNUG SystemVerilog testbench design clocking blocks paper`
2. `Clifford Cummings SNUG directed testbench SystemVerilog paper`
3. `Stuart Sutherland SystemVerilog testbench clocking blocks directed test paper`
4. `Verification Academy UVM Cookbook directed testing sequences`
5. `Clifford Cummings SNUG SystemVerilog testbench clocking blocks paper PDF`
6. `Stuart Sutherland SystemVerilog directed testbench paper PDF`
7. `Clifford Cummings SNUG SystemVerilog clocking blocks testbench paper`
8. `Cummings SNUG clocking block paper`
9. `Clifford Cummings SystemVerilog testbench design tutorial SNUG 2004`
10. `Clifford Cummings SystemVerilog event scheduling regions race avoidance paper`
11. `Clifford Cummings SystemVerilog testbench design SNUG paper`
12. `Stuart Sutherland SystemVerilog testbench paper Sutherland HDL`
13. `Verification Academy directed testing UVM cookbook`
14. `Doulos SystemVerilog testbench tutorial directed test`
15. `site:sutherland-hdl.com testbench SystemVerilog directed`
16. `paradigm-works Sunburst Cummings SNUG SystemVerilog clocking block paper`
17. `Cummings "SystemVerilog Testbench Design" SNUG 2003 PDF`
18. `Verilab "Taming Testbench Timing" clocking block confusion PDF`
19. `Verification Academy directed test UVM sequence virtual sequence`
20. `Stuart Sutherland "SystemVerilog" "testbench" gotchas paper SNUG`
21. `Sutherland HDL papers SystemVerilog verification testbench 2010 2015`
22. `verificationacademy directed tests constrained random when to use directed`
23. `UVM users guide 1.2 Accellera sequences directed test PDF`
24. `DenseChip "Choosing the Methodology Mix" SystemVerilog`
25. `site:verificationacademy.com "directed" test sequence tlm`
26. `"directed tests" "constrained random" Verification Academy UVM`
27. `site:doulos.com directed test SystemVerilog verification`
28. `"directed test" SystemVerilog testbench best practices SNUG paper`
29. `"directed tests" bring-up verification constrained random UVM Siemens`
30. `"directed testing" Verification Horizons article`
31. `UVM test sequence directed test write_sequence start sequencer example Verification Academy`
32. `site:verificationacademy.com "directed testing" OR "directed tests"`
33. `self-checking testbench SystemVerilog reference model scoreboard best practice paper`
34. `Siemens EDA Verification Horizons directed test constrained random when to use`
35. `Cadence verification guide directed test constrained random SystemVerilog`
36. `Synopsys verification methodology guide directed tests UVM`
37. `Verification Academy "Directed Testing" article UVM test`
38. `verificationacademy "Understanding the Two Main Testing Approaches"`
39. `site:verificationacademy.com "directed" "constrained-random" test`
40. `site:blogs.sw.siemens.com directed test verification`
41. `Verification Horizons directed testing constrained random 2020 2024`

Crossref (via `feynman_science_database_search`) queries:

1. `Writing Testbenches using SystemVerilog Janick Bergeron`
2. `Verification Methodology Manual for SystemVerilog Bergeron Cerny Hunter Nightingale`
3. `SystemVerilog for Verification A Guide to Learning the Testbench Language Features Spear Tumbush`
4. `IEEE Standard for SystemVerilog Unified Hardware Design Specification and Verification Language 1800-2023`

Direct fetch/download URLs are recorded in §1; local IEEE PDF path is listed in §1.

## 6. Coverage status

- **Directly checked:** IEEE 1800-2023 clauses 4.4.1, 4.8, 9.2.3, 14.2–14.4, 14.13, 14.16, 16.3, 16.5, 20.10, 21.6, 24.2, 24.4; Cummings & Salz 2006 sections 6–7 and Example 16; Cummings 2025 sections 4–7 and Examples 1–9; Verilab 2012 Guidelines #1–#11 and Code Examples 3-1, 3-2, 3-3, 8-1; Sutherland et al. 2007 §3.1 and §3.10; Doulos UVM primer, Easier UVM guidelines, coverage-driven methodology, and testbench-automation tutorial text; UVM 1.2 User's Guide architecture, sequence/test/virtual-sequence/checking sections; Bergeron 2006 directed-testbench and directed-testcase sections; VMM 2006 Rules/Recs 2-17, 2-23 through 2-26 and response-checking discussion; Spear & Tumbush 2012 §1.4–1.5; Verification Academy thread 42568 posts; UVM Cookbook "Testbench Architecture" intro; Siemens EDA UVM Cookbook (2021) sequence-article comment and `+UVM_TIMEOUT` command-line entry.
- **Partial / metadata only:** Sutherland & Mills 2006 (TOC only); Sutherland & Mills 2003 (title/abstract only); UVM Cookbook "Sequences" (not readable); Cadence forum (not readable); Verification Academy cookbook page dates (search metadata only).
- **Not investigated in T1:** concrete public repositories (T2); a consolidated anti-pattern catalogue and formal/cocotb comparison (T3); quantitative/empirical studies; current IEEE 1800-2023 program-block portability across simulators (separate research task).
- **Unverified claims to keep out of the final article unless checked later:**
  - Any claim about the UVM Cookbook "Sequences" page content.
  - Any claim from the Cadence forum or Scribd guide.
  - Any claim from the IJCA 2015 paper title (not read).
  - The exact publication date/author of Doulos pages (none shown in fetched HTML).
  - The statement that IEEE 1800-2023's official landing page URL is accessible via automated fetch (it returned HTTP 403 to curl here).
