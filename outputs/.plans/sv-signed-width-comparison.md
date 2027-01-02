# Plan: SystemVerilog signed/unsigned, width mismatch comparison, sign extension

## Key questions
1. What are the exact SystemVerilog (IEEE 1800) rules for expression sizing, sign-extension, and signedness propagation in mixed signed/unsigned and different-width comparisons?
2. What are the best-practice patterns to avoid width/sign gotchas (casts, `$signed`/`$unsigned`, explicit sizing, matching widths, sized literals)?
3. What do prominent references/experts (IEEE 1800, Sutherland, Cummings, Verification Academy, Stack Overflow) recommend, and where do they disagree or note tool caveats?
4. How should sign extension be done explicitly (`{{n{signbit}}, x}`, `$signed`, assignment to wider signed target) and what pitfalls exist?

## Scope
Narrow language-semantics explainer, not a survey. Direct search by lead (no researcher subagents), 3+ distinct queries, fetch official/authoritative pages.

## Evidence needed
- IEEE 1800 reference-manual/standard text on expression bit length and signedness (or credible summaries quoting it).
- Sutherland papers (e.g. "Standard Gotchas: Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know", "Verilog and SystemVerilog Gotchas").
- Verification Academy / Stack Overflow threads on signed/unsigned comparison and sign extension.
- Linter/tool guidance (e.g. Verilator, slang, Synopsys/Questa lint rules) if reachable.

## Scale decision
Direct search (narrow explainer; answerable in <10 fetches, no decomposition needed).

## Task ledger
- [x] T1: Search 3+ angles (semantics, best practice, sign extension)
- [x] T2: Fetch and record notes in outputs/.drafts/sv-signed-width-comparison-research-direct.md
- [x] T3: Write draft
- [x] T4: Cite with verified URLs
- [x] T5: Self-review/verification
- [x] T6: Deliver + provenance

## Verification log
- (pending)

## Decision log
- Direct search mode chosen: narrow language-semantics explainer, no subagents.

## Completion notes
- Direct-mode research completed; 7 cited URLs verified HTTP 200.
- Stack Overflow fetches blocked (403); excluded from decisive claims.
- Verification self-review: PASS WITH NOTES; delivered to outputs/sv-signed-width-comparison.md and outputs/sv-signed-width-comparison.provenance.md.
