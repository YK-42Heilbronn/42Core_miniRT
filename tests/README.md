# Parsing test suite

Built against **your** names: `parsing_scene`, `split_advanced`, `ft_atou`,
`parsing_direction`, `parsing_color`, `validate_scene`, `t_vec`,
`data->error_line`.

Not part of the submission — the subject says test programs "do not need to
be submitted and will not be graded". Keep them anyway; they are what makes
the parsing half of the defence quick.

> **Read `BLOCKERS.md` first.** Two typos are left in the parsing files
> (`parsing_values.c:26`, `parsing_objects.c:48`), plus `main.c` still
> calling the unwritten rendering half. With those fixed this suite passes
> 107 of 108 checks; the last one is norminette.

## Install

Drop `tests/`, `scenes/` and `bad_scenes/` at your repo root, next to
`src/`, `include/` and `libs/`:

```
miniRT/
├── include/        minirt.h, vector.h
├── libs/libft/
├── src/parsing/    your 11 parsing files
├── src/vector/     Yamini's vec_ops
├── scenes/         12 valid
├── bad_scenes/     36 invalid
└── tests/          this folder
```

## Run

```sh
bash tests/run_tests.sh        # unit + scenes + arguments + norm
bash tests/run_tests.sh -v     # also dump what each valid scene parsed to
bash tests/run_tests.sh -l     # also valgrind every case
```

Exit status is 0 when everything passes, so it drops into a git hook as-is.

## What it compiles

Only your 11 parsing files plus libft:

```
parsing_scene  file_reader  tokenizer  dispatch  parsing_elements
parsing_objects  utils_objects  parsing_values  split_advanced
ft_atod  utils
```

No MiniLibX, no `main.c`, no rendering files. Those 11 need exactly one
symbol from outside themselves and libft: `normalize_vec`, called by
`validate_scene`. The runner uses Yamini's real `vec_ops_2.c` when it
compiles cleanly, and falls back to `tests/vec_stub.c` when it does not.
Since `vector.h` gained `<stdlib.h>` it uses her real file. The build
banner always says which one it used, so a stale stub cannot quietly stand
in for real code.

The runner finds your files by name with `find`, so it does not care how
`src/` is organised. If you rename a parsing file, update the list at the
top of `run_tests.sh`.

## What it checks

| Layer | Count | Checks |
|---|---|---|
| Unit | 84 cases | `ft_atod`, `split_advanced`, `ft_atou`, `parsing_direction`, `parsing_color` against value tables |
| Valid scenes | 12 | exit 0, nothing on stderr |
| Invalid scenes | 38 | exit 1, stderr line 1 is exactly `Error` |
| Arguments | 7 | none, two, wrong extension, bare `.rt`, missing file, directory |
| Leaks | 50 | valgrind over every scene (`-l`) |
| Norm | 1 | norminette over your parsing files and headers |

Both layers earn their place. Disabling the `diameter <= 0` check is caught
only by the scene layer; loosening `split_advanced` to accept a trailing
comma is caught only by the unit layer.

## Known gap

One case is **XFAIL** — reported, not counted. `ft_atod` has no overflow
guard, so 1 followed by 400 zeros parses to infinity rather than being
rejected. In a scene that means an infinite diameter reaches the renderer
and every ray against that object returns NaN.

To close it: bound the accumulator in `handle_digits` and `handle_fraction`
(reject once the value passes, say, 1e15), then flip that row's last field
from `1` to `0` in `unit_atod.c`.

## Files

| File | Role |
|---|---|
| `run_tests.sh` | the runner |
| `parse_main.c` | standalone main: parse a scene, dump it, no MiniLibX |
| `unit_main.c` | unit runner and shared helpers |
| `unit_atod.c` | `ft_atod` and `split_advanced` tables |
| `unit_values.c` | `ft_atou`, `parsing_direction`, `parsing_color` tables |
| `unit.h` | case structs and prototypes |
| `vec_stub.c` | `normalize_vec`, used only when `vec_ops` is unusable |
| `BLOCKERS.md` | the 30 compile errors, with line numbers |

## Adding cases

A new error path is one file in `bad_scenes/` — the runner picks up
anything matching `*.rt`, no registration needed. A new unit case is one
row in the relevant table.
