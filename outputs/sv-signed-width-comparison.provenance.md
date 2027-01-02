# Provenance: SystemVerilog signed/unsigned, width-mismatch comparison, and sign extension

- **Date:** 2026-12-31
- **Rounds:** 1 research round + browser follow-up + IEEE 1800-2023 standard check (direct search; 10 search queries; 6 fetched sources + 3 Stack Overflow threads via BetterWright + official 1800-2017 PDF (local) + official 1800-2023 PDF)
- **Sources consulted:** IEEE Std 1800-2023 official PDF (clause 11, pp. 299–303); IEEE 1800-2017 clause 11 mirror; Sutherland & Mills SNUG 2006 "Standard Gotchas" paper and presentation; Verification Academy threads 31298 and 41247; DenseChip "Sign Extension, Zero Extension and Casting"; svparse `sign-compare` lint rule; Stack Overflow 44858392, 71051611, 53705493
- **Sources accepted:** IEEE Std 1800-2017 official PDF (local) and IEEE Std 1800-2023 PDF (authoritative); IEEE 1800-2017 chapter-11 mirror; Sutherland & Mills SNUG 2006 paper/presentation; Verification Academy 31298 and 41247; DenseChip tutorial; svparse lint rule; Stack Overflow 44858392 and 71051611
- **Sources rejected:** Stack Overflow 53705493 (VHDL `std_logic_signed`, out of scope)
- **Verification:** PASS WITH NOTES (see outputs/.drafts/sv-signed-width-comparison-verification.md)
- **Plan:** outputs/.plans/sv-signed-width-comparison.md
- **Research files:** outputs/.drafts/sv-signed-width-comparison-research-direct.md
- **Drafts:** outputs/.drafts/sv-signed-width-comparison-draft.md, outputs/.drafts/sv-signed-width-comparison-cited.md
