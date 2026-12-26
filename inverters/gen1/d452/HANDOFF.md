# D452 handoff

## State

- 65,536 of 65,536 words are proved: 43,096 from source, 643 from the library, 2 by the linker and 21,795
  fill. There are 0 words from the original as blobs.
- All functions of `map/functions.tsv` are exact, from source or from the library. None are left.
- `python3 tools/gate.py` and `--native` print IDENTICAL. A version constant of 0x01C5
  (`src/boot/app_header.c`) makes the gate fail with one different word at 3E8000.
- The readability pass is done: named constants, one header per subsystem, a comment on every function. The
  variables without a name are listed below.

## Next steps, all optional

- Explain grid codes 2, 3, 7, 8, 10 and 11. They are still numbers, because only 4 (Italy, CEI 0-21) is
  documented.
- Find what the six `if (0)` blocks in `converter_isr.c` were.

## What has no name

- Only cleared: `var_A71D` (`batt_vars_clear`), `var_A7A9` (`set_run_mode`), `var_AC48` (`freq_watt_update`),
  `var_ADE6`, `var_ADE7`, `var_ADEF` (`mppt_run`), `var_AC2B` (`task2`, with the overload counters).
- Cleared and tested, never raised: `var_AC62` (`leak_check`).
- Written with values and never read: `var_A726` (`converter_isr.c`: 0 from the start of a change-over, 1
  otherwise) and `var_A7E4` (`model_limits_set`: 0, or 1 in the other modulation mode).
- 47 variables `unused_XXXX` have no reference in the image. They only hold their place. 18 of
  them have no row in `map/data.tsv`; the tools take the address from the name.
- Names that say what the code does and not what it is for: `BMS_STATUS_LOW2`, the `PV_BUS_RAMP` modes,
  `restart_pin_set` (GPIO27) and the settings called `hrNNN`.

## Rules when editing

- After any change of declarations, run `python3 tools/ebss_solve.py --all`. The order of a file's variables
  in `.ebss` depends on their types and definition order, on the functions the file defines and the externs
  it uses, and on where those are declared. The spelling of a name has no effect, so a rename made
  everywhere, headers included, moves nothing. `ebss_solve.py` finds the order, in one or two rounds for
  every file, `globals.c` too. It wants the name in `map/data.tsv` first: a variable without an address
  there makes the search run for a long time and fail.
- The headers of `src/include` come in through `globals.h` only. A constant (`#define`) cannot move variables
  or change code if its value is spelled as the number was: 0x8000 is unsigned, 32768 is a long.
- `match:` in a comment marks a shape that is needed for the original words.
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
- `p_active_arm` is misnamed: it is the constant 0x0201 set at start-up and sent as HR3. The name is still to be
  changed.
