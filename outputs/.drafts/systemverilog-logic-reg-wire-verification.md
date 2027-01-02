# Self-review & verification: SystemVerilog `logic`, `reg`, `wire`

Date: 2027-01-01. Mode: direct search (no verifier/reviewer subagents).

## Checks performed
1. **Primary standard, direct quotes/reads** — `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf` (pdfinfo confirms IEEE Std 1800-2023, revision of 1800-2017; extracted to `/tmp/sv2023.txt`).
   - §6.5 nets vs variables, multiple-driver rules for variables vs nets.
   - §6.6.1 wire/tri nets functionally identical, resolved multiple drivers.
   - §6.7 / §6.7.1 net types, implicit `logic` data type (`wire w` == `wire logic w`), `reg` lexical restriction after a net type keyword.
   - §6.8 variable declarations and `var`.
   - §6.11 / §6.11.2 `logic` and `reg` are the same 4-state type; `reg` naming note.
   - §22.8 `default_nettype` (`wire` default, `none` requires explicit nets).
   - §23.2.2.3 port defaults and LRM examples `mh5`–`mh12`; `input logic` is a net, `output logic` is a variable.
   - §23.3.3.2–§23.3.3.3 variable/net connection rules; unconnected input variable = default initial value (X); unconnected input net = `z`; `inout` must be a net; `ref` must be a variable and connected.
2. **User-supplied Stack Exchange link** — direct HTML fetch returned HTTP 403. Retrieved question/answers via Stack Exchange API 2.3 (`/questions/331393` and `/answers?filter=withbody`); content saved to `/tmp/se_answers.txt`. Confirmed: dave_59 answer states `reg`/`logic` are keyword synonyms and `logic` is a data type while `wire` is a net type; supplementary answer gives the historical 3.1 (2004) framing (marked as unverified background).
3. **Secondary synthesis guidance** — Sutherland HDL SNUG 2013 PDF fetched HTTP 200 and text extracted to `/tmp/synth_sv.txt`. Read §2.1–2.3: `input logic`/`input bit` examples match LRM; `output logic` variable; "Synthesis treats bit and logic the same. 2-state and 4-state value sets are for simulation"; wire/tri permit and resolve multiple drivers. Corrected an earlier draft sentence that implied synthesis treats them differently.
4. **Browser check (BetterWright)** — 2027-01-01: opened the exact user-supplied URL in the persistent browser tool. First response was Cloudflare "Just a moment..."; after waiting for `#question-header`, the challenge cleared and the page loaded at the canonical URL with title "what is the difference between logic,reg and wire in system verilog?? explaination with an example would be helpful - Electrical Engineering Stack Exchange". DOM checks: 2 answers sorted by highest score; answer 331400 score 4, body "There is absolutely no difference between reg and logic in SystemVerilog except for the way they are spelled - they are keyword synonyms..."; page shows answered Sep 27, 2017 by Dave_59 and edited Jul 19, 2023 by Seth P; answer 710611 score 1 by Harry. Evidence checklist items `open-se-question` and `read-question-and-answers` proved and audit returned ready=true/audited=true.
5. **Path check** — directory listing shows actual file is `IEEE 1800-2023.pdf` (not `IEEE 1801-2023.pdf`); pdfinfo confirms title. Corrected plan, research notes, draft, and cited files.
5. **URL reachability** — Sutherland PDF HTTP 200; Stack Exchange page blocked to automated fetch (403) but question link is the canonical URL returned by the API and content retrieved via API; IEEE standards page returned 403 to curl, so the standard is cited by local file path + exact title/clause, not a live URL.

## Findings
- **FATAL (fixed before delivery):** Initial chat answer in this session claimed `input logic` was a variable port. IEEE 1800-2023 §23.2.2.3 and LRM example `mh5(input x) // input wire logic x` establish that `input logic` is a net (`input wire logic`). Final report states and explains the correct rule.
- **FATAL (fixed before delivery):** Plan/notes/draft initially misnamed the local standard file as `IEEE 1801-2023.pdf`. Actual file is `IEEE 1800-2023.pdf`; pdfinfo verified title. All artifacts corrected.
- **MAJOR (fixed before delivery):** Draft said synthesis may treat 2-state and 4-state differently; Sutherland explicitly says synthesis treats `bit` and `logic` the same and the distinction is for simulation. Corrected in draft and cited files.
- **MINOR (not blocking):** Strange/little-used forms such as `input reg [7:0] x` under SV grammar and legacy tool dialects were not tested; listed as an open question.
- **MINOR (not blocking):** `default_nettype none` behavior for `input logic` is derived from §22.8 + §23.2.2.3, not empirically tested with a simulator.
- **MINOR (not blocking):** 2004 SystemVerilog 3.1 historical claim comes from a Stack Exchange answer; not checked against a 2004 LRM copy.
- **Minor (fixed):** First plan task checkbox for LRM extraction updated to done.

## Verification status
**PASS WITH NOTES.** Primary claims are grounded in IEEE Std 1800-2023 clauses read directly from the local PDF, corroborated by the linked Stack Exchange Q&A and Sutherland SNUG 2013. Not performed: simulator/lint/synthesis runs, and independent verification of the historical 2004 claim.
