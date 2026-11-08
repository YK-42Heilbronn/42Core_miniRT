# Parsing test suite

Not part of the submission. The subject says test programs "do not need to be
submitted and will not be graded" — but they are useful at defence, so keep
them in the repo and be ready to run them.

## Run

```sh
bash tests/run_tests.sh          # unit tests + all scenes + argument cases
bash tests/run_tests.sh -v       # also show what each scene parsed to
bash tests/run_tests.sh -l       # also run valgrind on every case
```

Exit status is 0 when everything passes, 1 otherwise, so it drops straight
into a git hook or CI if you want one.

## What it compiles

**Only the 12 files in `src/parsing/`, plus `include/minirt.h` and your
libft.** MiniLibX is never linked, `src/render/`, `src/intersect/`,
`src/window/` and `src/main.c` are never touched, so the suite runs green
on your half alone — before the rendering half exists, or while it is
broken.

Those 12 files need exactly one symbol from outside themselves and libft:
`vec_norm`, called by `validate.c`. The runner links the real
`src/math/*.c` when that folder is there, and falls back to
`tests/vec_stub.c` when it is not. The build banner says which one it used,
so a stale stub can never silently stand in for real code.

Verified both ways: in a folder holding nothing but `src/parsing/`,
`include/minirt.h`, `libft/`, `tests/` and the scene folders, all 105
checks pass.

## What it checks

| Layer | Count | Checks |
|---|---|---|
| Unit | 78 cases | `ft_atod`, `split3`, `ft_atou8`, `parse_dir`, `parse_color` against value tables |
| Valid scenes | 12 | exit 0, nothing on stderr |
| Invalid scenes | 36 | exit 1, stderr line 1 is exactly `Error`, line 2 non-empty |
| Arguments | 8 | none, two, wrong extension, bare `.rt`, missing file, directory |
| Leaks | 48 | valgrind over every scene, `--error-exitcode` on leaks (`-l`) |
| Norm | 1 | norminette over `include/` and `src/` |

Both layers earn their place: disabling the `<= 0` diameter check is caught
only by the scene layer, while loosening `split3` to accept a trailing comma
is caught only by the unit layer.

## Files

| File | Role |
|---|---|
| `run_tests.sh` | the runner |
| `parse_main.c` | standalone main: parse a scene, dump it, no MiniLibX |
| `unit_main.c` | unit runner and shared helpers |
| `unit_atod.c` | `ft_atod` and `split3` tables |
| `unit_values.c` | `ft_atou8`, `parse_dir`, `parse_color` tables |
| `unit.h` | case structs and prototypes |
| `vec_stub.c` | `vec_norm`, used only when `src/math/` is absent |

## Known gap

One case is marked **XFAIL** and reported but not counted: `ft_atod` has no
overflow guard, so 1 followed by 400 zeros parses to infinity instead of
being rejected. In a scene that means an infinite diameter reaches the
renderer and every ray against that object returns NaN.

To close it, bound the accumulator inside `read_digits`/`read_frac` (reject
once the value passes, say, 1e15) and flip that case's `xfail` field from
1 to 0 in `unit_atod.c`.

## Adding cases

A new error path needs one file in `bad_scenes/` — the runner picks up
anything matching `*.rt`, no registration needed. A new unit case is one row
in the relevant table in `unit_atod.c` or `unit_values.c`.
