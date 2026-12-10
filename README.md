## Math

Math is a general-purpose header-only C++26 library for vector, matrix, quaternion, geometry and color operations.

The implementation uses fixed-size types, constrained templates and compile-time specialization to enable efficient compiler optimization and automatic vectorization without explicit SIMD instructions.

### Features

* Generic `vec<T, N>`, `mat<T, C, R = C>` and `quat_t<T>` types
* Vector and matrix dimensions of any positive compile-time size; specialized fast paths for dimensions 1 through 4
* Floating-point and integer vector and matrix arithmetic
* Vector operations and component-wise functions
* Matrix multiplication, transposition, determinants and inverses
* Quaternion algebra, rotation and interpolation
* Affine transformations, view and projection matrices
* Geometric operations and intersection tests
* RGB, sRGB, HSV, HSL, XYZ, CIELab, Oklab and Oklch color conversions
* Color blending, packing and unpacking
* Batch operations and structure-of-arrays views
* Checked and robust numerical operations
* Compile-time evaluation where supported
* No external dependencies

### Basic Usage

Add the `include` directory to the compiler's include paths.

```cpp
#include <math/math.h>

namespace math = te::math;

constexpr math::vec3 a{1.0f, 2.0f, 3.0f};
constexpr math::vec3 b{4.0f, 5.0f, 6.0f};

constexpr auto dot = math::dot(a, b);
constexpr auto cross = math::cross(a, b);
auto direction = math::normalize(a);
```

### Vectors and Matrices

Types are parameterized by their scalar type and dimensions.

```cpp
math::vec<float, 3> position{1.0f, 2.0f, 3.0f};
math::mat<float, 4, 4> transform(1.0f);

auto result = transform * math::vec4{position, 1.0f};
```

Dimensions 1 through 4 retain their specialized named-member vector layouts and compile-time expanded operations. Larger vectors use contiguous `std::array<T, N>` storage; larger matrices use column-major storage and generic loops. Determinants above size 4 use elimination with partial pivoting, and unchecked inverses use Gauss-Jordan elimination with partial pivoting. Checked inverses retain the scaled-pivot algorithm and residual validation. Larger fixed sizes use stack/value storage; they are not intended as a replacement for dynamic, blocked BLAS on very large matrices. Quaternion, color and dimension-specific geometry APIs keep their natural dimensions.

Matrices use column-major storage. The first dimension specifies the number of columns and the second specifies the number of rows. Default construction produces a zero matrix; scalar construction initializes the diagonal.

### Quaternions

```cpp
auto rotation = math::angle_axis_unit(
    std::numbers::pi_v<float> / 2.0f,
    math::vec3{0.0f, 1.0f, 0.0f}
);

auto direction = math::rotate_unit(rotation, math::vec3{1.0f, 0.0f, 0.0f});
```

Functions with a `_unit` suffix require normalized inputs where applicable. Angles are expressed in radians.

### Colors

```cpp
math::vec3 srgb{0.8f, 0.4f, 0.2f};

auto linear = math::color::srgb_to_linear(srgb);
auto hsv = math::color::rgb_to_hsv(srgb);
auto oklab = math::color::linear_to_oklab(linear);
auto rgba = math::color::decode_srgba8(0xff3366ccu);
```

HSV and HSL hue values are expressed in turns. Color transfer functions distinguish linear-light values from encoded sRGB values. Packed RGBA8 values store red in the least significant byte.

### Batch Operations

Batch operations accept dynamic spans as well as fixed-extent spans. Fixed extents allow the compiler to determine the element count and check size compatibility during compilation. A size mismatch returns `false` without writing output.

```cpp
const std::array<math::vec4, 4> a{};
const std::array<math::vec4, 4> b{};
std::array<math::vec4, 4> result{};

math::zip_batch(std::span{a}, std::span{b}, std::span{result},
                [](auto x, auto y) { return x + y; });
```

Input and output spans must be disjoint or exactly overlap for in-place operations. Partial overlap is not supported. Use dynamic spans for runtime-sized input.

### Numerical Operations

Standard operations are intended for inputs satisfying their mathematical and numerical preconditions. Checked and robust variants are available when additional validation or support for extreme values is needed.

```cpp
auto direction = math::try_normalize(math::vec3{1.0f, 2.0f, 3.0f});
auto inverse = math::try_inverse(math::mat4(1.0f));
```

Checked operations return an empty `std::optional` when a valid result cannot be established. Approximate and experimental algorithms are exposed separately from ordinary operators.

### Memory Layout

Three-component vectors use compact storage by default. For applications requiring a fourth reserved storage lane, define `TE_MATH_VEC3_PADDING` as `1` before including the header.

```cpp
#define TE_MATH_VEC3_PADDING 1
#include <math/math.h>
```

The configuration must be consistent across all translation units and binary boundaries. Use explicit GPU serialization functions when a specific shader memory layout is required.

### Intended Use

* Real-time graphics
* Game development
* Animation and transformations
* Geometry and collision queries
* Color processing
* CPU-side rendering preparation

### Direct Component Aliases (GCC)

By default, the portable component accessors remain enabled. To use direct GLM-style union fields, set `TE_MATH_UNION_ALIASES=1` consistently across every translation unit, for example with `target_compile_definitions(your_target PRIVATE TE_MATH_UNION_ALIASES=1)`.

```cpp
#define TE_MATH_UNION_ALIASES 1
#include <math/math.h>

te::math::vec4 v{1.0f, 2.0f, 3.0f, 4.0f};
v.r = 0.5f;
float red = v.x;
float alpha = v.a;
```

This mode uses the GCC union-punning extension, not portable ISO C++. It replaces the accessor methods with direct fields, preserves the storage layout on tested targets, and does not allocate extra storage. Use canonical `x/y/z/w` members for constant evaluation. Do not access an inactive union member through a pointer or reference. For strictly conforming C++ use the default mode, which retains `r()`, `g()`, `b()`, `a()` and texture-coordinate accessors. See https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html (`-fstrict-aliasing`).

The 4x4 float matrix product explicitly assembles independent row components to help the compiler inline and vectorize the calculation, preserving the original left-to-right accumulation order. Other scalar types retain column-wise accumulation. The matrix-vector product is unchanged.

Vector `operator+=` updates components directly using the same scalar arithmetic rules as `operator+`. The direct union alias mode is experimental: GCC 14.2 benchmarks exposed substantial regressions in vector normalization and quaternion rotation. Leave it disabled when prioritizing throughput. The default accessor mode is inline/constexpr and does not inherently introduce function-call overhead in optimized builds.

### Implementation notes

The two-component FP32 clamp uses composed min/max for ordered bounds. The unchecked 3x3 inverse computes cofactors using direct scalar access and a row expansion of the determinant, without copying the input matrix. The mathematical formula is equivalent to the previous implementation, but floating-point rounding may differ. Use `try_inverse` for checked inversion; its implementation and contract are unchanged.

### Small-matrix code generation

The binary64 4x4 inverse uses a dedicated result path without returning a pair containing the intermediate adjugate. The binary32 inverse retains its previous implementation; determinant-only evaluation does not construct an adjugate. No approximation or change to the checked inverse is introduced.
