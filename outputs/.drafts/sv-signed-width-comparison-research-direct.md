# Research notes — SystemVerilog signed/unsigned, width comparison, sign extension

Mode: direct search (lead-owned; no subagents).

## Search terms used
1. `SystemVerilog signed unsigned comparison rules width mismatch`
2. `SystemVerilog sign extension best practice $signed cast`
3. `IEEE 1800 expression bit length signedness rules signed unsigned operands`
4. `Sutherland SystemVerilog gotchas signed unsigned comparison`
5. `site:stackoverflow.com systemverilog signed unsigned comparison width`
6. `site:verificationacademy.com signed unsigned comparison width sign extension`
7. `SystemVerilog sign extension explicit {{ n{x[msb]}} } best practice`
8. `Sutherland HDL signed unsigned Verilog SystemVerilog paper sign extension`
9. `SystemVerilog signed unsigned comparison best practice lint explicit cast`
10. `Verilog sign extension concatenation replication signed assignment`

## Sources fetched / inspected
- IEEE 1800-2017 clause 11 text mirror: https://wendajiang.github.io/project/emulator/ieee1800_chapter11
  - 11.6 / 11.6.1: expression bit lengths; context-determined vs self-determined; relational/equality operands size to max of both operand sizes, result 1-bit unsigned.
  - 11.8.1 expression evaluation rules: signed if **all** operands signed; if any operand unsigned, result unsigned regardless of operator. Concatenations, bit-selects, part-selects, comparison and reduction results are unsigned regardless of operands. Part-select of signed vector is unsigned.
  - 11.8.2 steps for evaluating an expression: propagate size back down to context-determined operands **before applying any operators**; operands extended; sign-extended only if propagated type is signed.
- Sutherland & Mills, "Standard Gotchas: Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know", SNUG Boston 2006:
  paper PDF https://sutherland-hdl.com/papers/2006-SNUG-Boston_standard_gotchas_paper.pdf (fetched)
  presentation PDF https://sutherland-hdl.com/papers/2006-SNUG-Boston_standard_gotchas_presentation.pdf (search snippet p.16, p.34)
  - Key: relational comparison is unsigned if either operand is unsigned; signed operand's bit pattern treated as unsigned, negative may compare as large positive. Part-selects are unsigned even from signed vector.
- Verification Academy thread "Sign extension during comparative operation" (2015-12-09), https://verificationacademy.com/forums/t/sign-extension-during-comparative-operation/31298 (fetched full)
  - Worked example `4'sd1 < -3'sd4` evaluates true because size propagates before operators: `4'sb0001 < -(4'sb0100)`; `$signed(-3'sd4)` makes operand self-determined and gives 0.
  - Dave Rich: "propagate the size relational expression back down to the context-determined operands of the expression BEFORE APPLYING ANY OPERATORS"; advice: rethink why comparing two different-sized signed operands.
  - Cites 1800-2012 clause 11.8.2.
- Verification Academy thread "Signed and unsigned mix operations in SV" (2023-02-08), https://verificationacademy.com/forums/t/signed-and-unsigned-mix-operations-in-sv/41247 (fetched full)
  - dave_59: signedness only affects certain operations like extension and relational operator; no effect on arithmetic operators or assignment when no extension needed. Assigning `bit [31:0] a = 32'h80000001` to `int b` copies bit pattern, which is negative in `b`.
- DenseChip, "Sign Extension, Zero Extension and Casting", https://densechip.com/topics/rtl/foundations/number-systems/sign-extension-zero-extension-and-casting (fetched full)
  - Zero extension fills 0 (unsigned); sign extension copies MSB (two's complement). `{{4{a[3]}}, a}` works as bits but concatenation is unsigned.
  - Mixed expression turns unsigned: `$signed(a) + b` with unsigned b is unsigned; `$signed(a) + $signed(b)` reinterprets b (200 -> -56). Zero-extend unsigned into wider signed: `$signed({1'b0, b})`.
  - Size cast preserves signedness; cast order matters: `signed'(8'(x))` zero-extends first, `8'($signed(x))` sign-extends.
  - Habit: widen first with intended fill, then operate in one signedness; declare signed at declaration.
- svparse lint rule `sign-compare` (GitHub, search snippet): https://github.com/jfetkotto/svparse/blob/v2.2.0/lint/rules_signcompare.go
  - Warns on signed/unsigned vector comparison: compared as unsigned, negative compares as large.
- Stack Overflow threads (found via search, fetch returned HTTP 403):
  - https://stackoverflow.com/questions/44858392/signedness-vs-bit-size
  - https://stackoverflow.com/questions/71051611/logical-equality-for-two-different-vector-widths
  - https://stackoverflow.com/questions/53705493/weird-signed-comparison-results

## Blocked / degraded
- Stack Overflow fetches blocked (403). Not used for decisive claims.
- Official IEEE PDF (https://rfsoc.mit.edu/6S965/_static/F24/documentation/1800-2017.pdf) not downloaded directly; clause text read via public chapter-11 mirror.
- Sutherland presentation PDF page citations from search snippets; paper PDF fetched.

## Core rule summary (for drafting)
1. Expression is signed only if every operand is signed (IEEE 1800 §11.8.1). Any unsigned operand → whole expression unsigned, including comparison.
2. Relational/equality operands size to max of the two (and context), propagate size/sign down before operators; operands extended (sign-extend if propagated type signed, else zero-extend). Result of comparison is 1-bit unsigned (§11.6.1, §11.8.2).
3. Context-determined sizing means `a < -3` extends `-3` before negation; cast can make operand self-determined and change value (§11.8.2; VA 31298).
4. Unsigned-by-rule constructs: concatenations, bit/part-selects, comparison/reduction results — even from signed vectors.
5. Sign extension: declare signed + let assignment/context widen; or explicit replication `{{N{x[msb]}}, x}` (remember concat is unsigned → cast); part-select must be `$signed(x[hi:lo])`.
6. Mixing signed with unsigned: zero-extend unsigned into wider signed (`$signed({1'b0, u})`) then compare/add in signed; never `$signed(u)` blindly (reinterprets MSB).
7. Literals: use sized signed literals (`8'sd5`, `-8'sd5`); unsized decimal is 32-bit signed, unsized based literal is unsigned (e.g. `'d5`, `8'd5` unsigned knock-on).
8. Compare equal widths after explicit extension; don't rely on implicit max-width promotion.
9. Lint: enable sign/width comparison warnings.

## Browser follow-up (BetterWright) — Stack Overflow
Initial fetch_content returned HTTP 403; retried via `betterwright run` (browser worker), which loaded the pages:
- SO 44858392 "signedness vs bit size" (2017): read. Confirms destination width is part of context-determining sizing (`d2 = 4'sd2 - i1` evaluated at 8-bit unsigned width); `$unsigned(4'sd2 - i1)` makes the expression self-determined (4 bits) then zero-extends at assignment. Accepted as corroboration; Q/A not an official spec citation.
- SO 71051611 "Logical equality for two different vector widths" (2022): read. Confirms `==` sizes operands to max(L(i),L(j)) per IEEE 1800-2017 §11.6.1 Table 11-21, all simulators. Accepted.
- SO 53705493 "Weird signed comparison results" (2018): read. It is VHDL (`std_logic_signed`/`numeric_std`), out of scope; rejected.
Browser first attempt via `browser` tool timed out starting worker; CLI `betterwright run` with BETTERWRIGHT_WORKER_START_TIMEOUT_MS=60000 worked.

## IEEE 1800-2023 check
- Downloaded official standard PDF from user-provided URL: https://iccircle.com/static/upload/img20240319175450.pdf (1354 pages, 9.1 MB), extracted clause 11 text with pdftotext.
- §11.6.1 (p. 299) Table 11-21 unchanged: relational/equality operands sized to max(L(i),L(j)) (includes ===, !==, ==, !=, >, >=, <, <=), result 1 bit.
- §11.8.1 (pp. 301-302) retitled "Rules for expression types"; adds bullet "Expression type depends only on the operands. It does not depend on the left-hand side (if any)." Other rules same (unsigned operand -> unsigned result; signed only if all signed; bit/part-select, concat, comparison/reduction results unsigned; based numbers unsigned except s notation; decimals signed).
- §11.8.2 (p. 302) unchanged evaluation steps (propagate type/size before operators; sign-extend only if propagated type signed).
- §11.8.3 (p. 303) assignment evaluation: extend RHS, sign-extending iff RHS type is signed. §11.8.4: x/z sign-bit extension bit-fills x/z.

## IEEE 1800-2017 local official PDF check
- User-supplied local file `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2017.pdf` (15 MB, official IEEE Xplore download watermark) extracted with pdftotext.
- Verified §11.6.1 Table 11-21 (pp. 283-284), §11.8.1 (p. 285), §11.8.2-§11.8.4 (pp. 286-287).
- §11.8.1 in 2017 already titled "Rules for expression types" and already contains "Expression type depends only on the operands. It does not depend on the left-hand side (if any)." §11.8.3 and §11.8.4 were already present in 2017.
- Only substantive wording difference found vs 2023 in clause 11: Table 11-21 unsized constant number row: 2017 "Same as integer"; 2023 "At least 32 bits".
- Correction: earlier note said 2023 "adds" the LHS-independence bullet / retitled §11.8.1 — that was wrong; both existed in 2017. Report corrected.
