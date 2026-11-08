# What is left

Almost there. **Two typos in the parsing files**, plus `main.c`, plus the
norm.

Fixed since last time: the Makefile continuations, the `main` prototype,
`id_token_match`, `ft_atod`'s second `(*count)++`, both `d->` in
`parsing_elements.c`, `split_advanced`'s `field`, `utils.c`'s
`normalize_vec` calls, `parsing_objects.c` lines 61/65/68, and `vector.h`.
The runner now links Yamini's real `vec_ops_2.c` instead of the stub.

With the two typos fixed, `make` builds a binary and the suite passes
**107 of 108** checks — all 38 invalid scenes rejected, all 12 valid
accepted, valgrind clean on all 50.

---

## 1. `parsing_values.c:26` — a `]` where a `)` belongs

```c
if (ft_atod(field[i], &comp_vec[i]])
```

The subscript on `comp_vec[i]` closes correctly, then there is a second `]`
instead of the paren that closes `ft_atod(`. Fix:

```c
if (ft_atod(field[i], &comp_vec[i]))
```

Count the brackets right to left: `comp_vec[i]` closes the subscript,
then `)` closes `ft_atod(`, then `)` closes `if (`.

---

## 2. `parsing_objects.c:48` — missing `&`

```c
if(parsing_color(token[3], object->color))
```

`parsing_color` takes a `t_color *`, and `object->color` is a `t_color`.
Your plane and cylinder versions (lines 26 and 70) both have the `&` — this
one lost it. Fix:

```c
if (parsing_color(token[3], &object->color))
```

(Also add the space after `if`, which the Norm wants.)

---

## 3. `main.c` — still calls the rendering half

Lines 27–35 call `init_window`, `setup_hooks`, `render` and `mlx_loop`,
none of which exist or are declared, and `mlx.h` is not included. Line 30
also passes a string to `report_error`, which takes a `t_data *`.

These are warnings rather than errors today, but under `-Werror` in your
Makefile they stop the build. Until Yamini's half lands, cut `main` down to
the part that works:

```c
int	main(int argc, char **argv)
{
	t_data	data;

	if (argc != 2)
	{
		write(2, "Error\nusage: ./miniRT <scene.rt>\n", 33);
		return (1);
	}
	ft_bzero(&data, sizeof(t_data));
	if (parsing_scene(argv[1], &data))
		return (1);
	free_data(&data);
	return (0);
}
```

Note the test suite does not use your `main.c` at all — it has its own in
`tests/parse_main.c` — so the suite runs green even while this file is
broken. But `make` will not.

---

## 4. Norminette: 1317 errors, and they are nearly all one thing

| File | Errors |
|---|---|
| `minirt.h` | 205 |
| `parsing_scene.c` | 160 |
| `parsing_objects.c` | 129 |
| `parsing_values.c` | 122 |
| `ft_atod.c` | 118 |
| `split_advanced.c` | 115 |
| `utils.c` | 110 |
| `parsing_elements.c` | 83 |
| `file_reader.c` | 81 |
| `utils_objects.c` | 65 |
| `dispatch.c` | 64 |
| `tokenizer.c` | 49 |
| `vector.h` | 16 |

By category:

| Count | Error |
|---|---|
| 556 | `SPACE_REPLACE_TAB` |
| 480 | `TOO_FEW_TAB` |
| 101 | `CONSECUTIVE_SPC` |
| 63 | `SPACE_EMPTY_LINE` |
| 40 | `SPACE_BEFORE_FUNC` |
| 27 | `LINE_TOO_LONG` |
| 20 | `SPC_BFR_PAR` |
| 20 | `SPACE_AFTER_KW` |

**About 1240 of the 1317 are the same mistake: your editor indents with
spaces, the Norm requires tabs.** This is one setting and one re-indent,
not 1240 edits.

In VS Code: open a `.c` file, click `Spaces: 4` in the status bar at the
bottom right, choose **Indent Using Tabs**, then **Convert Indentation to
Tabs**. Set `"editor.insertSpaces": false` in settings so it stays that way.
The alternative from a terminal, run once in the repo:

```sh
find src include -name '*.c' -o -name '*.h' | xargs unexpand -t4 --first-only
```

That also clears `SPACE_BEFORE_FUNC` (the space between a return type and a
function name must be a tab) and `SPACE_EMPTY_LINE` if you strip trailing
whitespace at the same time.

Two categories need real edits:

**`SPC_BFR_PAR` and `SPACE_AFTER_KW` (40 total)** — `if(`, `while(`,
`return(` all need a space: `if (`, `while (`, `return (`.

**`LINE_TOO_LONG` (27)** — almost all error-message strings. Adjacent
string literals are joined by the compiler, so split them:

```c
return (set_error(data, "ambient colour must be three values, "
        "each in the range 0 to 255"));
```

Worst: `parsing_elements.c` 24, 29, 42, 54; `parsing_objects.c` 25, 27,
64, 71; `tokenizer.c` 15.

`minirt.h`'s 205 are all alignment — the Norm wants a single tab between
the return type and the name, not a run of spaces.

---

## For Yamini (not blocking you)

`vec_ops_2.c` compiles and works. `vec_ops_1.c` still has four real bugs:

- **line 31** `add_vecs`: `vec_1->x + vec_1->x` should be `vec_2->x`
- **line 47** `sub_vecs`: `vec_1->x - vec_1->x` is always 0
- **line 71** `dot_product` returns the **angle in degrees**, not the dot
  product. Shading needs the raw value
- **lines 116–118** `cross_product`: `vec_2->z*vec_2->y` should be
  `vec_1->z*vec_2->y`, and the y term needs its sign flipped

Also `cross_product` and `get_world_basis_vector` return `malloc`'d
pointers — per pixel that is 480,000 allocations a frame. Return by value.
And `normalize_vec` divides by the length with no zero guard; your
`parsing_direction` rejects the null vector first, so it is safe from the
parsing side only.
