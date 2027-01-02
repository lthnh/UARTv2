# T2 brief: Concrete public examples of good SystemVerilog directed testbenches

Goal: find and analyze real, publicly readable examples of good *SystemVerilog* directed testbenches (not primarily UVM environments, though simple directed tests inside UVM are acceptable if analyzed as such).

Look for:
- Reputable open-source HDL projects with simple self-checking directed SV testbenches: e.g., ZipCPU repos (wbuart / UART, AXI, DSP), lowRISC/OpenTitan, PULP, Ibex, PicoRV32, VexRiscv, LiteX, CVA6, OpenHW, SymbiYosys examples, cocotb? (skip Python), HDL simulators' own test suites, textbook companion repos (Cummings, Sutherland, Spear, Kilts), verification blogs with downloadable code.
- Focus on UART/serial testbenches if good ones exist (host project is a UART), but do not restrict to it.
- For each example: repo URL, exact file path(s), license if visible, approximate SV style (module vs program, clocking blocks, interfaces, tasks, reference model, scoreboard, timeout, assertions, plusargs, `$fatal`), why it is good, and any weaknesses.
- Prefer examples you actually fetch/read over search-result snippets. Verify URLs resolve (HTTP status or fetched content). Note dead or inaccessible links.
- Record exact search queries used.

Deliverable: write `outputs/.drafts/sv-directed-testbench-examples-research-T2.md` with:
- A ranked shortlist (5-10 examples; top 4-6 analyzed in depth) with URLs/file paths and access status
- Code-level observations (quote only short exact snippets with path)
- Reusable patterns and what each demonstrates
- Caveats (e.g., examples that are actually UVM/random, stale, or untested)
- Exact search queries used
