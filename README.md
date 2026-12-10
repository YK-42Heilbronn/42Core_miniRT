*This project has been created as part of the 42 curriculum by ileongar and ykonka.*

# 42Core_miniRT

### Description

miniRT is a ray tracer written in C. It reads a plain-text description of a three-dimensional scene and renders that scene into a window, computing the colour of every pixel from the geometry of the objects and the light falling on them.

The goal of the project is to build a renderer from first principles. There is no engine and no 3D library: the only external dependency draws pixels into a window. Everything between the scene file and those pixels — the camera model, the ray–object intersection mathematics, the surface normals, the lighting and the shadows — is implemented here.

For each pixel, a ray is cast from the camera through the corresponding point on the image plane. Every object in the scene is tested against that ray and the nearest intersection wins. At that point the surface normal is computed and a second ray is cast toward the light; if nothing blocks it the pixel receives ambient plus diffuse light, and if something does, ambient light only. That is what produces the shading and the hard shadows.

<table> <tr> <td width="33%" valign="top">
Shapes

Spheres, planes and finite capped cylinders, in any number and combination, each independently positioned, oriented and coloured.

</td> <td width="33%" valign="top">
Light

One point light plus a global ambient term, producing diffuse shading and hard shadows cast by every object in the scene.

</td> <td width="33%" valign="top">
Window

Resizable, minimisable and movable, with the image re-rendered correctly at any size.

</table> This repository implements the <b>mandatory part</b> of the subject.

![Sphere and Cylinders Rendered in Space using Raytracer implemented in this project](resources/balls_and_bats.png)

### Instructions

#### Requirements

<table> <tr><td><b>Compiler</b></td><td><code>cc</code> with C99 support</td></tr>
<tr><td><b>Build tools</b></td><td><code>make</code> <tr><td><b>Graphics</b></td><td><a href="https://github.com/codam-coding-college/MLX42">MLX42</a></td></tr> <tr><td><b>Platform</b></td><td>macOS (Apple Silicon or Intel), Linux</td></tr> </table>

MLX42 does not need to be installed. The Makefile clones it into libs/ on the first build and compiles it there.

#### Compilation

<table> <tr><td><code>make</code></td><td>builds <code>miniRT</code></td></tr> <tr><td><code>make clean</code></td><td>removes object files and the MLX42 build</td></tr> <tr><td><code>make fclean</code></td><td>the above, plus the binary</td></tr> <tr><td><code>make re</code></td><td><code>fclean</code> then <code>make</code></td></tr> </table>

#### Execution

./miniRT < scene >.rt

Exactly one argument, and the file must carry the .rt extension.

<table> <tr><td><code>ESC</code></td><td>close the window and exit</td></tr> <tr><td>close button</td><td>close the window and exit</td></tr> <tr><td>drag a window edge</td><td>re-render at the new size</td></tr> </table> </td> </tr> </table>


#### Scene file format

One element per line, fields separated by one or more spaces. Blank lines are ignored. Identifiers are case-sensitive: sp is a sphere, SP is an error. A, C and L must each appear exactly once; objects may appear any number of times, in any order.

#### Elements

<table>
A < ratio > < R,G,B >
<table>
C < x,y,z > < nx,ny,nz > < fov >
<table>
L < x,y,z > < ratio > < R,G,B >
<table><table><table>
sp < x,y,z > < diameter > < R,G,B >
<table>
pl  < x,y,z > < nx,ny,nz > < R,G,B >
<table>
cy  < x,y,z > < nx,ny,nz > < diameter > < height > < R,G,B >

<table>
Sizes are given as <b>diameter</b>, not radius, for both spheres and cylinders. Orientation vectors need not be unit length; they are normalised once the whole file has parsed successfully.

#### Accepted values

<table><tr><th align="left">field</th><th align="left">range</th></tr> <tr><td><code>ratio</code></td><td><code>0.0</code> &ndash; <code>1.0</code></td></tr> <tr><td><code>R,G,B</code></td><td>three integers, <code>0</code> &ndash; <code>255</code></td></tr> <tr><td><code>x,y,z</code></td><td>any number</td></tr> <tr><td><code>nx,ny,nz</code></td><td>each <code>-1.0</code> &ndash; <code>1.0</code>, not all zero</td></tr> <tr><td><code>fov</code></td><td><code>0</code> &ndash; <code>180</code> degrees</td></tr> <tr><td><code>diameter</code>, <code>height</code></td><td>greater than zero</td></tr> </table> </td> </tr> 

#### Example
<table>
A  0.2 255,255,255
<table>
C  0,5,-60 0,0,1 50
<table>
L  -30,35,-40 0.8 255,255,255
<table><table><table>
pl 0,-20,0 0,1,0 190,190,190
<table>
sp -8,0,0 24 255,90,90
<table>
cy 8,0,0 0,1,0 16 40 90,200,255
<table>
A grey ground plane, a red sphere floating above it and a blue cylinder standing on it, lit from the upper left. This is the image at the top of this file.

#### Transformations

Position and orientation are part of the scene description, so a translation or a rotation is applied by changing an element's fields.

## Resources & References

* **[Ray Tracing in One Weekend](https://raytracing.github.io/books/RayTracingInOneWeekend.html)** — Peter Shirley. The clearest introduction to the camera model and ray–sphere intersection.
* **[Scratchapixel](https://scratchapixel.com)** — Lessons on ray–plane and ray–sphere intersection, and on generating camera rays from a field of view.
* **[Physically Based Rendering](https://www.pbr-book.org/)** — Pharr, Jakob and Humphreys. Reference for shading and geometry, well beyond what the mandatory part needs.
* **[Line–sphere intersection](https://en.wikipedia.org/wiki/Line%E2%80%93sphere_intersection)** — The quadratic used in `i_sphere.c`.
* **[Rodrigues' rotation formula](https://en.wikipedia.org/wiki/Rodrigues%27_rotation_formula)** — Rotating a vector about an arbitrary axis.
* **[Phong reflection model](https://en.wikipedia.org/wiki/Phong_reflection_model)** — The ambient and diffuse terms.
* **[MLX42 documentation](https://github.com/codam-coding-college/MLX42/blob/master/docs/index.md)** — Window creation, image buffers and event hooks.


#### Use of AI

## AI Usage

AI assistants (Claude, ChatGPT, Perplexity) were used during development for the following tasks:

1. **Code review** — Reading our source files and reporting bugs, memory errors and 42 Norm violations, which we then fixed ourselves.
2. **Debugging** — Interpreting compiler and linker errors, `lldb` backtraces and segmentation faults, and locating their causes.
3. **Test scenes** — Generating `.rt` files for edge cases such as a camera placed inside a sphere, a camera aligned with the world up vector, and malformed scene files, then checking the rendered output against the expected geometry.
4. **Explanation** — Clarifying the mathematics of ray–cylinder intersection, camera basis vectors, and the relationship between field of view and aspect ratio.
5. **Build configuration** — The `Makefile` rules that fetch and build MLX42, and the platform-dependent linker flags.

