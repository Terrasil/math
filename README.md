# Math

Header-only C++26 mathematics library in `te::math`. Fixed-size arithmetic has no dynamic allocations or external dependencies. Designed for GCC/MinGW-w64 with compiler autovectorization, without a fast-math requirement.

## Usage

```cpp
#include <math/math.h>
using namespace te::math;

constexpr vector<float, 3> a{1, 2, 3};
constexpr vec3<float> b{4, 5, 6};
constexpr auto d = dot(a, b);
mat4<int> m = {1, 2, 3, 4, 5, 6, 7, 8,
               9, 10, 11, 12, 13, 14, 15, 16};
mat3<float> upper = m.cast<float>();
auto exact_shape = m.cast<float, 3, 3>();
auto p = identity<float, 4> * vec4<float>{a, 1};
color c{1, 0, 0, 1};
c.g = .5f;
auto linear = srgb_to_linear(c);
```

## Types

- `vector<T,N>` (`vec<T,N>` is the legacy spelling) for N >= 2. `vec2<T>`, `vec3<T>`, `vec4<T>` default their scalar argument to `float` (`vec3<>` in type contexts). Fixed-size aliases use suffixes exclusively: `vec3f`, `vec3d`, `vec3i`, `vec3ui`, `vec3l`, etc. Old prefixed spellings are removed.
- `matrix<T,C,R=C>` (`mat<T,C,R>` is the legacy spelling) for C,R >= 2, with column-major storage and `m[column][row]`. `mat2<T>`, `mat3<T>`, `mat4<T>` and `mat2x3<T>` etc. are typed aliases with default `float`. Suffix aliases include `mat4f`, `mat4d`, `mat4i`, `mat4ui`, `mat4l`, `mat4ul`, `mat2x3us` and all other 2–4 shapes. Default construction is zero; a single scalar initializes the diagonal. Flat scalar initializer lists are column-major.
- `quaternion<T>` (`quat_t<T>` is the legacy spelling) stores `w,x,y,z` in that order. Default construction is identity; `quatf`, `quatd`, `quatld` are fixed aliases; `quat` remains a compatibility shorthand for float.
- `color` is an alias of `vec4<float>` with RGBA fields; default is transparent black, alpha is explicit. All color functions are accessible directly under `te::math`; `te::math::colors` also groups those functions. This replaces the old `color` namespace. No extra storage or conversions are needed.
- For vector dimensions 2–4, the primary `x/y/z/w` fields share storage with `r/g/b/a` and `s/t/p/q` using anonymous structs in a union. This is a compiler extension rather than strictly portable ISO C++. Alternate aliases are runtime conveniences: use primary fields in constant expressions. GCC 14.2 Linux is the locally verified compiler; no Windows/MinGW or other compiler verification is claimed. Larger dimensions use `std::array`. Matrices use arrays of column vectors; they need no separate redundant union type. No experimental `vec_union` type or padding option is exposed. Use explicit `to_gpu_vec3`/`to_gpu_mat3` for the supplied padded FP32 GPU layouts; check the actual shader layout requirements.

## Casts

`v.cast<U>()`, `m.cast<U>()`, and `q.cast<U>()` convert scalar type without changing dimensions. `v.cast<U,M>()` can truncate or zero-extend a vector. `m.cast<U,C,R>()` preserves the overlapping upper-left block; new elements are zero except new diagonal entries, which are one. Same-scalar matrix shrinking is implicit (to allow `mat3<float> b = a.cast<float>()`); expansion and mixed-scalar conversions are explicit. Casts require representable values under C++ conversion rules. No hidden runtime type dispatch.

## Constants

- `zeros<T,N>`, `ones<T,N>` (default float, dimension 3).
- `zero_matrix<T,C,R>`, `one_matrix<T,C,R>`, `identity<T,N>` (default float, dimension 4).
- `identity_quaternion<T>` (default float).
- `up<T>`, `down<T>`, `left<T>`, `right<T>`, `forward<T>`, `backward<T>` (default float; +Y up, +X right, -Z forward). Directions with negative components require a signed or floating scalar.
- `black`, `white`, `red`, `green`, `blue`, `transparent` (RGBA float).

These are inline constexpr objects, not runtime factories or allocations.

## Operations and contracts

Standard vector, matrix and quaternion arithmetic, dot/cross, normalization, interpolation (`mix`, `slerp`), determinant, inverse, affine transforms, projections, geometry, masks, color conversion, and batch/SoA operations. All legal matrix/vector and rectangular/square matrix products use the column/row dimensions at compile time. Matrix `*` is mathematical multiplication; `matrix_comp_mult` is componentwise multiplication. Square floating matrix division follows inverse-based GLM semantics (`m / v = inverse(m) * v` and `v / m = v * inverse(m)`), requiring a suitable nonsingular matrix. Compound assignments reuse the same arithmetic kernels. Integer vector modulo, bitwise operations and shifts follow C++ preconditions; signed overflow, invalid shifts and integer division by zero are not defined by the library. Ordinary floating-point functions assume their documented mathematical domains; `try_normalize`, `try_inverse` and robust length are available for checked contracts. Angles are in radians unless explicitly stated; HSV/HSL hue in turns. `slerp` and `_unit` operations require unit rotation inputs where documented. No approximation or experimental alternative is newly introduced.

## Performance

The dimension-first implementation retains specialized small kernels: dimensions 2–4 have specialized/unrolled arithmetic where applicable, larger sizes use general-purpose column-contiguous multiplication and pivoted elimination. GLM is a reference in the test project, not a dependency; see the license notices below. Neither universal superiority over GLM nor error-free results for arbitrary inputs are guaranteed. Floating-point rounding, domain constraints, target architecture and compiler behavior matter. See the verification summary below.

### Named colors and projections

`colors::RED`, `colors::GOLD`, `colors::CORAL`, `colors::DARKORANGE` etc. are `inline constexpr color` objects. `colors::palette` contains 668 named RGBA values (511 distinct values including transparent black), based on CSS named colors and X11 rgb.txt. CSS names take precedence on collision. `colors::GREEN` is #008000, `colors::LIME` is #00FF00; legacy `green` remains the pure RGB primary. All named colors are sRGB-encoded, not linear-light values. `srgb_to_linear` converts to linear RGB; alpha is unchanged. See the color attribution notices below.

`PI<T>`, `TAU<T>`, `HALF_PI<T>`, `QUARTER_PI<T>`, `E<T>`, `PHI<T>`, `SQRT2<T>`, `SQRT3<T>`, `LN2<T>`, `LN10<T>`, `DEG_TO_RAD<T>`, `RAD_TO_DEG<T>`, `EPSILON<T>`, `INFINITY_VALUE<T>`, `QUIET_NAN<T>` and `unit_axis<T,N,I>` are compile-time constants.

`perspective_*`, `orthographic_*`, `frustum_*` support RH/LH and ZO/NO depth conventions. `perspective_reverse_{rh,lh}_zo`, `perspective_infinite_{rh,lh}_zo` and `perspective_infinite_reverse_{rh,lh}_zo` support reverse-Z and infinite far planes. They use column vectors and do not flip Y. `look_at_rh/lh` require a nondegenerate view direction and up vector. `rotation_matrix(angle,unit_axis)` requires a unit axis. `translation_matrix`, `scale_matrix`, `trs_matrix`, and `frustum_from_zo` remain available. Projection parameters must be finite and valid; near must be positive for perspective, far must exceed near for finite perspective. For reverse-Z configure the appropriate depth clear and compare operation separately.

## Dimension-based algorithms and inlining

The suffixes `f`, `d`, `ld`, `b`, `ub`, `s`, `us`, `i`, `ui`, `l`, `ul` correspond to float, double, long double, int8_t, uint8_t, int16_t, uint16_t, int32_t, uint32_t, int64_t and uint64_t. `l`/`ul` are fixed 64-bit types, not platform-dependent C++ long. There are 168 suffixed aliases: 33 vectors, 132 matrices (including explicit square spellings), and 3 quaternions.

Matrix multiplication, matrix-vector multiplication and transpose use shared size-based formulas, with general-purpose contiguous-column multiplication and optional generic tiled transpose for larger shapes. Floating-point determinant and inverse use dimension-based formulas and pivoted elimination. Checked inverse uses the same elimination loop for all floating-point types, with a wider working precision selected for numerical correctness. A shared SLERP trigonometric formula is used for floating-point types; precision guards are retained. The arithmetic contract includes unsigned narrow-type promotion to avoid signed-overflow UB. Floating-point operation order may differ from previous releases. No new approximation is introduced.

All constexpr functions are implicitly inline; hot arithmetic functions additionally request compiler-specific forced inlining. This is not a promise that every possible caller or standard-library transcendental is inlined. The audit compares single-operation and batch wrappers, with optional forced inlining on both sides. Static code size alone is not dynamic instruction count or runtime. See the verification summary below. Historical experimental helper functions in detail are not selected by the production operators.



## Verification summary

Header SHA-256: `48fd378e1dff56737da66910f56309fb0f5fb3ae4e9d92badcf6b51ae0b13337`. GCC 14.2 Linux, C++26 language mode, GLM 1.0.3 pure/forced inline. Catmull-Rom, bit_count and bitfield_extract audited across 30 profiles, 540 targeted cases; additional 540 bit_count cases for 8-, 16- and 64-bit types; 21 paired samples, n=256. Full current 6013-signature catalog at O3 AVX2, 15 pairs: 369 faster, 5419 comparable, 225 slower at 10% tolerance; 1130 faster, 3924 comparable, 959 slower at 1%. No numerical errors in this run. 41 regression programs passed at O3 AVX2; two new targeted regression programs passed all 30 profiles. Signed bitfield extraction intentionally preserves GLSL sign extension, unlike the compared native GLM implementation. No universal performance claim, no full-catalog 30-profile revalidation, and no GCC 16.2 Windows verification. Benchmarks and results distributed separately.

## Third-party color attribution

```text
Named RGB values: CSS named colors (CSS Color), plus X.Org rgb.txt as installed by Debian x11-common. CSS values take precedence. Source data identifiers and RGB triplets only.

Source Package: xorg
Debian/Ubuntu package authors: Branden Robinson, Fabio M. Di Nitto, Daniel
                               Stone and others

Copyright 2004-2005 Canonical Ltd.

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the "Software"),
to deal in the Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the
Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
SOFTWARE IN THE PUBLIC INTEREST, INC. BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.

Except as contained in this notice, the name of Canoncial Ltd. shall not be
used in advertising or otherwise to promote the sale, use or other dealings
in this Software without prior written authorization from Canonical Ltd.

-------------------------------------------------------------------------------
Copyright 1996-2002 Software in the Public Interest, Inc.

Permission is hereby granted, free of charge, to any person obtaining a
copy of this software and associated documentation files (the "Software"),
to deal in the Software without restriction, including without limitation
the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the
Software is furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
SOFTWARE IN THE PUBLIC INTEREST, INC. BE LIABLE FOR ANY CLAIM, DAMAGES OR
OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE,
ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
DEALINGS IN THE SOFTWARE.

Except as contained in this notice, the name of Software in the Public
Interest, Inc. shall not be used in advertising or otherwise to promote the
sale, use or other dealings in this Software without prior written
authorization from Software in the Public Interest, Inc.

--------------------------------------------------------------------------------
Copyright 1998-2007 Branden Robinson <branden@debian.org>.
Copyright 2000, 2003, 2004 Progeny Linux Systems, Inc.
Copyright 1996 Stephen Early
Copyright 1997 Mark Eichin
Copyright 2005 David Nusinow

This is free software; you may redistribute it and/or modify
it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2,
or (at your option) any later version.

This is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License with
the Debian operating system, in /usr/share/common-licenses/GPL;  if
not, write to the Free Software Foundation, Inc., 51 Franklin St,
Fifth Floor, Boston, MA 02110-1301, USA.

--------------------------------------------------------------------------------
© 2010-2011 Cyril Brulebois <kibi@debian.org>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```

## GLM reference license

```text
================================================================================
OpenGL Mathematics (GLM)
--------------------------------------------------------------------------------
GLM is licensed under The Happy Bunny License or MIT License

================================================================================
The Happy Bunny License (Modified MIT License)
--------------------------------------------------------------------------------
Copyright (c) 2005 - G-Truc Creation

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

Restrictions:
 By making use of the Software for military purposes, you choose to make a
 Bunny unhappy.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.

================================================================================
The MIT License
--------------------------------------------------------------------------------
Copyright (c) 2005 - G-Truc Creation

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
```
