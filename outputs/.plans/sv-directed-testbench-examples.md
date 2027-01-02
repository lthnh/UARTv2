# Plan: Examples of good SystemVerilog directed testbenches

## Key questions
1. What makes a directed SystemVerilog testbench "good" — structure, self-checking, determinism, diagnostics, maintainability — as opposed to ad-hoc stimulus scripts?
2. Which publicly available, reputable examples demonstrate these qualities (open-source HDL repos, textbook/practitioner examples, simulator test suites)?
3. What concrete SV idioms recur in those examples: interfaces, clocking blocks, tasks/sequences, reference models/scoreboards, timeouts, error injection, assertions, plusargs, logging?
4. How do directed testbenches relate to constrained-random, UVM, cocotb, and formal — when is directed the right choice?
5. What common anti-patterns and pitfalls should be avoided (races, `#delay`-driven sampling, missing checks, infinite waits, hidden constants)?
6. Bottom line: a practical checklist and a short annotated list of examples, including one or two UART-relevant ones (the host repo is a UART project).

## Evidence needed
- Authoritative practitioner guidance: Cummings SNUG papers, Sutherland, Verification Academy, Doulos, UVM/verification methodology docs on directed tests.
- At least 4-6 concrete public source examples (repositories or published listings) with file paths/URLs and code-level specifics showing good practice.
- Primary standard context (IEEE 1800-2023 testbench semantics — clocking blocks, program vs module, assertions) where claims depend on it; local copy at `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`.
- Counter-examples / anti-pattern sources (practitioner writeups, lint/simulator docs, QA threads).
- Local repo context: `tb/tb_baud_rate_gen.sv`, `tb/tb_uart_tx.sv` (UART project; not to be edited).

## Scale decision
Broad survey of examples plus methodology and pitfalls, with a UART-relevant angle. Decomposition helps: three researcher subagents in parallel — (T1) authoritative guidance and canonical testbench patterns, (T2) concrete public code examples, (T3) anti-patterns, self-checking/assertion techniques, and directed-vs-other methodology sources. Then verifier and reviewer subagents per protocol.

## Task ledger
- [x] Write per-researcher briefs (`-T1.md`, `-T2.md`, `-T3.md`).
- [x] Write workflow script and launch 3 researchers in parallel.
- [x] While running: inspect local repo testbenches and local primary source availability.
- [x] Collect results; verify each output file exists; note `ok`/error per child.
- [x] Synthesize draft (`-draft.md`) from research notes.
- [x] Run verifier -> `-cited.md` (copied from artifact path; 355 lines, 58 sources).
- [x] Run reviewer -> `-verification.md` (no FATAL; 2 MAJOR, 12 MINOR); fixed MAJORs and minors in `-revised.md`.
- [x] Deliver `outputs/sv-directed-testbench-examples.md` + provenance sidecar.

## Verification log
- 2027-01-02: Plan created. Scale: 3 researchers (survey).
- 2027-01-02: Launched 3-researcher workflow `2600dc1f-619a-4c52-9afc-5b2321dc8941`; all three completed `ok: true` and wrote T1/T2/T3 files (verified on disk: 55 KB / 61 KB / 64 KB).
- 2027-01-02: T2 verified HTTP 200 for all 25 cited URLs and pinned commit hashes; none of the example TBs were simulated (static source reading only).
- 2027-01-02: Local context checked: `tb/tb_baud_rate_gen.sv` (reference-counter immediate assertion + `$error`), `tb/tb_uart_tx.sv` (stub, 21 lines); local IEEE 1800-2023 PDF exists for primary standard checks (used by T1/T3).
- 2027-01-02: Draft written to `outputs/.drafts/sv-directed-testbench-examples-draft.md`.
- 2027-01-02: Verifier added inline citations + 58 numbered sources -> `-cited.md` (verified all URLs; 59/60 HTTP 200, IEEE landing 403 to curl).
- 2027-01-02: Reviewer verdict PASS WITH REVISIONS: 0 FATAL, 2 MAJOR (W1 watchdog citation mismatch: common_cells/VeeR have no simulation-time watchdog, only personal UART [48] does; W2 coverage-recurrence overstated: 0/7 surveyed SV examples has functional coverage), 12 MINOR. All fixed in `-revised.md`; no second review pass (protocol requires rerun only for FATAL). Residual notes: forum threads JS-only, exit-status behavior untested, no simulations run.
- 2027-01-02: Delivered `outputs/sv-directed-testbench-examples.md` + provenance sidecar.

## Decision log
- Slug: `sv-directed-testbench-examples` (4 words).
- Use 3 researchers (survey + comparisons); verifier and reviewer required after synthesis.
- Local IEEE 1800-2023 PDF may be used for primary standard claims if needed.
- Final deliverable in `outputs/`, not `papers/` (practical engineering brief).
