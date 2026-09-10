# MiniRT — 2-Week Execution Plan (Team of 2)

Based on the official 42 subject (v10.0): mandatory = plane/sphere/cylinder, translation+rotation on objects/camera (not spheres/lights), ambient+diffuse lighting, hard shadows, fluid window (ESC + red cross), strict `.rt` parser, clean error handling (`"Error\n"` + message), Norm compliance, no leaks/crashes. Bonus list = specular (full Phong), checkerboard, colored/multi-spot lights, one extra quadric (cone/etc.), bump mapping.

---

## Role Split

**Person A — Scene, Infrastructure & I/O owner**
Everything related to reading input, holding state, displaying output, and handling failure:
- Data structures (`t_scene`, `t_camera`, `t_light`, `t_object`, etc. — Person A owns the definitions, Person B consumes them)
- `.rt` file parser (tokenizing, validation, strict-order/range checking)
- MLX window setup (image buffer, `mlx_init`, `mlx_new_window`, `mlx_new_image`)
- Event management (`mlx_hook`/`mlx_loop`, ESC key, red-cross close, fluid window behavior)
- Error handling module (`Error\n<message>` + clean exit/free), used by everyone

**Person B — Math & Rendering owner**
Everything that turns scene data into pixel colors:
- Vector math library (`t_vec3`: add, sub, dot, cross, normalize, reflect)
- Camera → ray generation (FOV, viewport, per-pixel ray direction)
- Ray-object intersections (sphere, plane, cylinder) + normals
- Transformations (translation/rotation applied to objects/camera — not spheres/lights)
- Lighting model (ambient, diffuse, shadows)
- The core `trace_ray()` / `render_pixel()` function that Person A's loop calls into

**The seam between them:** Person A's render loop calls `int color = render_pixel(t_scene *scene, int x, int y)` — a function Person B implements. Person A never touches intersection/lighting math; Person B never touches MLX calls or the parser. Agree on this function signature on Day 1 and don't change it.

---

## Day 1 — Foundations & Contract

**Together (2–3h):**
- Define all structs: `t_vec3`, `t_ray`, `t_camera`, `t_light`, `t_object` (tagged union sp/pl/cy), `t_scene`
- Define the seam function signature: `int render_pixel(t_scene *scene, int x, int y)` returning an MLX-ready color int
- Agree on error convention: `ft_error(char *msg)` → prints `Error\n<msg>` to stderr, frees scene, exits 1
- Repo skeleton, Norm layout, `libft` folder if used

**Person A:**
- Write the struct definitions (`.h` files) — the shared contract, so build carefully and communicate before changing later
- Start MLX skeleton: open window, allocate image buffer, verify a static image displays

**Person B:**
- Write `vec3` math lib: add, sub, scale, dot, cross, normalize, length, reflect
- Stub `render_pixel()` returning a solid test color, so Person A has something to call immediately

---

## Day 2 — Parser Part 1 + Event Loop

**Person A:**
- Tokenizer: read `.rt` file, split into lines, then elements by whitespace/commas
- Identifier dispatch table (`A`, `C`, `L`, `sp`, `pl`, `cy`)
- Wire `mlx_hook` for keypress (ESC) and window-close (red cross) → both call the same clean-exit path
- Confirm window stays responsive (minimize/switch focus) per subject requirement

**Person B:**
- Camera ray generation: orientation vector → forward/right/up basis, FOV → viewport, per-pixel ray direction
- Unit-test ray generation independently (print a few sample ray directions for known camera configs) — no need to wait on the parser

**Sync:** Person A shares final struct field names/types now that parsing is underway; Person B adapts ray-gen to read from `t_camera` as defined.

---

## Day 3 — Parser Part 2 + Error Handling Module

**Person A:**
- Finish parsing all 6 element types into `t_scene`
- Full validation: ranges (ambient [0,1], RGB [0-255], normalized vectors [-1,1], FOV [0,180]), reject duplicate `A`/`C` (capital-letter elements = declared once only), reject malformed/missing fields
- Build out `ft_error()` fully: every parser failure routes through it, frees any partially-built scene, exits cleanly
- `.rt` extension check on argv, argument count check

**Person B:**
- Sphere intersection (quadratic formula, nearest positive root)
- Plane intersection (ray-plane dot product, handle parallel case)
- Sphere/plane normal calculation

**Milestone:** Program takes a `.rt` file, parses it correctly or exits with a clean error message — independent of rendering.

---

## Day 4 — Full Pipeline Connection

**Person A:**
- Connect parsed `t_scene` → render loop → `render_pixel()` per pixel → image buffer → `mlx_put_image_to_window`
- Use direct pixel-buffer memory access (`char *addr` manipulation), not `mlx_pixel_put` (too slow)
- Free-on-exit path fully tested (no leaks even mid-error)

**Person B:**
- Cylinder body intersection (infinite cylinder quadratic, clip by height along axis)
- Cylinder cap intersections (two disk checks)
- Cylinder normal (body vs. cap cases)
- Closest-hit selection logic across all objects in the scene (this lives in Person B's `render_pixel`)

**Milestone (end of Day 4):** First image on screen — even flat/ambient-only shading — using the real parser and real intersections together.

---

## Day 5 — Lighting: Ambient + Diffuse, and Transformations

**Person A:**
- Norm pass #1 on all files written so far
- Build a small library of test `.rt` scenes (one primitive at a time, then combined) to support Person B's testing
- Add defensive checks: division-by-zero guards, degenerate vector guards, surfaced as clean errors, not crashes

**Person B:**
- Ambient lighting application (`color × ambient_ratio × ambient_color`)
- Diffuse (Lambertian) shading: `N · L` clamped to [0,1]
- Translation/rotation transforms applied to objects and camera (build rotation from given axis vectors; spheres and lights excluded from rotation per subject)

**Sync point (end of Day 5):** All 3 primitives visible with ambient+diffuse shading and correct transforms. This is the make-or-break checkpoint — if cylinder/transform work isn't done, Day 6 becomes catch-up, not shadows.

---

## Day 6 — Shadows + Robustness Pass

**Person A:**
- Stress-test error handling: missing camera, duplicate `A`, out-of-range values, negative diameters, garbage tokens — confirm every case exits via `Error\n<msg>`, no crash, no leak (valgrind)
- Confirm window/event handling is rock solid (rapid ESC presses, closing mid-render, etc.)

**Person B:**
- Hard shadow implementation: shadow ray from hit point toward light, epsilon offset along normal (avoid self-shadowing acne), occlusion check limited to light distance
- Fix intersection edge cases surfaced by Person A's test scenes (tangent rays, cap seams, normal direction consistency)

**Milestone (end of Day 6): mandatory feature set complete** — 3 primitives, transforms, ambient+diffuse, hard shadows, clean parser, fluid window, clean errors.

---

## Day 7 — Integration Day (Mandatory Freeze)

**Together:**
- Run the full test scene library, compare against subject's example figures (single sphere+spot, cylinder, plane+cone-shape-check, combined scene, multi-object shadows)
- Full valgrind sweep (parser paths + render paths)
- Full Norm pass on all mandatory files
- Confirm Makefile: `$(NAME)`, `all`, `clean`, `fclean`, `re`, `bonus` rules present, no unnecessary relinking, `-Wall -Wextra -Werror`, `-lm` linked

**End of Week 1 goal: mandatory part fully functional and defendable. Do not start bonus until this is genuinely solid — bonus is worth 0 if mandatory isn't perfect.**

---

## Day 8 — Bonus Kickoff

**Person A:**
- Extend parser to accept bonus scene syntax (multiple lights with color, texture/bump map file paths) — keep in `_bonus.c/h`
- Extend error handling to cover new bonus fields
- Update Makefile `bonus` rule

**Person B:**
- Specular reflection term (Phong): reflect vector around normal, `(R·V)^shininess`, added to ambient+diffuse
- Start second quadric primitive: cone intersection (apex, double-cone clipping, cap)

---

## Day 9 — Bonus: Multi-Lights + Checkerboard

**Person A:**
- Multi-light scene storage (linked list or array of `t_light` in `t_scene`)
- Checkerboard pattern hook: since this affects color lookup at hit point, Person A wires the object's "pattern" flag/type into the struct; Person B implements the actual coordinate math

**Person B:**
- Multi-light shading: loop all lights, accumulate diffuse+specular per light, use per-light color (mandatory format already carries unused R,G,B — activate it)
- Checkerboard math itself: procedural pattern via world coords or UV, alternating color by coordinate parity
- Finish cone intersection edge cases

---

## Day 10 — Bonus: Bump Mapping / Polish + Norm

**Person A:**
- File-loading for bump/texture maps if attempted (read image data, error-handle missing/corrupt files)
- Norm pass #2 across all bonus files

**Person B:**
- Bump mapping: perturb surface normal from texture data (or procedural noise if no image loading yet)
- Otherwise: performance/quality polish on existing bonus features, ensure shadows work correctly per-light with multiple lights

**Feature freeze end of Day 10.**

---

## Day 11 — Full Regression Testing

**Together:**
- Rebuild/expand test scene set: rotated objects, camera edge cases (inside object, FOV extremes), overlapping shadows, multi-light + checkerboard combos
- Full valgrind pass (mandatory + bonus)
- Re-verify window fluidity and error handling haven't regressed from bonus additions
- Confirm bonus files stay isolated from mandatory files (mandatory eval is separate and must not be put at risk)

---

## Day 12 — README + Defense Prep

**Person A:** Write "Instructions" (compile/run) + technical explanation of parser/struct/window/error-handling design; prepare to justify these live
**Person B:** Write "Description" + "Resources" (including required AI-usage disclosure per subject) + technical explanation of math/lighting/intersection design; prepare to justify these live

**Together:**
- README first line exactly: `*This project has been created as part of the 42 curriculum by <login1>, <login2>*`
- Cross-explain each other's half of the codebase out loud — catches gaps before the real defense

---

## Day 13 — Mock Defense + Live-Edit Rehearsal

**Together:**
- Rehearse the "brief modification requested during evaluation" step (Ch. VIII) — practice small live edits under time pressure: add a field to a struct, tweak a shading formula, change window behavior
- Final Norm check across mandatory *and* bonus (one Norm error anywhere = 0)
- Final adversarial-input sweep (garbage `.rt` files, edge-case scenes)

---

## Day 14 — Freeze & Submit

- No new code
- Final `git log` cleanup, confirm only intended files tracked
- Verify bonus stays cleanly separated in `_bonus.{c,h}`
- Push well before deadline, rest before defense

---

## Responsibility Reference Table

| Area | Owner |
|---|---|
| Struct definitions | Person A (shared contract) |
| `.rt` parser | Person A |
| Error handling module | Person A |
| MLX window setup | Person A |
| Event hooks (ESC, red cross) | Person A |
| Render loop / image buffer writing | Person A |
| Vector math | Person B |
| Camera/ray generation | Person B |
| Intersections (sphere/plane/cylinder/cone) | Person B |
| Transformations | Person B |
| Lighting (ambient/diffuse/specular) | Person B |
| Shadows | Person B |
| `render_pixel()` seam function | Person B (called by Person A's loop) |

---

## Key Risk Table

| Risk | Mitigation |
|---|---|
| Cylinder/cone math eats extra days | Budgeted as their own focus (Day 4, Day 8-9); don't compress |
| Bonus code accidentally breaks mandatory Norm/behavior | Strict separation into `_bonus.{c,h}` from Day 8 onward |
| Rotation math wrong for camera/objects (spheres/lights excluded — easy to forget) | Explicit unit test: rotate a plane/cylinder/camera and confirm sphere/light stay unrotated |
| Shadow acne / self-intersection bugs | Epsilon offset from Day 6, tested against all primitive types |
| "Mandatory must be perfect or bonus = 0" | Don't touch bonus code until Day 7 checkpoint is fully green |
| Struct contract changes mid-project breaking both halves | Freeze core structs after Day 1, only add fields (don't rename/restructure) |
