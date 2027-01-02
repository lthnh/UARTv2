# Self-review and verification: SystemVerilog program blocks in testbenches

Reviewer: lead agent (direct-search mode; no verifier/reviewer subagents used)
Date: 2027-01-01
Candidate reviewed: `outputs/.drafts/sv-program-block-testbenches-cited.md`

## Checks performed
- Compared every normative claim about program blocks against IEEE Std 1800-2023 Clause 24, read from the local PDF text (`/tmp/ieee1800-2023.txt`), especially 24.2, 24.3, 24.3.1, 24.3.2, 24.4, 24.5, and 24.7.
- Checked exact quotations and paraphrases against Dave Rich (2009), Verification Academy UVM Cookbook glossary, Stack Overflow Q 18406092 (via Stack Exchange API), and Cummings SNUG 2025 PDF text (`/tmp/cummings2025.txt`).
- Checked the Verilator claim against current `docs/guide/languages.rst` from the Verilator master branch and verified issue #7688 and PR #9527 states through the GitHub API.
- Checked that source URLs resolve: IEEE 1800-2023 page, Siemens blog, Verification Academy glossary, Cummings PDF, UVM 1.2 User's Guide PDF, Verilator docs, issue #7688, and PR #9527 returned HTTP 200. Stack Overflow HTML returned HTTP 403 to curl but was subsequently confirmed directly in a browser on 2027-01-01: the question loaded after the Cloudflare check, the accepted answer (ID 18409748, score 10) was marked with the green accepted check, and its full text was read and reconciled with the report's claims.
- Searched the UVM 1.2 User's Guide text for program-block prescription; found no statement making programs an architectural requirement.
- Re-read the final candidate for overstatement, single-source critical claims, and lifecycle/scheduling errors.

## Findings

### FATAL
None.

### MAJOR
1. **Fixed:** An earlier version of Section 2 could be read as saying clocking blocks fully replace everything a program does. IEEE 1800-2023 24.4 explicitly notes that clocking-block input sampling addresses a single clocking block, and that with multiple overlapping/simultaneous clocks, clock-processing order remains a potential race source that Reactive-region execution can address. The candidate now states this narrow multi-clock exception and keeps the recommendation qualified.
2. **Fixed:** Added the narrow case where Reactive scheduling across overlapping clocks is a deliberate requirement, so the report does not imply an absolute "never use" rule.

### MINOR
1. The evidence supports a strong practical default, not a measured adoption rate. The report labels this limitation explicitly.
2. UVM guidance is established through the UVM Cookbook glossary, Cummings' SNUG template, and the lack of an architectural requirement in the UVM 1.2 User's Guide. UVM does not formally prohibit program blocks; the report says so.
3. The Stack Overflow page is not retrievable by this environment's direct HTML fetch (403), but the relevant accepted-answer text was independently retrieved through the Stack Exchange API. The URL is still given for human readers with that provenance note.
4. The Verilator detail is current as of the 2026-12-07 merge and the current master docs. Program reactive support requires `--timing`; a team using an older release must re-check.

## Second-pass browser confirmation (2027-01-01)
- Opened `https://stackoverflow.com/questions/18406092/systemverilog-program-block-vs-traditional-testbench` in the BetterWright browser (headless). After the Cloudflare check, the canonical question page loaded with title "unit testing - SystemVerilog program block vs. traditional testbench - Stack Overflow".
- Confirmed the top answer has class `answer js-answer accepted-answer js-accepted-answer`, answer ID `18409748`, score 10, and the green accepted checkmark.
- Read the complete accepted answer. Confirmed it lists the program-block restrictions (no `always` procedures; no primitive, module, interface, or other program instances), Reactive-region scheduling via clocking blocks, `$exit`, and simulation termination. Confirmed the exact phrasing that "the trend seems to be in favor of abandoning program blocks" and that the choice "comes down to a methodology preference."
- Evidence capture: browser checklist `stackoverflow-program-block-check`, proof artifact `/home/thomasle/.betterwright/artifacts/85b42e1702877c85/pi-evidence-1798821811194-b71c67.png`.

## Assessment
No unsupported critical claims remain. The central conclusions (legal but not necessary; module + clocking blocks is the safer default; narrow legacy/multi-clock exceptions; tool configuration caveat) are each supported by the LRM and at least two independent sources. Confidence is high for normative behavior and moderate for industry-wide adoption, which is not empirically measured.
