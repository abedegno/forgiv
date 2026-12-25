# D187 handoff

State: 45,273 of 65,536 words are still original-word blobs. The gate is IDENTICAL with them.

- `python3 tools/gate.py` proves every source and links the whole image.
- `toolchain.toml` `[gate] cinit_order` has a `blob:N` entry for each file whose `.cinit` records are
  not proved; replace it with the file's stem when the file is in `src/`.
- Library: `rts2800_fpu32.lib` of 15.12.3. Compiler: 16.9.6, `-v28 -ml -mt --float_support=fpu32 -O1`.
  The control library files (`src/app/control`: pll, pi_ctrl, pid_*, island_detect, ac_ctrl,
  current_ctrl) match with those flags. The rest of the application is compiled with `-Ooff` added
  (`// cflags: -Ooff`).
