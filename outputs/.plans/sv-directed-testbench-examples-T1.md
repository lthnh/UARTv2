# T1 brief: Authoritative guidance on directed SystemVerilog testbenches

Goal: gather authoritative, citable guidance on what makes a *directed* SystemVerilog testbench good, and canonical code patterns.

Scope:
- Practitioner/industry sources: Clifford Cummings SNUG papers (e.g., "SystemVerilog Testbench Design", "SystemVerilog: The Next Generation", clocking-block papers), Stuart Sutherland (Sutherland HDL) papers, Verification Academy / Verification Horizons, Doulos, Synopsys/Siemens/Cadence verification guides, UVM User's Guide (directed tests within UVM / module-based tests).
- Verification methodology: when directed tests are recommended vs constrained-random, directed-test structure in UVM (uvm_sequence on a sequencer, virtual sequences), module-based testbench style, cocotb/directed hybrids only if directly relevant.
- Standard context: IEEE 1800-2023 testbench-relevant constructs (clocking blocks, program vs module, timing controls, assertions, final) if needed for claims — cite clause/section. A local PDF is at `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf` (use pdftotext if useful; do not spend excessive time).
- Include concrete short code snippets or patterns from the source where available (DOI/URL-friendly). Do not invent code or quotes.

Also capture search terms used and access failures. If a PDF cannot be parsed, continue from metadata/abstract/HTML/blog mirror and note it.

Deliverable: write `outputs/.drafts/sv-directed-testbench-examples-research-T1.md` with:
- Source list (title, author, year, URL, access status)
- Key findings tied to the plan's questions
- Concrete patterns/idioms with citations
- Caveats/conflicts
- Exact search queries used
Mark anything unverified.
