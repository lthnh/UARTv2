# T3 brief: Anti-patterns, self-checking techniques, and methodology placement

Goal: gather evidence on what to avoid and what to include in directed SystemVerilog testbenches, including self-checking techniques and when directed tests are the right tool.

Scope:
- Common pitfalls: race conditions in testbenches, sampling at clock edges vs `#delays`, missing self-checks, infinite/hanging waits without timeout, hard-coded magic numbers, printing-only "waveform inspection" tests, dependence on simulator ordering, `program` vs module pitfalls, multiple drivers, clocking-block misuse, testbench coding standards.
- Self-checking techniques: golden reference models, scoreboards/queues, transaction tasks, `$fatal`/`$error`/`$finish`, assertions (immediate/concurrent), SVA bind, timeouts/watchdogs, plusargs for seeds/parameters, verbose logging, deterministic seeds, covering both pass and fail (negative) tests, protocol checks, reset tests, backpressure tests.
- Methodology placement: differences and trade-offs directed vs constrained-random vs UVM vs formal vs cocotb; how UVM runs directed sequences; Testbench architecture (DUT, interface, tests, env).
- Authoritative sources: Verification Academy, Sutherland, Doulos, Stack Exchange/Stack Overflow answers by known verification engineers, simulator docs (Verilator, Xcelium, Questa, VCS), UVM guide.
- Record exact search queries used and any access failures.

Deliverable: write `outputs/.drafts/sv-directed-testbench-examples-research-T3.md` with:
- Source list (title, author/year, URL, access status)
- Findings tied to pitfalls and checklist
- Concrete code patterns with citations
- Caveats/conflicts
- Exact search queries used
