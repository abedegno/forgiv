# D452 handoff

State: the draft of the application is in `src/app/f*.c` and `ram.c` (addresses in the names), most
functions match with `tools/match.py`. The gate is not adapted yet (`tools/gate.py` still has D187's
addresses). See `../d187/HANDOFF.md` for the code patterns of `-Ooff`; they hold here too.

- Compiler 16.9.6, `-v28 -ml -mt --float_support=fpu32 -O1`, every file with `// cflags: -Ooff`.
- Run-time library: 16.9.6's own `rts2800_fpu32.lib` (`tools/libfind.py` places 13 members).
- Flag words are plain `unsigned int` changed with `|=`, not bit-field unions: a loop on a union member
  starts with a jump to its test, the image repeats the test.
- Types: a signed compare, `IMPYL` or `L$$DIV` proves both operands signed.
