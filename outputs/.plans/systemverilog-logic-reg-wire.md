# Plan: SystemVerilog `logic`, `reg`, and `wire`

## Key questions
1. What is the category difference between `logic`/`reg` (data type / variable) and `wire` (net type)?
2. Is `reg` equivalent to `logic` in SystemVerilog? Any remaining differences or illegal uses?
3. When is `logic` a variable vs a net, especially in module ports (input/output/inout) and under `default_nettype`?
4. What are the practical rules for drivers: procedural assignment, `assign`, multiple drivers, 4-state behavior, and synthesis?
5. What common misconceptions does the linked Stack Exchange answer raise?

## Evidence needed
- IEEE Std 1800-2023 primary text (local PDF `IEEE 1800-2023.pdf`): clauses on variables, nets, data types (`reg`/`logic`), port declaration defaults, connection rules.
- Linked Electronics Stack Exchange Q&A (user-supplied URL).
- Secondary sources for practical synthesis/tool context (Sutherland SNUG 2013 paper), used only as corroboration.

## Scale decision
Narrow "what is X" explainer. **Direct search only — no researcher subagents.** Minimum 3 distinct queries plus targeted primary-source reads.

## Task ledger
- [x] Read linked Stack Exchange page and record claims (via Stack Exchange API; direct fetch returned 403, later loaded successfully in BetterWright browser after Cloudflare challenge cleared).
- [x] Run >=3 direct searches (7 distinct queries covering definition/history, semantics/mechanism, current usage/comparison).
- [x] Extract exact LRM clauses from local IEEE 1800-2023 text: nets/variables (6.5), wire/tri nets (6.6.1), net declarations (6.7/6.7.1), variable declarations (6.8), data types/reg-logic (6.11/6.11.2), default_nettype (22.8), ports (23.2.2.3), connection rules (23.3.3).
- [x] Write research notes to `outputs/.drafts/systemverilog-logic-reg-wire-research-direct.md`.
- [x] Write draft `outputs/.drafts/systemverilog-logic-reg-wire-draft.md`.
- [x] Cite/verify sources in `outputs/.drafts/systemverilog-logic-reg-wire-cited.md`.
- [x] Self-review in `outputs/.drafts/systemverilog-logic-reg-wire-verification.md`; fixed FATAL issues.
- [x] Deliver `outputs/systemverilog-logic-reg-wire.md` + provenance sidecar.

## Verification log
- Plan created 2027-01-01.
- Primary source verified: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf` (pdfinfo: IEEE Std 1800-2023, revision of 1800-2017).
- Stack Exchange Q&A retrieved via API 2.3 (`/tmp/se_answers.txt`); direct HTML fetch returned 403, then independent browser check loaded the page successfully via BetterWright (Cloudflare "Just a moment..." cleared; top answer Dave_59, score 4; edited by Seth P).
- Sutherland SNUG 2013 PDF fetched HTTP 200 (`/tmp/synth_sv.txt`).
- Self-review status: PASS WITH NOTES (see `outputs/.drafts/systemverilog-logic-reg-wire-verification.md`).

## Decision log
- Slug: `systemverilog-logic-reg-wire` (4 words, descriptive).
- Local primary source is `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf` (pdfinfo confirms IEEE Std 1800-2023, revision of 1800-2017); cite it as IEEE 1800-2023.
- Direct mode: no verifier/reviewer subagents; self-cite and self-review per instructions.
