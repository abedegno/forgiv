# D187 handoff

## State

- 65,536 of 65,536 words are proved: 48,984 from source, 939 from the library, 2 by the linker and
  15,611 fill. There are 0 words from the original as blobs.
- All functions of `map/functions.tsv` are exact, from source or from the library. None are left.
- `python3 tools/gate.py` prints IDENTICAL. Changing the version constant (187 in `arm_link_frame`) to 188
  makes it fail with one different word at 3EA5BE.
- Every variable has a name. Some struct members do not (`xNN`, `unusedN`). Bits of the fault and
  status words are still numbers (`bit.b9`), as is `op_state` (0 idle, 1 start, 3 fault, 4 update,
  5 grid with PV, 6 grid with battery, 7 EPS with PV, 8 EPS with battery).

## Next steps, all optional

- Name the fault bits and states with constants, as D922 does.
- Use this tree as the start for D189 to D199.

## Rules when editing

- After any change of declarations, also in a header, run `python3 tools/ebss_solve.py --check`. The
  order of a file's variables in `.ebss` depends on how many symbols the compiler has seen before, so the
  block between `ebss-begin` and `ebss-end` may need a new order. `ebss_solve.py` finds it.
- `dc_unused` (CFC7) and `grid_unused` (CDCF) fill one-word gaps in the layout. Gaps from alignment must not
  get a variable.
- A name in `src/` needs the same name in `map/data.tsv` or `map/functions.tsv`.
- The `.cinit` records come in the order of `cinit_order` in `toolchain.toml`.
- Declarations called `spareN` are locals that the original reserves room for and never uses.

## Compiler

CGT 16.9.6, `-v28 -ml -mt --float_support=fpu32 -O1`. All but the control library adds `-Ooff`, by the line
`// cflags: -Ooff` at the top of a file. The library is `rts2800_fpu32.lib` of 15.12.3.

## What the code generator does under -Ooff

- Two memory operands compared: the right one is loaded first. An integer sum of two globals has them the
  other way round. `a + b*(c)` and `b*c + a` use different registers.
- `AND`/`LSR` and a branch, without `TBIT` or `CMPB`: `0 == x.bit.bN`. `TBIT`: `x.bit.bN == 0` or
  `if (x.bit.bN)`. `CMPB #1`: `x.bit.bN == 1`.
- `MOV AL,#K; CMP AL,@u` is `u == K`. `MOVL XAR4,#K; MOVU ACC,@u; CMPL` is `K == u`.
- Two `MOVB #0`, `TBIT`, `NTC`, `CMPB #0` is `x = !(v & 1)`.
- A tree of compares after the bodies is a `switch`, often on a local copy of the parameter.
- After `Y = X; Z = Y;` later code uses the variable that was stored last.
- A loop whose counter or bound is a variable defined in the file has its first test twice. With a struct
  member or an extern struct it starts with a jump to the test at the bottom.
- Variables and structs that the file defines share one `MOVW DP`. Extern structs share it within one struct.
  An element of an extern array does not share it.
- The size of a struct matters: `ac` has to be one struct of 170 words for `grid_power_filter`. A struct or
  array of up to 64 words does not cross a page; a larger one starts on a page.
- `p->member` with an offset over 7 gives `MOVB ACC,#k; ADDL`. `&array_of_struct[i]` gives `MOV T,#size; MPYXU`.
- Vendor habits that were needed: `x = (x = x >= 8000 ? 8000 : x) <= 100 ? 100 : x` in
  `current_limit_tapers`, `else extra = extra;` in `q_fixed_pf`, an early `return` with the body in braces in
  `grid_freq_protect`, `if (count++ > 30)` in `mppt_pv1`, and Yoda conditions in places.

## What did not work

- The application at plain `-O1`, as in D922: the image keeps its locals on the stack and reloads them, which
  only `-Ooff` gives.
- Dummy variables in every gap of `.ebss`: the alignment moves again.
- Separate variables for the parts of `ac`: the order of loads in `grid_power_filter` differs.
