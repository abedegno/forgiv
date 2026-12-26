# D187 handoff

## State

- 65,536 of 65,536 words are proved: 48,984 from source, 939 from the library, 2 by the linker and
  15,611 fill. There are 0 words from the original as blobs.
- All functions of `map/functions.tsv` are exact, from source or from the library. None are left.
- `python3 tools/gate.py` prints IDENTICAL. Changing the version constant (187 in `arm_link_frame`) to 188
  makes it fail with one different word at 3EA5BE.
- Every variable has a name. Fault, status and flag bits are named bitfield members, and states, events, frame
  bytes and modes are constants. Each group in `src/include` says what its names rest on.
- Every function has a comment that was checked against the code. `match:` marks a shape that is there only
  because the image needs it.

## What has no name, and why

- **Members never read, or only cleared or set once** (`xNN`, `unusedN`): in `bms`, `bms_request`, `relay_ctl`,
  `pv_bus_pi`, `grid_v_hist`, `meas_fast`, `meas_avg`, `adc_ch`, `dcdc_ref`, `freq_resp`, `ofr_it`, `autotest`,
  `dc_acc`, `mppt`, `dc_meas`, `ac_sums`, `ac`, `mppt_flags`, `rcmu`, `rating_params`, `dsp_settings`, `cfg`, `cfg2`
  and `power_limits` (`x10`). `power_limits.lim_spare` is always the rating.
- **`cfg.cal_x11`, `cal_x12`, `cal_x14` to `cal_x17`:** set to 1.0 with the calibration words, never read.
- **`fault_grid1.b3`:** nothing sets it; it stops the PV boosts and is cleared by a timer.
- **`eps_cfg.b4` and `b14`:** the use does not tell the meaning.
- **`bms.alarm_flags` b0, b3, b5, b8, b12 and `bms.status2` b0, b1, b3, b6, b7, b11:** read, but nothing
  in the image sets them.
- **RCMU `trip` and `fast_trip`:** one-bit flags, `b0`.
- **Numbers left as numbers:** grid codes other than 4, the steps of the relay, insulation and residual current
  tests, and `state_trace` (see `state5_grid_pv`).
- **BMS HR1** is called the wake. The image shows only that it is written 1 with the calibration request (HR175)
  and 0 after it.

## Next step, optional

- Use this tree as the start for D189 to D199.

## Rules when editing

- After any change of declarations, also in a header, run `python3 tools/ebss_solve.py --check`. The order
  of a file's variables in `.ebss` depends on their types and definition order, on the functions the file
  defines and the externs it uses, and on where those are declared. The block between `ebss-begin` and
  `ebss-end` may then need a new order, which `ebss_solve.py` finds. The spelling of a name has no effect,
  so a rename made everywhere, headers included, moves nothing.
- `dc_unused` (CFC7) and `grid_unused` (CDCF) fill one-word gaps in the layout. Gaps from alignment must not
  get a variable.
- A name in `src/` needs the same name in `map/data.tsv` or `map/functions.tsv`.
- The `.cinit` records come in the order of `cinit_order` in `toolchain.toml`.
- A constant must have the type of the number it replaces, so all are plain `#define`s without a suffix or cast.
- Keep the form of a bit test. `x.all & NAME_M` and `x.bit.name` give different code, so both exist.
- Do not add or remove a declaration, a cast or an `else` that looks useless without running the gate.
- The 17 unused locals called `spareN` are not needed: the gate gives the same image without them. The
  `spare1` in `grid_ctrl_init` is a loop counter and is used.

## Compiler

CGT 16.9.6, `-v28 -ml -mt --float_support=fpu32 -O1`. All but the control library adds `-Ooff`, by the line
`// cflags: -Ooff` at the top of a file. The library is `rts2800_fpu32.lib` of 15.12.3.

## What the code generator does under -Ooff

- Two memory operands compared: the right one is loaded first. An integer sum of two globals has them the
  other way round. `a + b*(c)` and `b*c + a` use different registers.
- `AND`/`LSR` and a branch, without `TBIT` or `CMPB`: `0 == x.bit.name`. `TBIT`: `x.bit.name == 0` or
  `if (x.bit.name)`. `CMPB #1`: `x.bit.name == 1`.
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
