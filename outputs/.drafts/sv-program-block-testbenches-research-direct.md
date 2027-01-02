# Direct research notes: SystemVerilog `program` blocks in testbenches

## Search terms used
- `SystemVerilog program block testbench race scheduling IEEE 1800 recommended`
- `should I use SystemVerilog program block testbench Verification Academy`
- `SystemVerilog program block simulator support Verilator Icarus`
- `SystemVerilog program block testbench race scheduling recommended`
- `Stuart Sutherland SystemVerilog program block testbench paper`
- `SystemVerilog program block race avoidance clocking block paper Sutherland`
- `site:verilator.org program block reactive region`; `site:github.com/verilator/verilator "program" "reactive"`; `Verilator program block aliases modules 2025`
- `"program block" "not recommended" SystemVerilog testbench`; `SystemVerilog program block UVM testbench module instead`; `"program blocks" "clocking blocks" testbench best practice`
- `UVM testbench top module program block UVM standard`; `IEEE 1800.2 UVM testbench top-level module program`; `is program block needed for UVM SystemVerilog`
- `site:verificationacademy.com UVM testbench top module program block`; `site:verificationacademy.com "program block" "module" testbench`
- `site:standards.ieee.org IEEE 1800-2023 SystemVerilog standard`; `IEEE 1800-2023 pdf official`
- `"program blocks" SystemVerilog testbench 2024`; `"program block" SystemVerilog "not recommended" 2025`

## Primary standard: IEEE Std 1800-2023 (local PDF)
Local file: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`
Extracted text: `/tmp/ieee1800-2023.txt`
Publisher landing: https://standards.ieee.org/ieee/1800/7743/

Clause 24, "Programs":
- 24.1 General: testbench code; limitations.
- 24.2 Overview: A program provides (1) testbench entry point, (2) encapsulated scope for program-wide data/tasks/functions, and (3) scheduling in the reactive region set. A program and clocking blocks together support race-free design/testbench interaction, cycle/transaction-level abstraction, and a clear separator between design and testbench.
- 24.3 The program construct:
  - 24.3.1 Scheduling semantics: program construct serves testbench purposes; all program procedures execute in Reactive region set. Design modules execute in Active/NBA. Program constructs cannot use `always`; can use `initial`/`final`; can instantiate classes, use subroutines, declare variables. "In general, the body of a program block shall have no `always` procedures, primitives, UDPs, module or interface instantiations, or nested program declarations."
  - 24.3.2 Explicitly says program construct can have virtual interfaces and interface ports; programs are transparent; hierarchical references from outside program to program signals are an error.
  - 24.3.3 Simulation time: a `program` shall not be synthesized. A program can contain at most one `initial` and one `final`? Need check exact wording: extracted text says "A program shall contain at most one initial procedure and one final procedure"? Wait read output: "A program may contain one or more procedures, as well as other declarations... A program shall not contain any always procedures, primitives, UDPs, module or interface instantiation, or nested program declarations..." and "The initial procedure in a program is executed...".
  - "The simulation shall terminate when all initial procedures in all programs have ended." A program may terminate early via `$exit`; once all programs exit, simulation terminates. (Data point: program-only sim can end before forked class-based activity if not properly held.)
- 24.4 Eliminating testbench races: all design modules execute in Active/NBA; program construct is design/testbench entry point and provides reactive scheduling. Without clocking blocks, program code referencing design signals is more prone to race conditions. With clocking blocks, user dark portions of design and testbench can be race-free. "The clocking block is the key mechanism for avoiding race conditions." Multiple clocks still possible sources of races.
- 24.5 Blocking tasks; 24.6 Program-wide space; 24.7 Program control tasks ($exit, $finish, etc.).
- Standard does NOT state module cannot be a testbench, nor mandate program for testbenches. It frames program as a provided testbench construct, with benefit conditional on clocking blocks.

## Practitioner consensus

### Dave Rich, "Are Program Blocks Necessary?" (Siemens EDA / Verification Horizons, 2009-05-07)
https://blogs.sw.siemens.com/verificationhorizons/2009/05/07/programblocks/
- Program blocks came from Vera; designed around PLI/VCS scheduling semantics for race-free testbench interaction.
- "Program blocks came out of the donation of Vera to SystemVerilog" and were designed to mimic PLI. From Vera background they make sense; from a SystemVerilog-from-scratch viewpoint "they are just extra language baggage."
- Program only addresses two race conditions, both also covered by a clocking block: erroneous blocking assignments in sequential logic and erroneous nonblocking assignments in combinational gated-clock logic; these are DUT-internal races.
- "There's nothing a program block does that prevents races within your testbench." Relying on it can create "a false sense of security."
- If verification is split between design and testbench engineers, module-based TB with clocking blocks is enough; you should not need program block.

### Verification Academy UVM Cookbook glossary, "Program Block"
https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/glossary/
- Program block was created to mimic PLI scheduling; "Program blocks are not normally required in an OVM/UVM testbench."
- "Siemens EDA does not recommend their use."

### Clifford E. Cummings, SNUG Silicon Valley 2025, "uvmtb_template Files – An Efficient & Rapid Way To Create UVM Testbenches"
PDF URL: https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf
- Section 5.3.2 is titled "The Program Block Mistake & Avoidance".
- Exact quote: "The SystemVerilog program keyword 'enhancement' was a mistake. The only advantage the program had over a module is that it allowed stimulus to be applied to design inputs on the active clock edge without simulation race conditions … WHICH YOU SHOULD NEVER DO!"
- "If you are currently using program blocks and applying stimulus on the active clock edge, REPENT! ... Quit using the program statement in all testbenches (not just UVM testbenches)."
- Earlier section recommends stimulus driven 10-20% after active clock edge, not on edge, so clocking block output skew handles it; section 5.3.1 discusses proper clocking block timing.
- Template `top.sv` is a module; `module top;` with clock generator, interface, DUT, UVM run_test.

### Stack Overflow Q 18406092, "SystemVerilog: program block vs. traditional testbench"
https://stackoverflow.com/questions/18406092/systemverilog-program-block-vs-traditional-testbench
- Accepted answer (score 10): program cannot contain always, primitive, module, interface, other program; scheduling in Reactive region; `$exit`; simulation terminates when all program instances exit.
- Since IEEE 1800 classes can be defined/instantiated almost anywhere, "program blocks became less sufficient."
- "the trend seems to be in favor of abandoning program blocks" because equivalent results are available via clocking blocks and mailboxes/queues/associative arrays.
- "If you are planning to use UVM, then a non-program blocks test bench might work better for you."
- Answer also says debate is methodology-dependent and still likes programs personally; not a universal ban.
- Second answer by dave_59: "I do not recommend using program blocks - use a module instead."

### Verification Academy forum threads
- https://verificationacademy.com/forums/t/program-block/40127 — 2022 thread; reply: "It is not recommended to use program blocks"; points to Siemens article.
- https://verificationacademy.com/forums/t/system-verilog-program-block/39276 — reply: "You should never use program blocks. Use a module instead."
- https://verificationacademy.com/forums/t/uvm-testbench-execution-without-program-block/29133 — Dave_59: ignore program blocks; use modules; procedural code runs in the region where its thread starts; SystemVerilog does not intrinsically label code design vs testbench.

## UVM / methodology usage
- UVM 1.2 User's Guide: https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf
  - Downloaded to `/tmp/uvm_users_guide_1.2.pdf`; text `/tmp/uvm_users_guide_1.2.txt`.
  - Does not prescribe or prohibit program blocks; mentions of "program" are largely incidental (TLM "programming interface", timescale examples, assertion support table).
  - UVM examples and community practice use a module `tb_top`/`top` that owns clock/reset, interface instances, DUT, `uvm_config_db`, and `run_test()`, with testbench behavior in classes. Program block is unnecessary for UVM.
- Standard UVM testbench classes do not need an active/reactive distinction; their timing is controlled by clocking blocks and interfaces.

## Tool support

### Verilator (current docs, vendored from master)
Docs: https://www.verilator.org/guide/latest/languages.html
Source docs raw: https://raw.githubusercontent.com/verilator/verilator/master/docs/guide/languages.rst
- Lists `program` as supported syntax.
- With `--timing`, processes started by `initial` in a program run in Reactive region per IEEE 1800-2023 24.3.1, as does code they call/fork; wakeups between such processes (including after `#0`) allow pending Active-region processing first.
- Without `--timing`, program processes run in Active region like module processes (no program-specific race protection).
- Documentation notes program `initial` completion ends simulation without waiting for forked processes, including across models sharing a `VerilatedContext`.
- Requires C++20 coroutine-capable compiler (Clang 5+, GCC 10+).
- Recent history: issue #7688 "Support program reactive region" (opened 2026-05-31; closed 2026-12-07 by commit 822dc1e5 / PR #9527) reported missing program reactive scheduling; fixed. Prior issue #5487 (2024) "Scheduling reflection of program instances" was closed wontfix. As of late 2026, Verilator gained reactive-region support but only under `--timing`.
- Implications: programs are no longer wholly unsupported in Verilator, but behavior is configuration-dependent and newer; teams using Verilator should verify with `--timing` and their compile flow rather than assume portability.

## Bottom-line synthesis
- Standard: legal, specified, intended for testbenches; not obsolete/deprecated in 1800-2023.
- Modern practitioner direction: avoid program for new testbenches. Module-based testbench + interfaces/clocking blocks + classes/UVM is the mainstream default.
- Reason: program's main benefit (reactive scheduling to avoid TB/DUT races) is achieved by clocking blocks, while program imposes structural restrictions, implicit simulation termination, and portability/tooling caveats.
- Legitimate exceptions: legacy codebases already using programs; deliberately simple directed tests where implicit program termination and restricted structure are acceptable and target simulator is known; standards conformance/testing program semantics. If used: only testbench code; clocking blocks for all DUT interactions; avoid testing multiple clocks without analysis; check tool support and simulation termination.
