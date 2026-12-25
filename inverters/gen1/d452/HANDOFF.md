# D452 handoff

## State

- 65,536 of 65,536 words are proved: 43,096 from source, 643 from the library, 2 by the linker and 21,795
  fill. There are 0 words from the original as blobs.
- All functions of `map/functions.tsv` are exact, from source or from the library. None are left.
- `python3 tools/gate.py` and `--native` print IDENTICAL. A version constant of 0x01C5
  (`src/boot/app_header.c`) makes the gate fail with one different word at 3E8000.
- About 200 variables are still `var_` plus the address, and many locals are `sN`.

## Next steps, all optional

- Name the remaining variables. Most are counters in `grid_ctrl.c`, `converter_isr.c`, `meas_mppt.c` and
  `pv_task.c`.
- Find what the six `if (0)` blocks in `converter_isr.c` were.

## Rules when editing

- After any change of declarations or a rename, run `python3 tools/ebss_solve.py --all --check`. The order of
  a file's variables in `.ebss` depends on the order of definition, the size and the spelling of the names.
  `ebss_solve.py` finds the order for most files; it wants the name in `map/data.tsv` first.
- `src/app/globals.c` (534 variables) is too large for its search. There it works to measure the layout,
  apply the inverse permutation to the block and repeat; two rounds were enough each time.
- Initialised variables make `.cinit` records and uninitialised ones do not; `= {0}` on an array makes one
  of one word. The records come in the order of `cinit_order` in `toolchain.toml`, which uses file stems.
- A name in `src/` needs the same name in `map/data.tsv` or `map/functions.tsv`.

## Compiler

CGT 16.9.6, `-v28 -ml -mt --float_support=fpu32 -O1`, and `// cflags: -Ooff` at the top of every C file with
code. The library is 16.9.6's own `rts2800_fpu32.lib`: all 13 members match, against 11 with 15.12.3 and 12
with 18.12.8.

## What the code generator does under -Ooff

The patterns in [D187's handoff](../d187/HANDOFF.md) hold here too. In addition:

- Scalars and one struct's members defined in the same file share one `MOVW DP`; extern scalars each load it.
  A call to a function of the same file keeps DP if that function does not change it. So `ups_transfer` and
  `short_delay` must be in the file of the interrupts that call them.
- Extern arrays are declared without a size.
- Flag words are plain `unsigned int` changed with `|=`, not bit-field unions.
- `ASR` or `LSR`, and `HIS`/`LO` or `GEQ`/`LT`, give the signedness. A signed compare, `IMPYL` or `L$$DIV`
  proves both operands signed. `(float)(int)` and `(float)(long)` differ.
- Arguments that need a conversion are evaluated before those that do not.
- Order in the control loops: `((long)a << 12) + (long)b * (-3500) + (long)c * 3000 + d`. T gets the second factor.
- `LL$$MPY` comes from `(long long)a * (unsigned int)b * c >> 22`.
- An `SB 1,UNC` over nothing is `if (0) { x = 1; }`. An empty body, no braces or a macro do not give it.
- Functions within a file were linked in address order, and the files by falling size. That gave the file
  boundaries.
