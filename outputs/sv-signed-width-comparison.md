# SystemVerilog Signed/Unsigned, Width-Mismatch Comparison, and Sign Extension

## Executive summary

SystemVerilog decides signedness per expression, not per operand: an expression is signed **only if every operand is signed**; a single unsigned operand makes the whole expression (including a comparison) unsigned (IEEE 1800-2017 §11.8.1 [1]). When operands differ in width, the relational/equality operators size both operands to the maximum of the two wider context, propagating size and signedness **down to the operands before any operator is applied**, then extend the narrower operand — sign extension only if the propagated type is signed, otherwise zero extension (§11.6.1, §11.8.2 [1]). The practical consequence is that a negative signed value compared against an unsigned value (or an unsigned literal) becomes a large positive number, and mixed-width signed comparisons can produce surprising results when the operand expression contains operators such as unary minus.

Best practice is therefore defensive and explicit: declare signedness at declaration, keep compared/added operands the same width and signedness, use sized signed literals, explicitly cast or extend at the boundary (`$signed`/`$unsigned`, `signed'`/`unsigned'`, or replication `{{N{x[msb]}}, x}`), remember that concatenations, bit/part-selects, and comparison results are always unsigned, and enable lint checks for signed/width comparisons.

## 1. The rules

### 1.1 Signedness determination

IEEE 1800-2023 §11.8.1 "Rules for expression types" [10] (identical in substance to 1800-2017 §11.8.1 [1]):

- Expression type depends only on the operands. It does not depend on the left-hand side (if any).
- If any operand is unsigned, the result is unsigned, regardless of the operator.
- If all operands are signed, the result will be signed, regardless of operator, except when specified otherwise.
- Concatenation results are unsigned, regardless of operands.
- Bit-select and part-select results are unsigned, regardless of operands (even if the part-select covers the whole vector).
- Comparison and reduction operator results are unsigned, regardless of operands.

Two consequences worth internalizing:

1. `logic signed [7:0] delta = -3; if (delta > 8'd0)` is **true**, because `8'd0` is an unsigned operand, so the comparison is unsigned and `delta`'s bit pattern `8'hFD` is read as 253 (Sutherland/Mills also flag this signed-vs-unsigned relational gotcha [2]). The fix is to compare against a signed value of matching width (`8'sd0`, or `'sd0` with care) or cast the unsigned operand into a wider signed type.
2. An unsigned vector with a negative signed vector of the **same** width compares by bit pattern. For equality (`==`), `8'sd-1 == 8'hFF` is true (patterns match); for relational operators, the signed value is treated as unsigned, so `8'sd-1 > 8'd0` is true.

Assignments are a separate matter from expression signedness. As the Verification Academy discussion notes [4], signedness affects extension and relational operators; assigning a 32-bit unsigned pattern to an `int` copies the bits, and the destination interprets the MSB as sign — it does not "convert" a large unsigned value to a small signed one. Conversely, assigning a narrower signed expression to a wider signed target sign-extends it because the RHS is signed and the assignment is a context-determined expression (§11.6.1, §11.8.2); §11.8.3 states this directly: extend the RHS "performing sign extension if, and only if, the type of the right-hand side is signed" [10]. If the RHS is signed and contains x or z in the sign bit, extension bit-fills with x or z respectively (§11.8.4 [10]).

### 1.2 Width matching and extension in comparisons

For relational and equality operators, IEEE 1800-2023 §11.6.1 [10] says the operands are neither fully self-determined nor fully context-determined: they affect each other as if they were context-determined operands whose result type and size are the maximum of the two operand sizes (Table 11-21: operands of `===`, `!==`, `==`, `!=`, `>`, `>=`, `<`, `<=` are sized to `max(L(i), L(j))`, consistent across simulators [8]). The result of the comparison itself is always 1-bit unsigned.

§11.8.2 gives the evaluation order [10]: determine expression size (§11.6), determine sign (§11.8.1), propagate type and size of the expression (or self-determined subexpression) back down to the context-determined operands **before any operators are applied**; when propagation reaches a simple operand, convert it to the propagated type and size, sign-extending only if the propagated type is signed.

A related nuance from a Stack Overflow discussion of `4'sd2 - i1` [7]: an assignment's destination width is part of the context that propagates into the RHS, so `d2 = 4'sd2 - i1` (with 8-bit unsigned `d2` and 2-bit `i1`) is evaluated at 8 bits and **unsigned** (because of `i1`), and the 8-bit unsigned result is then assigned. Wrapping the RHS in `$unsigned(4'sd2 - i1)` makes the subtraction self-determined (width 4) and then zero-extends the 4-bit result to 8 bits. Thus both the destination width and the signedness of every operand affect the computed bits.

That "before any operators" clause is the source of a notorious mixed-width signed comparison. The Verification Academy thread "Sign extension during comparative operation" [3] shows:

```
4'sd1 < -3'sd4   // evaluates to TRUE (1)
```

The standard-conforming evaluation is: propagate 4-bit size into `-3'sd4`, extend `3'sb100` to `4'sb1100`, then apply unary minus → `4'sb0100`, and compare `4'sb0001 < 4'sb0100` → true. Wrapping the literal in `$signed(-3'sd4)` makes the operand self-determined, so negation happens before extension and the comparison yields false. Dave Rich's reply in that thread [3] states the rule explicitly and adds the practical advice: reconsider why you are comparing two different-sized signed operands at all.

Summary of the mechanics:

| Situation | Extension | Comparison type |
|---|---|---|
| Both operands signed, different widths | narrower operand sign-extended to wider width | signed |
| Either operand unsigned, different widths | narrower operand zero-extended to wider width | unsigned |
| Same width, mixed sign | none | unsigned (bit patterns) |

### 1.3 Sign extension

Sign extension copies the most significant bit into all new upper bits; zero extension fills them with 0 (correct only for unsigned values). Widening a two's-complement value while preserving its numeric value requires sign extension.

Three ways to sign-extend, in increasing explicitness:

1. **Implicit via context.** If a narrow expression is signed and the destination/context is wider and signed, the assignment/RHS context sign-extends it automatically (`logic signed [7:0] a; logic signed [15:0] b = a;`). This relies on the signedness propagation rules above.
2. **Explicit replication.** `{{N{x[MSB]}}, x}` builds the upper bits directly. It is unambiguous but the result is a **concatenation**, hence unsigned; if the extended value will be used in signed arithmetic/comparisons, wrap it: `$signed({{N{x[MSB]}}, x})`.
3. **Cast then widen (or widen then cast).** `$signed(x)` / `signed'(x)` reinterprets the bit pattern as signed; a subsequent context can then sign-extend. Order matters and is easy to get wrong: `8'(x)` on unsigned 4-bit `x = 4'h8` zero-extends to `8'h08`, so `$signed(8'(x))` is `+8`; `8'($signed(x))` sign-extends first and gives `-8`. As DenseChip puts it [5], a size cast preserves signedness, so interpret-then-widen vs widen-then-interpret must be chosen deliberately.

Part-selects are the classic trap: `a[7:0]` is unsigned **even when `a` is declared signed** (IEEE 1800 §11.8.1 [1]; Sutherland/Mills likewise list part-selects as unsigned [2]). If the slice is a signed value to be sign-extended or compared signed, cast at the slice: `$signed(a[7:0])` (or declare a signed temporary).

### 1.4 Mixing signed and unsigned operands deliberately

When a genuinely unsigned value must be combined with a signed one (common for counters compared with constants, addresses, or fields extracted from unsigned buses), the safe pattern is to widen the unsigned value into a signed type with a leading zero before the operation:

```
logic signed [3:0] a = -4'sd8;
logic        [7:0] b = 8'd200;

// Wrong: reinterprets b, 200 becomes -56
r_wrong = $signed(a) + $signed(b);          // -64

// Right: zero-extend b into a wider signed value first
r_right = $signed(a) + $signed({1'b0, b});  // 192 (in a wide enough signed target)  [5]
```

`$signed(b)` does not "convert" an unsigned value; it changes the interpretation of the MSB, so it is only correct when the value is known to fit in the signed range. Likewise `$signed(a) + b` is still an unsigned expression because `b` is unsigned — the `$signed` on one operand does not rescue the result.

### 1.5 Literals

Literal signedness and width follow the same all-operands rules:

- Unsized decimal literals such as `5` or `-3` are signed, 32 bits in 1800-2017 (Table 11-21: "Same as integer") and "at least 32 bits" in 1800-2023.
- Unsized based literals such as `'d5` or `'hFF` are unsigned.
- Sized based literals are unsigned unless marked `s`: `8'd5` is unsigned, `8'sd5` is signed; `-8'sd5` is a signed negative value.

So `8'sd1 > 0` is signed (both signed), while `8'sd1 > 8'd0` is unsigned, and `8'sd1 > 'd0` is unsigned (unsized based literal). Use sized signed literals (`8'sd0`, `16'sd0`) or bring constants into the same signedness as the signal.

## 2. Best-practice checklist

1. **Declare signedness where the signal is declared**, not at the point of use. Keep signed quantities `logic signed [N:0]` (or `int`, `shortint`, `byte`) throughout.
2. **Compare like with like**: same width and same signedness on both sides of `<`, `<=`, `>`, `>=`, `==`, `!=`. If widths must differ, extend explicitly before comparing rather than relying on the max-width promotion.
3. **Use sized signed literals** (`8'sd0`, `WIDTH'sdCONST`) for thresholds and resets; never compare a signed signal against an unsized or unsigned literal.
4. **Cast unsigned → signed correctly**: a zero-extended, wider signed copy (`$signed({1'b0, u})`) is safe for any unsigned value; `$signed(u)` is only safe when the MSB is known to be 0 for the intended value.
5. **Cast signed part-selects**: `$signed(a[hi:lo])` because part-selects and bit-selects are unsigned by rule.
6. **Sign-extend explicitly at module/testbench boundaries** (ports, packed struct fields, arithmetic expressions with unary minus) with `{{N{sign}}, x}` plus `$signed(...)` if the result is used signed; be aware concatenation itself is unsigned.
7. **Avoid arithmetic inside the operand of a mixed-width comparison** (e.g., `x < y - 1` with different widths). Pre-size the expression or compute into a correctly sized signed temporary, because sizing propagates down before operators apply.
8. **Watch casts on sized expressions**: decide whether to interpret first (`8'($signed(x))`, sign-extends) or widen first (`$signed(8'(x))`, zero-extends).
9. **Enable tool linting.** Simulators and linters flag mixed-sign comparisons (for example, the `sign-compare` rule in `svparse`, severity warning, citing §11.8.1 [6]; commercial lint/simulator sign and width warnings). Treat these warnings as errors in RTL.
10. **Prefer named signed temporaries** for complex mixed-width math; assign with explicit extension, then compare/operate on same-typed values.

## 3. Caveats and disagreements

- **`$signed`/`signed'` is a reinterpretation, not a value conversion.** Sources agree: it changes interpretation of the same bits. Code that casts an unsigned value whose MSB is 1 gets a negative number.
- **Concatenation-based sign extension is unsigned.** `{{N{x[MSB]}}, x}` produces correct bits but an unsigned result; a signed context or explicit `$signed` is still required before signed comparison/arithmetic.
- **Sutherland's gotchas presentation** [2] describes relational comparison as unsigned if either operand is unsigned, which matches IEEE 1800 §11.8.1 [1]; its practical warning is that a negative signed operand may compare as a large positive value.
- **Same-width mixed-sign equality** differs from relational in intuition: equality compares bit patterns, so a negative signed value can equal an unsigned value of the same width, whereas relational comparison treats it as unsigned. Do not assume equality "fails" for mixed sign.
- **Tool behavior on exotic mixed-width signed expressions** is standardized by §11.8.2 but historically surprised engineers (the `4'sd1 < -3'sd4` case was reproduced across VCS, Incisive and other simulators and is expected standard behavior, not a bug). Best practice is to avoid those constructs rather than rely on subtle propagation.
- **Stack Overflow access:** plain HTTP fetch returned 403, but the threads were later read successfully with the BetterWright browser. SO 44858392 [7] and SO 71051611 [8] corroborate the width/context and max-width sizing rules above and are cited. SO 53705493 turned out to be a VHDL (`std_logic_signed`) question and is out of scope, so it is rejected. The identical rule set is also documented in the fetched IEEE chapter mirror [1], Sutherland's paper [2], Verification Academy threads [3][4], and DenseChip tutorial [5].

## 4. Open questions

- Stack Overflow 44858392 notes the same mechanics without an authoritative citation beyond 1800-2012; its core claim (destination width participates in context-determined sizing; `$unsigned()` makes the operand self-determined) is consistent with §11.8.2 and the Verification Academy thread [3].
- Exact behavior of simulator-specific lint rules and `-Wsign-compare`-style checks across Verilator, VCS, Questa, Xcelium, and synthesis tools was not exhaustively surveyed.
- Whether a specific project style guide (e.g., lowRISC, CVA6, or a given UVM testbench library) mandates `$signed` vs `signed'` casts was not surveyed; the guidance above is from the language standard and cited practitioner sources.
- IEEE Std 1800-2023 [10] and the official IEEE Std 1800-2017 PDF [1] were both checked against the clauses quoted here (11.6.1 Table 11-21, 11.8.1–11.8.4). The rules are substantively unchanged: §11.8.1 already had the title "Rules for expression types" and the left-hand-side independence bullet in 2017; §11.8.3 and §11.8.4 are present in both. The only wording difference found in these clauses is Table 11-21's row for unsized constant numbers (2017: "Same as integer"; 2023: "At least 32 bits").

## Sources

1. IEEE Std 1800-2017, SystemVerilog—Unified Hardware Design, Specification, and Verification Language, clause 11 (Expression bit lengths §11.6.1 Table 11-21, pp. 283–284; §11.8.1–§11.8.4, pp. 285–287). Verified directly against the official PDF (local copy: `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2017.pdf`); public chapter-11 mirror: https://wendajiang.github.io/project/emulator/ieee1800_chapter11
10. IEEE Std 1800-2023 (Revision of IEEE Std 1800-2017), IEEE Standard for SystemVerilog—Unified Hardware Design, Specification, and Verification Language, clause 11, pp. 299–303 (§11.6.1 Table 11-21; §11.8.1 Rules for expression types; §11.8.2–§11.8.4). PDF: https://iccircle.com/static/upload/img20240319175450.pdf
2. Stuart Sutherland and Don Mills, "Standard Gotchas: Subtleties in the Verilog and SystemVerilog Standards That Every Engineer Should Know," SNUG Boston 2006. Paper: https://sutherland-hdl.com/papers/2006-SNUG-Boston_standard_gotchas_paper.pdf ; presentation: https://sutherland-hdl.com/papers/2006-SNUG-Boston_standard_gotchas_presentation.pdf
3. Verification Academy, "Sign extension during comparative operation" (thread 31298, Dec 2015): https://verificationacademy.com/forums/t/sign-extension-during-comparative-operation/31298
4. Verification Academy, "Signed and unsigned mix operations in SV" (thread 41247, Feb 2023): https://verificationacademy.com/forums/t/signed-and-unsigned-mix-operations-in-sv/41247
5. DenseChip, "Sign Extension, Zero Extension and Casting": https://densechip.com/topics/rtl/foundations/number-systems/sign-extension-zero-extension-and-casting
6. svparse lint rule `sign-compare` (v2.2.0), citing IEEE 1800 §11.8.1: https://github.com/jfetkotto/svparse/blob/v2.2.0/lint/rules_signcompare.go
7. Stack Overflow, "signedness vs bit size" (2017), read via browser: https://stackoverflow.com/questions/44858392/signedness-vs-bit-size
8. Stack Overflow, "Logical equality for two different vector widths" (2022), read via browser: https://stackoverflow.com/questions/71051611/logical-equality-for-two-different-vector-widths
9. Stack Overflow, "Weird signed comparison results" (2018): https://stackoverflow.com/questions/53705493/weird-signed-comparison-results — VHDL/`std_logic_signed` question, out of scope and rejected.
