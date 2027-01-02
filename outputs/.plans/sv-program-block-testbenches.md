# Plan: Should testbenches use SystemVerilog `program` blocks?

## Key questions
1. What does a SystemVerilog `program` block actually change (scheduling region, race avoidance, allowed constructs), per IEEE 1800-2023?
2. What was the original testbench rationale, and what does the standard itself say about `program` and testbench use?
3. Do simulators, linters, and verification methodologies support or recommend `program` blocks in practice?
4. What are the alternatives (`module` testbench + clocking blocks, `interface`, UVM), and when is `program` still justified?
5. Bottom line: default recommendation, exceptions, and migration/compatibility caveats.

## Evidence needed
- IEEE Std 1800-2023 primary clauses: program construct/declaration, program scheduling semantics, clocking blocks, `final`, and any explicit testbench guidance.
- Authoritative practitioner sources from verification experts (e.g., Sutherland, Verification Academy, Stack Exchange) explaining rationale and pitfalls.
- Current tool-support evidence (simulator docs or user reports) for at least major open-source and commercial flows.
- Methodology guidance (UVM / verification academy) on whether `program` is recommended.

## Scale decision
Narrow applied best-practice question with standards and tool-support dimensions. **Direct search only — no researcher subagents.** A handful of authoritative primary and secondary sources plus targeted local LRM reads should resolve it.

## Task ledger
- [x] Run >=3 distinct searches covering definition/history, mechanism/semantics, and current practice/tool support.
- [x] Extract relevant clauses and exact section references from local IEEE 1800-2023 PDF.
- [x] Read authoritative practitioner and tool-support sources; record URLs, access status, and claims.
- [x] Write research notes to `outputs/.drafts/sv-program-block-testbenches-research-direct.md`.
- [x] Write draft to `outputs/.drafts/sv-program-block-testbenches-draft.md`.
- [x] Add verified citations to `outputs/.drafts/sv-program-block-testbenches-cited.md`.
- [x] Self-review in `outputs/.drafts/sv-program-block-testbenches-verification.md`; fix FATAL issues.
- [x] Deliver `outputs/sv-program-block-testbenches.md` + provenance sidecar.

## Verification log
- 2027-01-01: Plan created.
- 2027-01-01: Searched 20+ queries across LRM semantics, practitioner guidance, UVM practice, and tool support.
- 2027-01-01: Read IEEE 1800-2023 Clause 24 text from local PDF extracted at `/tmp/ieee1800-2023.txt` (24.2, 24.3, 24.3.1, 24.3.2, 24.4, 24.5, 24.7).
- 2027-01-01: Read Dave Rich (Siemens, 2009), Verification Academy glossary and forum threads, Stack Overflow Q 18406092 via API, Cummings SNUG 2025 PDF (sections 5.3.1-5.3.2), UVM 1.2 User's Guide, Verilator current language docs and GitHub issue history (#7688, #9527).
- 2027-01-01: Direct fetch failed for Stack Overflow HTML (403) and Accellera forum (403); Stack Overflow content retrieved through official Stack Exchange API. Sutherland 2003 PDF failed extraction and was not used.
- 2027-01-01: Verified cited URLs: eight returned HTTP 200; Stack Overflow HTML returned 403 to curl but was then confirmed directly in a headless browser (canonical URL, accepted answer ID 18409748, score 10). Confirmed Verilator issue #7688 closed and PR #9527 merged on 2026-12-07.
- 2027-01-01: Drafted, cited, and self-reviewed. Fixed two MAJOR issues: (1) overstated clocking-block equivalence, (2) omitted narrow multi-clock Reactive-scheduling case. No FATAL findings. Final candidate: `outputs/.drafts/sv-program-block-testbenches-cited.md`.
- 2027-01-01: Second-pass browser confirmation of Stack Overflow Q 18406092 completed; all three browser checklist items proven and audited.

## Decision log
- Slug: `sv-program-block-testbenches` (3 words).
- Direct mode: no verifier or reviewer subagents; self-citation and self-review per instructions.
- Local primary source: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`.
- Bottom-line decision: default recommendation is no `program` for new testbenches; use a module-based testbench with interfaces, clocking blocks, and classes/UVM. Treat `program` as a legacy or narrowly justified choice, not an industry default.
- Delivery decision: no `revised.md`; the corrected cited draft is final. Verification PASS after direct browser confirmation of Stack Overflow Q 18406092; industry adoption remains unmeasured.
- Current-tool nuance: Verilator added proper Reactive-region program scheduling on 2026-12-07 (PR #9527), but only under `--timing` and C++20; otherwise programs run in Active. Avoid claiming program blocks are unsupported.
