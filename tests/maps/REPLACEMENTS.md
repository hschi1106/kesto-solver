# Map Replacements

One requested map is not solvable under the exact simultaneous movement rule:

- `map10.txt`: the block that starts on a target cannot return while the other
  block stays on its interior target on an open board.

The replacement keeps the same intent:

- `map10.txt` still tests `X` as both block and target, plus another block, with
  the `X` held by the board boundary while the second block moves onto its target.
