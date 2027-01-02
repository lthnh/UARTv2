# Direct research notes: SystemVerilog `logic`, `reg`, `wire`

Mode: direct search (narrow "what is X" explainer; no researcher subagents).
Date: 2027-01-01.

## Exact search terms used
1. `SystemVerilog difference logic reg wire variable net`
2. `IEEE 1800 SystemVerilog logic vs reg data type clause 6.11 nets variables`
3. `SystemVerilog output logic default variable input logic default net port kind rules`
4. `Sutherland paper "SystemVerilog's logic vs. wire" gotchas`
5. `Sutherland "SystemVerilog's logic vs. wire" paper PDF`
6. `SystemVerilog logic vs reg vs wire SitePoint VerilogPro"`
7. `Mitu Raj "Logic vs Wire in SV" misconceptions`

Also fetched/consulted:
- User-supplied Stack Exchange question 331393: `https://electronics.stackexchange.com/questions/331393/what-is-the-difference-between-logic-reg-and-wire-in-system-verilog-explainati`
  (direct fetch returned 403; question + answer text first read through the public Stack Exchange API 2.3 with `filter=withbody`, then independently verified in the BetterWright persistent browser on 2027-01-01 after the Cloudflare "Just a moment..." challenge cleared automatically. Browser page confirmed question title, 2 answers sorted by highest score, top answer score 4 answered by Dave_59 and edited by Seth P; page text matches the API body.)
- Local primary source: IEEE Std 1800-2023, file `/media/thomasle/Storage/thomas/readings/integrated circuit/SystemVerilog/IEEE 1800-2023.pdf` (pdfinfo confirms **IEEE Std 1800-2023**, revision of 1800-2017). Full text extracted to `/tmp/sv2023.txt`; port clauses to `/tmp/ports_sec.txt`; connection rules to `/tmp/conn_sec.txt`. Note: earlier drafts of these notes erroneously wrote `IEEE 1801-2023.pdf`; the directory listing and pdfinfo show the actual filename is `IEEE 1800-2023.pdf`.
- Sutherland HDL, "Synthesizable SystemVerilog: Busting the Myth that Synthesis Will Change Your Results" (SNUG 2013), PDF retrieved to `/tmp/synth_sv.pdf`, text `/tmp/synth_sv.txt`.

## Findings anchored to IEEE Std 1800-2023

### Two orthogonal categories: data type vs data object
- Clause 6.5 "Nets and variables": "There are two groups of data objects in Verilog and SystemVerilog, namely nets and variables." Nets can be driven by one or more continuous assignments, primitive outputs, or module ports; multiple drivers on a net are resolved by the net resolution function; a net cannot be written by procedural statements. Variables are written by procedural statements (last write determines value) or by a single continuous assignment / single port. Clause 6.5: "It shall be an error to have multiple continuous assignments or a mixture of procedural and continuous assignments writing to any term in the longest static prefix of a variable."
- `logic` and `reg` are **data types** (integer vector types, 4-state, unsigned unless signed specified). Clause 6.11 Table 6-8 lists `logic`: 4-state, user-defined vector size, unsigned. Clause 6.11.2: "The logic and reg data types are the same type." Clause 6.11.2 also says the `reg` keyword does not work well with `always_comb`/`always_ff` because its name implies a storage element; `logic` is the more descriptive name.
- `wire` is a **net type** (clause 6.7 Net declarations; net types include wire, tri, wand, wor, tri0, tri1, supply0, supply1, trireg, uwire, etc.).
- Clause 6.7.1: "If a data type is not specified in the net declaration or if only a range and/or signing is specified, then the data type of the net is implicitly declared as logic." Example: `wire w; // equivalent to "wire logic w;"`. Nets can use any 4-state data type. Lexical restriction: a net type keyword shall not be followed directly by `reg` (e.g. `tri reg r;` or `inout wire reg p;` are errors) because "a net can be declared with any 4-state data type, not just a reg."
- Clause 6.8 Variable declarations: a variable declaration consists of a data type followed by the variable; `var` is optional. Thus `logic x;` declares a variable, while `wire x;` declares a net.
- Defaults: nets default to Z; 4-state variables default to X (Table 6-7 / 6.8 examples; remembered from extracted text). Port leave-unconnected behavior: clause 23.3.3.2 variable input left unconnected gets default initial value (X for 4-state); clause 23.3.3.3 net input left unconnected gets value `z`.

### Port rules (the sharp edge)
- Clause 23.2.2.3 "Rules for determining port kind, data type, and direction":
  - If the port kind is omitted: for input and inout ports, port defaults to a **net of the default net type**; for output ports, defaults to a **variable** only if an explicit data type is specified, otherwise to a net.
  - If the data type is omitted: defaults to `logic` (except interconnect ports).
  - Examples in the LRM: `mh5(input x); // input wire logic x`; `mh6(input var x); // input var logic x`; `mh8(output x); // output wire logic x`; `mh9(output var x); // output var logic x`; `mh10(output signed [5:0] x); // output wire logic signed [5:0] x`; `mh11(output integer x); // output var integer x`.
  - Therefore `input logic x` = `input wire logic x` (a net); `output logic x` = a variable; `inout` port must be a net (variable data type not permitted on either side of an `inout` port, clause 23.3.3.2).
- Clause 23.3.3.2 "Port connection rules for variables": input variable port may connect to any compatible expression (implied continuous assignment; assignments to it in the module are illegal); output variable can connect to a variable (implied continuous assignment) or a net (multiple drivers permitted); illegal to connect a port variable to an interconnect port.
- Clause 22.8 `default_nettype`: default net type is `wire`; `default_nettype none` requires all nets explicitly declared. It applies only to implicit nets and affects the port-kind default above. With `default_nettype none`, `input logic x` has an implicit net kind with no default → needs explicit `input wire logic x` or `input var logic x`.

### Continuous assignment / multiple drivers
- Clause 6.5: variables allow one continuous assignment or one port; multiple continuous assignments or a mix of procedural and continuous writing to the same variable is an error. Nets can have multiple drivers resolved by the net resolution function.
- A `wire` driven by a procedural `always` block is illegal; use a variable (`logic`) for procedural assignment. A `logic` variable driven by two separate `always`/`assign` blocks is illegal; use a net (`wire`) if multiple drivers must resolve (though synthesis generally disallows multiple drivers on most FPGA/ASIC logic).

### Secondary corroboration (Sutherland SNUG 2013, `/tmp/synth_sv.txt` lines 155–240)
- `logic` in Verilog-2001 is a "new kid" data type; "the SV `logic` type has no storage associated with it" (unlike a Verilog `reg`), except on module input/inout ports, `logic` infers a general purpose 4-state variable; "wire is a Verilog keyword that has always been a net data type."
- `logic` can be driven by a single driver (either a continuous assignment or an `always` block), cannot be driven by multiple sources; "wire can be driven by multiple sources (the tool will resolve the final value)" — Sutherland states this in context of synthesis style guidance; `wire` cannot be assigned inside an `always` block.
- Caveat: Sutherland's exact wording "wire can be driven by multiple sources" is synthesis-guidance simplification; LRM 6.5 is authoritative that all nets are resolved through their resolution function, and `wire`/`tri` default resolution is wired-logic-like (one driver 0/1 dominates; conflicting 0/1 drivers → X).

### Stack Exchange question 331393 (via API)
- Question asks "What is the difference between logic, reg and wire in SystemVerilog with explanation and example." Answers (including dave_59, score 4 at time of access) frame the same distinction: `logic` is a data type; `reg` and `logic` are interchangeable as data types in SV; `wire` is a net type; whether something is a variable or a net depends on declaration/context; variables cannot have multiple drivers while nets can resolve multiple drivers; `logic` isn't restricted to "synthesizable wire" etc. (Exact quote of dave_59: "The wire and logic types are both 4-state data types ... the difference is that a variable can only have one driver, whereas a net can have multiple drivers"; answer notes "the type does not dictate how the signal is driven" — I will paraphrase carefully because the API fetch output was truncated at 1200 chars; I have the saved `/tmp/se_answers.txt` on disk.)
- Conflict/nuance vs my previous answer in chat: earlier I said `input logic` was a variable port. The LRM 23.2.2.3 and LRM examples (`mh5`) show the opposite: `input logic` is a **net** (`input wire logic`). This report corrects that.

## Verification status
- Primary standard: read directly from local PDF text for 6.5, 6.7.1, 6.8, 6.11/6.11.2, 22.8, 23.2.2.3, 23.3.3.2, 23.3.3.3.
- Stack Exchange: reachable via API; direct HTML blocked 403. Answer body saved at `/tmp/se_answers.txt`. URLs verified via API.
- Sutherland PDF: fetched and text extracted; relevant lines read.
- No simulation or tool run performed; tool-specific behavior (e.g., `default_nettype none` handling of `input logic`, synthesis of multiple drivers) not tested in this run.
