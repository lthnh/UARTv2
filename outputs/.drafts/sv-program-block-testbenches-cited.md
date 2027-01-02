# Should you use SystemVerilog `program` blocks in testbenches?

## Executive summary

**For new testbenches, the better default is no: use a module-based testbench with interfaces, clocking blocks, and class-based verification components (UVM where appropriate).** A `program` block is legal, standardized, and explicitly intended for testbench modeling, so it is not obsolete or forbidden. But its main benefit—scheduling testbench code after design updates—can be obtained with clocking blocks inside ordinary modules, while `program` adds structural restrictions, implicit termination behavior, and tool portability caveats.

The recommendation rests on the standard's semantics plus long-running practitioner guidance, not on a measured law. Dave Rich of Siemens EDA calls program blocks extra "language baggage" inherited from Vera, and the Siemens/Verification Academy UVM guidance does not recommend them [2][3]. A 2025 SNUG UVM paper goes further, calling the program keyword an "enhancement" that "was a mistake" and telling engineers to stop using it in all testbenches [5]. The accepted Stack Overflow answer summarizes the practical split: some engineers still like programs, but "the trend seems to be in favor of abandoning program blocks" [4].

Use a `program` only for legacy code that already depends on it, for a deliberately narrow directed test where its restrictions and lifecycle are acceptable, or to exercise program semantics in a standards/compliance context. If you do use one, use clocking blocks for all design interaction and verify your simulator's scheduling behavior.

## 1. What a `program` block actually does

IEEE Std 1800-2023 Clause 24 defines a `program` as a testbench-oriented construct with three roles: a testbench entry point, a scope for testbench-wide declarations, and a place whose processes execute in the **Reactive region set** rather than the Active region used by design modules [1].

The scheduling difference is the reason the construct exists. In a clock-edge testbench, a module-based testbench process and the design can both wake in the Active region. Depending on event ordering, the testbench might sample a design output before or after a nonblocking assignment updates it. Program processes are scheduled in the Reactive region, after design activity has settled. Clause 24.3.1 states that statements in a program that are sensitive to design signal changes are scheduled there, as are program `initial` procedures; nonblocking assignments in program code update in Re-NBA [1].

That benefit is conditional, and the standard says so directly. Clause 24.4 explains that programs that read design values through clocking blocks are insensitive to read/write races because the clocking block samples steady-state values. It also warns that sampling inputs or adding nonzero input skews does not eliminate races across multiple clocking blocks or multiple clocks; program scheduling addresses that by running after design events [1]. In other words, the standard pairs programs with clocking blocks, and it says programs without clocking blocks are "more prone to races" [1].

A program is also a restricted container. It may contain data declarations, class definitions, subroutines, object instances, and `initial` or `final` procedures, but it **shall not** contain `always` procedures, primitives, UDPs, or declarations/instances of modules, interfaces, or other programs [1]. Virtual interface variables and interface ports are allowed. Program code cannot be called from a module, although a program can call module tasks; when it does, the called task's statements inherit the reactive schedule [1].

The lifecycle is another difference. When all `initial` procedures in a program finish, the program terminates all descendant threads immediately. If at least one program exists, the whole simulation ends by an implicit `$finish` once all `initial` procedures in all programs and their descendants have ended [1]. The `$exit` task terminates the calling program's initial threads and descendants, and simulation ends when all programs have exited [1]. This can surprise engineers who expect a module's other processes or forked testbench threads to keep running.

None of this prohibits modules from serving as testbenches. The standard defines program semantics but does not mandate `program` as the only legal testbench top.

## 2. Why practitioner guidance has turned against `program`

The strongest technical argument is redundancy for the common single-clock case. A clocking block can sample design outputs and drive stimulus with controlled skew from an ordinary module, so the usual race-avoidance purpose of a program can be met without one. Dave Rich's 2009 article says a program by itself addresses only two race conditions—erroneous blocking assignments in sequential logic and erroneous nonblocking assignments in combinational gated-clock logic—and both are covered by using a clocking block [2]. He adds that there is "nothing a program block does that prevents races within your testbench," and that treating a program as a race cure creates "a false sense of security" [2].

The 2025 SNUG paper by Clifford Cummings makes the timing argument even more directly. It recommends driving stimulus 10–20% of a clock period after the active edge, rather than changing design inputs on the active edge. On that recommendation, the only advantage a program offered—allowing active-edge stimulus without a race—disappears. Section 5.3.2 is titled "The Program Block Mistake & Avoidance" and states:

> "The only advantage the program had over a module is that it allowed stimulus to be applied to design inputs on the active clock edge without simulation race conditions … WHICH YOU SHOULD NEVER DO!" [5]

The same section tells readers to "Quit using the program statement in all testbenches (not just UVM testbenches)" [5]. The paper's `top.sv` template is a module containing the clock generator, DUT interface, DUT instantiation, and call to `run_test()` [5].

There is one genuine scheduling nuance in the standard's favor. Clause 24.4 warns that proper input sampling in clocking blocks addresses a single clocking block; with multiple overlapping or simultaneous clocks, arbitrary clock-processing order remains a potential race source. Reactive-region execution addresses that by running after all design events, including nonblocking-assigned clocks [1]. A program's Reactive scheduling can therefore provide an extra cross-clock ordering guarantee, although it still does not prevent races among testbench processes themselves [2]. That is the narrow technical case for a program; it is not a general reason to adopt one.

UVM methodology guidance points the same way. The Verification Academy UVM Cookbook glossary says program blocks "are not normally required in an OVM/UVM testbench" and that "Siemens EDA does not recommend their use" [3]. In the common UVM pattern, a module top owns clocks, resets, interfaces, the DUT, and `uvm_config_db` connections; stimulus and checking live in classes [5][6]. The UVM 1.2 User's Guide does not make program blocks an architectural requirement; its incidental mentions do not establish one [6].

Practical restrictions reinforce the preference:

- **No `always` procedures.** Testbench clocks and periodic behavior must be expressed with `initial` loops, classes, or code outside the program.
- **No module or interface instances inside.** A program cannot serve as a structural testbench top containing the DUT and interface instances; those live outside it.
- **Implicit termination.** A program-only testbench ends when its initial procedures finish, including terminating forked descendants. This is convenient for a tiny directed test and hazardous for a reusable environment with background processes.
- **One-way calling.** Modules cannot call program subroutines. This restricts how a program can be integrated with existing verification IP and module-based testbench components.
- **Reduced portability.** Program scheduling is a distinct simulator feature. Verilator's implementation illustrates the caveat: its current documentation says program `initial` processes run in the Reactive region only with `--timing`; without `--timing`, they run in the Active region like module processes. Reactive support also requires a C++20 coroutine-capable compiler, and program completion has special simulation-end behavior across models sharing a `VerilatedContext` [7]. That support is recent—Verilator's issue tracking records reactive-region program support landing in December 2026 [8]—so teams with mixed commercial and open-source CI need to verify the exact flow rather than assume uniform semantics.

## 3. Where a `program` block is still defensible

The evidence does not support saying "never use programs." The standard still specifies them, and the Stack Overflow discussion notes that opinion is divided and that some engineers continue to like programs [4]. Reasonable uses are:

- **Existing code.** A stable legacy testbench written around program semantics does not need a rewrite merely for stylistic purity. Keep it if it works, and prefer a module for new components.
- **A small, isolated directed test.** If the test has no `always`, no module instances, a single clocking interface, no background threads that must outlive the initial block, and a simulator with verified program semantics, a program can be a compact fit. Its implicit termination is then a feature rather than a trap.
- **A deliberate multi-clock guarantee.** If a testbench must observe overlapping clocks in a way that depends on Reactive-region ordering, a program provides a scheduling guarantee that correct clocking-block use alone may not across multiple clocks [1]. This should be an explicit, documented constraint rather than an accidental reliance.
- **Standards, training, or conformance testing.** If the goal is to test or teach SystemVerilog program scheduling itself, using one is appropriate.
- **A legacy Vera migration.** Since the construct came from Vera's scheduling model, a migration may temporarily preserve program structures while moving stimulus into classes and interfaces [2].

If a program is used, the minimum safety conditions are: testbench code only; all design inputs and outputs accessed through clocking blocks; no assumption that program membership alone prevents races; no reliance on forked work surviving the end of all `initial` blocks; and explicit verification on every simulator in the regression flow.

## 4. Recommended architecture and decision rule

For a new testbench, the lower-risk and more portable structure is:

1. A **`module` testbench top** for clock and reset generation, interface instances, DUT instantiation, and `run_test()`.
2. An **interface with a clocking block** for every DUT interaction, with input sampling and output driving at the intended times.
3. **Classes, packages, and UVM components** for stimulus, monitoring, scoreboarding, and coverage; or plain module-based `initial` tasks for a small non-UVM testbench.

| Situation | Default choice | Reason |
|---|---|---|
| New UVM or class-based testbench | Module top + interfaces/clocking blocks | UVM does not require a program; clocks and DUT hookup are structural |
| New directed testbench on a modern flow | Module + clocking block | Same key testbench/DUT protection under normal clocking discipline, fewer restrictions and lifecycle surprises |
| Legacy testbench built on programs | Keep, unless migrating | Avoid churn; modernize new components instead |
| Target simulator lacks tested reactive support | Module + clocking block | Program semantics may be approximated or configuration-dependent |
| Testing program semantics or preserving Vera style | Program | The construct itself is the subject or migration artifact |

The deciding question is not "Can I use a `program`?" It is "What does the program give me that a module with clocking blocks does not?" For most new verification environments, the honest answer is: very little, and it costs flexibility. That makes the module-based testbench the safer default.

## Caveats and disagreements

- **The standard and the experts are not contradicting each other.** The LRM says programs are provided for testbench modeling and can support race-free interaction; practitioners argue that clocking blocks now provide the useful part without the restrictions. Both can be true.
- **This is not an empirical adoption study.** The conclusion rests on normative language, documented simulator behavior, and expert/methodology guidance. It does not quantify how many teams use programs or how many bugs they cause.
- **Some experienced engineers still prefer programs.** The Stack Overflow answer explicitly says the choice is methodology-dependent and that the author personally continues to use programs [4]. The recommendation here is a default, not a prohibition.
- **Tool support is changing.** Verilator now supports program reactive scheduling under `--timing`; earlier versions did not. Re-check the target release rather than relying on historical claims.
- **UVM does not formally ban programs.** The claim is that they are unnecessary and not recommended, not that every compliant UVM testbench is required to use a module top.

## Sources

1. IEEE Std 1800-2023, *IEEE Standard for SystemVerilog—Unified Hardware Design, Specification, and Verification Language*, Clause 24 (especially 24.2, 24.3, 24.3.1, 24.3.2, 24.4, 24.5, and 24.7). Read from the local PDF at `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf`; publisher page: https://standards.ieee.org/ieee/1800/7743/
2. Dave Rich, "Are Program Blocks Necessary?", Siemens EDA Verification Horizons, 7 May 2009. https://blogs.sw.siemens.com/verificationhorizons/2009/05/07/programblocks/
3. Verification Academy, "UVM Cookbook Glossary: Program Block." https://verificationacademy.com/cookbook/uvm-universal-verification-methodology/glossary/
4. Stack Overflow, "SystemVerilog: program block vs. traditional testbench," question 18406092 (accepted answer, confirmed directly in the browser on 2027-01-01; answer ID 18409748, score 10). https://stackoverflow.com/questions/18406092/systemverilog-program-block-vs-traditional-testbench
5. Clifford E. Cummings, "uvmtb_template Files – An Efficient & Rapid Way To Create UVM Testbenches," SNUG Silicon Valley 2025, especially Sections 5.3.1–5.3.2. https://www.paradigm-works.com/hubfs/49408364/technical-library/Sunburst/CummingsSNUG2025SV_uvmtb_template_Testbenches_rev1_0.pdf
6. Accellera, *UVM 1.2 User's Guide*. https://www.accellera.org/images/downloads/standards/uvm/uvm_users_guide_1.2.pdf
7. Verilator documentation, "Language Support," current master copy of `docs/guide/languages.rst` (program scheduling, `--timing`, and simulation-end behavior). https://www.verilator.org/guide/latest/languages.html ; source text: https://raw.githubusercontent.com/verilator/verilator/master/docs/guide/languages.rst
8. Verilator issue #7688, "Support program reactive region" (closed 2026-12-07), and pull request #9527. https://github.com/verilator/verilator/issues/7688 ; https://github.com/verilator/verilator/pull/9527
