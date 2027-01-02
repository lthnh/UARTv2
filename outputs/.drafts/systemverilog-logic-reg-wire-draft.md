# SystemVerilog `logic`, `reg`, and `wire`: what actually differs

## Executive summary

The three keywords sit on two different axes, which is the source of most confusion:

1. **Data type (what values a signal can hold and how it is represented).** `logic` and `reg` are both 4-state integer vector data types. IEEE Std 1800-2023 §6.11.2 says plainly: "The logic and reg data types are the same type." (LRM 6.11.2)
2. **Data object kind (how a signal is driven).** A declaration creates either a **variable** or a **net**. `wire` is a net type; `logic` and `reg` are data types that either a variable or a net can have. (LRM 6.5, 6.7, 6.8)

Consequences:

- A `logic` declared in module/block scope without a net type is a **variable**. A `wire` (or `wire logic`) is a **net**.
- Variables are written by procedural blocks (`always`, `initial`, etc.) or by a single continuous assignment/port; multiple continuous drivers or a mix of procedural and continuous writes to the same variable is an error. (LRM 6.5)
- Nets are driven by continuous assignments (`assign`), module ports, or primitives; multiple drivers are resolved by the net's resolution function; nets cannot be written in procedural blocks. (LRM 6.5, 6.6.1)
- Port defaults are asymmetric: `input logic x` is a **net** (`input wire logic x`), while `output logic y` is a **variable**. `inout` ports must be nets. Use `input var logic`/`output var logic` to force a variable. (LRM 23.2.2.3, 23.3.3.2)
- In new SystemVerilog code, prefer `logic` over `reg`; `reg` remains a synonym for the data type and subjects you to the old lexical restriction that a net type keyword cannot be followed directly by `reg`. (LRM 6.11.2, 6.7.1)

## 1. The two axes: data type vs data object

IEEE Std 1800-2023 §6.5 opens: "There are two groups of data objects in Verilog and SystemVerilog, namely nets and variables." A data type describes the value set; the data object kind describes how the object may be driven.

`logic` and `reg` are 4-state integral data types. Table 6-8 lists `logic` as a 4-state, user-defined vector size, unsigned type; §6.11.2 states `logic` and `reg` are the same type. Meanwhile `wire` is one of the net types (along with `tri`, `wand`, `wor`, `uwire`, `supply0/1`, `trireg`, user-defined net types). (LRM 6.7, 6.11, 6.11.2)

That means both of these are legal and mean different things:

```systemverilog
logic [3:0] a;        // variable of data type logic
wire  logic [3:0] b;  // net of data type logic
var   logic [3:0] c;  // explicitly a variable of data type logic
```

The LRM gives the declaration rules directly: a variable declaration consists of `[var] data_type` followed by identifiers, so `logic a;` is a variable; net declarations use a net type keyword, and if the data type is omitted for a net it implicitly defaults to `logic`, so `wire w;` is equivalent to `wire logic w;`. (LRM 6.7.1, 6.8)

## 2. Is `reg` really the same as `logic`?

Yes, as a data type: "The logic and reg data types are the same type" (LRM 6.11.2). Both are 4-state; both default to X when uninitialized as variables; both can be used as the data type of a variable or a net (`wire logic`, `reg` in a net declaration is lexically restricted, see below).

Differences are historical and stylistic:

- `reg` predates SystemVerilog and was originally named for "register"; the LRM notes that the name does not work well with `always_comb` and `always_ff`, whose intent is combinational logic or edge-triggered storage rather than a generic register. (LRM 6.11.2)
- A net type keyword shall not be followed directly by `reg`: `tri reg r;` and `inout wire reg p;` are errors, although the restriction is lexical (the LRM notes `reg` can appear in a net or port declaration when lexical elements lie between the net type keyword and `reg`). (LRM 6.7.1; Stack Exchange answers)
- Some older/legacy code and tutorials say "`reg` is a variable, `wire` is a net". Under current SystemVerilog that is an oversimplification: `reg` is a data type, not a data-object kind. Whether a declaration is a variable or a net depends on context and the presence of `var` or a net-type keyword.

The linked Stack Exchange question's top answer puts it the same way: there is "absolutely no difference between reg and logic in SystemVerilog except for the way they are spelled — they are keyword synonyms"; it adds that `logic` is a data type, whereas `wire` is a net type, and a variable is the other data-object kind. One answer (secondary, not primary LRM) traces the confusion to a historical SystemVerilog 3.1 (2004) model in which `logic` was described as an unresolved data type, and says the data-type/data-object split is what current standards use. This report relies on IEEE Std 1800-2023 for the normative rules; the 2004 history is cited as background only and was not independently checked against a 2004 standard copy. (SE 331393)

## 3. What `wire` really means

`wire` is a **net type**. The LRM says wire and tri are functionally identical nets; they permit multiple drivers and resolve the driven values using the net resolution function (for wire/tri, conflicting 0/1 drivers resolve to X at equal strength). Nets cannot be assigned inside procedural blocks; they are driven by continuous assignments, primitive terminals, and module ports. (LRM 6.5, 6.6.1)

The LRM 6.5 rule is the load-bearing one:

- Nets: driven by one or more continuous assignments, primitive outputs, or module ports; the resulting value is determined by the resolution function; procedural assignment to a net is illegal.
- Variables: written procedurally (last write determines the value); alternatively a variable may be driven by **one** continuous assignment or **one** port. "It shall be an error to have multiple continuous assignments or a mixture of procedural and continuous assignments writing to any term in the longest static prefix of a variable."

Synthesis constraints are stricter than simulation in practice — most FPGA/ASIC synthesis flows reject or warn on multiple drivers on ordinary logic nets — but that is a tool/flow rule, not a change to the LRM's variable/net semantics. (Sutherland 2013) [Inference from synthesis-guidance; not tested in this run.]

## 4. Ports: the sharp edge (`input logic` vs `output logic`)

IEEE Std 1800-2023 §23.2.2.3 defines defaults for ANSI port declarations when the port kind is omitted:

- **input / inout:** port defaults to a **net of the default net type** (normally `wire`).
- **output:** defaults to a **variable** only if an explicit data type is given; otherwise it defaults to a net.
- If the data type is omitted, it defaults to `logic`.

The LRM's own examples make the consequences explicit:

```systemverilog
input  x;              // input wire logic x
input  logic x;        // same: input wire logic x
input  var logic x;    // variable input
output x;              // output wire logic x
output logic x;        // output variable logic x
output var logic x;    // output variable logic x
output integer x;      // output var integer x
inout  logic x;        // net (inout must be a net; variable data type illegal on inout)
```

So for input ports, `input logic` and `input wire` are equivalent in the standard; for output ports, `output logic` and `output wire` are **not** equivalent. The practical rule: inputs don't need `wire`; outputs declared `logic` are variables and should be driven procedurally in the module (or by a single continuous assignment), while `output wire`/`output wire logic` is a net for continuous assignment.

Port connection rules (LRM 23.3.3.2–23.3.3.3) add observable edge cases:

- An input **variable** port may be connected to any compatible expression; if left unconnected it takes its data type's default initial value (X for 4-state `logic`).
- An input **net** port left unconnected has value `z`.
- A variable data type is not permitted on either side of an `inout` port; `inout` must be a net.
- A `ref` port is always a variable and cannot be left unconnected.

One more compiler-directive trap: the default net type is `wire`, but with `` `default_nettype none `` every net must be explicitly declared. Since `input logic x` still has an implicit net kind, it becomes an error under `default_nettype none`; write `input wire logic x` or `input var logic x` explicitly. (LRM 22.8; LRM 23.2.2.3)

## 5. Practical synthesis and simulation guidance

- Use `logic` for most internal signals. If it is driven in an `always_comb`/`always_ff`/`always`, it is a variable; if driven by a single `assign`, it is also a variable (single continuous driver is allowed). (LRM 6.5)
- Use `wire` (or `wire logic`) only when you need a true net: module-boundary connections, tri-state buses, or multiple-driver resolution. Most FPGA synthesis flows do not support internal tri-states/multiple drivers, so this mainly appears at I/O and in simulation models. (Sutherland 2013) [Tool-dependent; inference.]
- Avoid `reg` in new code; it is a synonym for `logic` with no additional semantics and an outdated name. (LRM 6.11.2)
- Don't rely on 2-state types (`bit`, `int`) where X/Z propagation matters in simulation: 4-state vs 2-state is a separate axis from logic/reg/wire. Sutherland states synthesis treats `bit` and `logic` the same and the 2-state/4-state distinction is for simulation. (Sutherland 2013; LRM 6.11)
- `wire logic` and `logic` are same value set but different object kinds; the "logic is just a better wire" shorthand is wrong for variables and multi-driver behavior. (LRM 6.5, 6.7.1)
- A `wire` keyword with an initializer (`wire x = expr;`) is a net declaration assignment (a continuous driver), not a procedural initialization; variables with initializers initialize at time 0. (LRM 6.7.1, 6.8)

## 6. Caveats, disagreements, and open questions

- **Historical framing differs.** The Stack Exchange answer by dave_59 says "logic is a data type for a signal, whereas wire is a signal type. Another signal type is a variable." The wording "signal type" is informal; IEEE 1800-2023 uses "data object kind" (variable vs net) and reserves "net type" for `wire`/`tri`/etc. The normative behavior matches; only the terminology differs. (SE 331393; LRM 6.5, 6.7)
- **History claim unverified.** The second SE answer (paraphrasing a 2024 white paper by Mitu Raj) says SystemVerilog 3.1 (2004) treated `logic` as an unresolved data type and that the variable/net split for `logic` changed later. This report did not check a 2004 or 2017 LRM copy for that wording; treat it as a secondary pointer, not a primary finding.
- **Tool behavior not tested.** The report is based on the standard and secondary synthesis guidance. It did not run simulation, lint, or synthesis on the example declarations; some tools may accept legacy dialect quirks (e.g. `wire reg` in older Verilog modes) or warn differently for `reg` in port lists.
- **Open question:** whether the user's specific toolchain accepts `input reg [7:0] x` under SystemVerilog mode. The grammar allows a data type (`reg` / `logic`) on a port with an implicit net kind; the exact acceptance matrix across simulators was not tested.
- **Open question:** `default_nettype none` behavior for `input logic` might vary across legacy tools; the LRM rule implies an error because the net kind is implicit, but this was not empirically checked.

## Sources

- IEEE Std 1800-2023, SystemVerilog—Unified Hardware Design, Specification, and Verification Language (local file `IEEE 1800-2023.pdf`). Cited clauses: 6.5, 6.6.1, 6.7, 6.7.1, 6.8, 6.11, 6.11.2, 22.8, 23.2.2.3, 23.3.3.2, 23.3.3.3.
- Electronics Stack Exchange, "What is the difference between logic, reg and wire in SystemVerilog? [explanation with examples]" (question 331393), top answers by dave_59 and a supplementary answer citing Mitu Raj, "Logic vs Wire in SV – some misconceptions" (2024). Accessed via Stack Exchange API on 2027-01-01.
- Stuart Sutherland, "Synthesizable SystemVerilog: Busting the Myth that Synthesis Will Change Your Results," SNUG 2013 (Sutherland HDL). Section on value sets and wire/logic inference.
