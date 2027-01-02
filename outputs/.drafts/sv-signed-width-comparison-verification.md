# Verification — sv-signed-width-comparison (self-review, direct mode)

## Checks performed
- IEEE Std 1800-2017 official PDF (local: /media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2017.pdf) extracted and verified: §11.6.1 Table 11-21, §11.8.1–§11.8.4 match the cited wording and clauses. Diff vs 1800-2023: only Table 11-21 unsized-constant row changed ("Same as integer" -> "At least 32 bits"); §11.8.1 title and LHS-independence bullet already existed in 2017.
- IEEE Std 1800-2023 official PDF (https://iccircle.com/static/upload/img20240319175450.pdf) downloaded and clause 11 (§11.6.1 Table 11-21, §11.8.1–§11.8.4) extracted and compared: rules unchanged from 1800-2017; §11.8.1 retitled "Rules for expression types" with added left-hand-side independence bullet; §11.8.3/§11.8.4 confirm assignment sign-extension and x/z fill.
- All cited URLs verified reachable: IEEE chapter-11 mirror, Sutherland paper PDF, Sutherland presentation PDF, two Verification Academy threads, DenseChip page, svparse GitHub rule (all HTTP 200 via curl); Stack Overflow 44858392 and 71051611 read successfully via BetterWright browser (plain fetch returned HTTP 403).
- Core rules cross-checked between IEEE 1800-2017 clause 11 text mirror (§11.6.1, §11.8.1, §11.8.2), Sutherland/Mills SNUG 2006 gotchas paper, Verification Academy thread 31298 (Dave Rich), Verification Academy thread 41247, DenseChip tutorial, and Stack Overflow threads 44858392 and 71051611.
- Worked example `4'sd1 < -3'sd4` traced line-by-line against IEEE §11.8.2 order of evaluation and matches the fetched thread.
- Context-determined destination-width example (`4'sd2 - i1`, `$unsigned()` self-determined) cross-checked against SO 44858392 and §11.8.2.
- `$signed` / size-cast ordering example (`$signed(8'(x))` vs `8'($signed(x))`) matches DenseChip's testbench assertions.
- Claim "comparison operands size to max of two operand sizes, result 1-bit unsigned" matches §11.6.1 and SO 71051611 (Table 11-21).
- Claim "if any operand unsigned, result unsigned" matches §11.8.1 quoted text.
- Claim "concatenation/bit-select/part-select/comparison results unsigned" matches §11.8.1 quoted text.
- SO 53705493 read and rejected as out-of-scope VHDL.
- Every critical claim in the cited draft has an inline source marker.

## Findings
### FATAL
- None.

### MAJOR
- None.

### MINOR
- IEEE 1800-2017 official PDF and 1800-2023 PDF both verified; the report cites both. Earlier claim that 2023 retitled §11.8.1 / added the LHS-independence bullet was corrected (both existed in 2017).
- Sutherland presentation page-level claims (pp. 16, 34) came from search snippets; the companion SNUG 2006 paper PDF was fetched directly. Presentation URL itself is live (HTTP 200).
- SO 44858392 is a community Q/A; its claim is used only as corroboration consistent with §11.8.2 and the VA thread.
- Simulator/lint tool coverage (Verilator, VCS, Questa, Xcelium) was not exhaustively surveyed; the lint recommendation is generic plus one concrete open-source rule.

## Verdict
PASS WITH NOTES (no fatal/major issues; 2023 standard verification completed; remaining minor caveats in Open questions).
