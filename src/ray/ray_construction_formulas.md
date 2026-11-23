# Ray Construction Formulas (MiniRT)

## Given

- Camera position: `e` in R^3
- Orientation (view) vector: `d` in R^3, `d != 0`
- Vertical FOV: `fov_y` (radians)
- Image resolution: width `W`, height `H`
- Pixel indices: `i in [0, W-1]`, `j in [0, H-1]`
- World up hint: `up_world` (e.g. `(0,1,0)`)

---

## 1. Build orthonormal camera basis

### 1.1 Normalize view direction

\`\`\`
w = d / ||d||
\`\`\`

### 1.2 Compute right vector

\`\`\`
u = (up_world x w) / ||up_world x w||
\`\`\`

### 1.3 Compute true up vector

\`\`\`
v = w x u
\`\`\`

Now `{u, v, w}` is an orthonormal basis.

---

## 2. Compute FOV half-angles and aspect ratio

\`\`\`
a = W / H
\`\`\`

\`\`\`
theta_y = fov_y / 2
\`\`\`

\`\`\`
theta_x = atan(a * tan(theta_y))
\`\`\`

---

## 3. Map pixel to normalized coordinates

\`\`\`
x = (2*i + 1) / W - 1
\`\`\`

\`\`\`
y = 1 - (2*j + 1) / H
\`\`\`

So `x, y in (-1, 1)`, with `y` increasing upward.

---

## 4. Build unnormalized ray direction

\`\`\`
r = w
  + x * tan(theta_x) * u
  + y * tan(theta_y) * v
\`\`\`

---

## 5. Normalize direction and form ray

\`\`\`
O = e
\`\`\`

\`\`\`
D = r / ||r||
\`\`\`

Ray equation (world space):

\`\`\`
p(t) = O + t * D,  t >= 0
\`\`\`

Here:

- `O` = ray origin (camera position)
- `D` = normalized ray direction
- `t` = ray parameter (distance along the ray, since `D` is normalized)
- `p(t)` = 3D point at distance `t` from the origin along the ray

---

## Optional: viewport-based form

If you prefer to think in terms of a viewport of width `w` and height `h` at distance `d` from the camera:

\`\`\`
h = 2 * d * tan(theta_y)
\`\`\`

\`\`\`
w = h * a
\`\`\`

Pixel offsets:

\`\`\`
s_x = ((2*i + 1) / W - 1) * (w / 2)
\`\`\`

\`\`\`
s_y = (1 - (2*j + 1) / H) * (h / 2)
\`\`\`

Pixel point on image plane:

\`\`\`
P_ij = e + d * w + s_x * u + s_y * v
\`\`\`

Ray:

\`\`\`
O = e
\`\`\`

\`\`\`
D = (P_ij - e) / ||P_ij - e||
\`\`\`

\`\`\`
p(t) = O + t * D,  t >= 0
\`\`\`

Both forms are equivalent; use whichever matches your implementation style.

---

## Notes

- `t` is the unknown you solve for during intersection tests.
- `t = 0` is the camera position.
- `t > 0` is in front of the camera.
- The closest valid intersection has the smallest `t > 0`.
