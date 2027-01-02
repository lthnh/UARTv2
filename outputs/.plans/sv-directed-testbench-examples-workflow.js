return await runs.all([
  { key: "guidance", agent: "researcher", task: "Read outputs/.plans/sv-directed-testbench-examples-T1.md and write outputs/.drafts/sv-directed-testbench-examples-research-T1.md." },
  { key: "examples", agent: "researcher", task: "Read outputs/.plans/sv-directed-testbench-examples-T2.md and write outputs/.drafts/sv-directed-testbench-examples-research-T2.md." },
  { key: "pitfalls", agent: "researcher", task: "Read outputs/.plans/sv-directed-testbench-examples-T3.md and write outputs/.drafts/sv-directed-testbench-examples-research-T3.md." },
]);
