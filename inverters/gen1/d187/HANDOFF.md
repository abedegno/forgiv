# D187 handoff

State: the whole image is rebuilt from source. `python3 tools/gate.py` prints IDENTICAL with 0 original-word blobs.
What is left is names and comments, see the README when it exists; code changes are not needed.

- After any change of declarations (also in headers) run `python3 tools/ebss_solve.py --check`: the `.ebss`
  order depends on the number of symbols the compiler has seen, so the block between `ebss-begin` and
  `ebss-end` may need a new order.
- A name in `src/` needs its row in `map/data.tsv` (address, name).
