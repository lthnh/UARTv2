# Provenance: Should you use SystemVerilog `program` blocks in testbenches?

- **Date:** 2027-01-01
- **Rounds:** 1 direct research round; citation pass; self-review pass
- **Sources consulted:** IEEE Std 1800-2023 Clause 24 (local PDF); Dave Rich, "Are Program Blocks Necessary?" (Siemens EDA, 2009); Verification Academy UVM Cookbook glossary; Stack Overflow Q 18406092 and its accepted answer (via Stack Exchange API); Verification Academy forum threads 40127, 39276, and 29133; Clifford E. Cummings, SNUG Silicon Valley 2025 UVM testbench template; Accellera UVM 1.2 User's Guide; Verilator language-support documentation; Verilator issue #7688 and PR #9527; plus search results used for discovery
- **Sources accepted:** 8 cited sources ([1]–[8] in the report): IEEE 1800-2023; Dave Rich 2009; Verification Academy glossary; Stack Overflow Q 18406092; Cummings SNUG 2025; UVM 1.2 User's Guide; Verilator docs; Verilator issue #7688 / PR #9527
- **Sources rejected:** Accellera forum topic 1665 (HTTP 403); Sutherland 2003 SNUG PDF (invalid/failed PDF extraction); tutorial and vendor blog pages not needed after primary/expert sources were secured
- **Verification:** PASS
  - All cited URLs were verified: HTTP 200 for IEEE, Siemens, Verification Academy, Cummings PDF, UVM User's Guide, Verilator docs, issue #7688, and PR #9527; Stack Overflow was confirmed directly in a headless browser on 2027-01-01 (accepted answer ID 18409748, score 10, green accepted checkmark).
  - The IEEE standard was read from the local PDF. Industry-wide adoption is not empirically measured; the recommendation is based on normative behavior, practitioner guidance, and simulator documentation.
  - One MAJOR self-review issue was caught and fixed: the report acknowledges IEEE 1800-2023 Clause 24.4's multi-clock case, where Reactive-region program scheduling can add a guarantee beyond clocking-block sampling alone.
  - Browser proof: `/home/thomasle/.betterwright/artifacts/85b42e1702877c85/pi-evidence-1798821811194-b71c67.png`
- **Plan:** outputs/.plans/sv-program-block-testbenches.md
- **Research files:** outputs/.drafts/sv-program-block-testbenches-research-direct.md; outputs/.drafts/sv-program-block-testbenches-draft.md; outputs/.drafts/sv-program-block-testbenches-cited.md; outputs/.drafts/sv-program-block-testbenches-verification.md
