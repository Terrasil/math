## Math

Math is a general-purpose header-only C++26 mathematics library for graphics, game development and numerical computations.

The implementation uses dimension-based algorithms and compiler autovectorization, with specialized operations for small vectors and matrices.

### Features

* Vectors and matrices with arbitrary dimensions of two or greater
* Specialized 2D, 3D and 4D arithmetic
* Floating-point and fixed-width integer types
* Quaternion arithmetic and interpolation
* Affine and rigid transformations
* View and projection matrices
* Geometric primitives and intersection tests
* Scalar and component-wise mathematical functions
* Color operations and color space conversions
* 256 named colors
* Bit operations and packed data formats
* Batch processing and structure of arrays views
* Padded GPU vector and matrix representations
* Compile-time constants and `constexpr` operations
* No dynamic allocations for fixed-size arithmetic
* No handwritten SIMD intrinsics or assembly
* No fast-math requirement
* No external runtime or library dependencies

### Basic Usage

Add the `include` directory to the compiler's include paths.

```cpp
#include <math/math.h>

using namespace te::math;

constexpr vec3f a{1, 2, 3};
constexpr vec3f b{4, 5, 6};

constexpr auto product = dot(a, b);
constexpr auto normal = cross(a, b);
const auto direction = normalize(a);
```

### Types

Vectors and matrices support generic dimensions and predefined type aliases.

```cpp
vec3f position{1, 2, 3};
vec3d precise_position{1, 2, 3};
vec3i grid_position{1, 2, 3};
mat4f transform{1.0f};
quatf rotation{};

vector<float, 8> values{};
matrix<double, 6, 4> rectangular{};
```

Type suffixes are `f`, `d`, `ld` for floating-point types and `b`, `ub`, `s`, `us`, `i`, `ui`, `l`, `ul` for signed and unsigned 8, 16, 32 and 64-bit integers. Quaternion types use floating-point scalars.

Matrices use column-major storage and are indexed as `m[column][row]`. A default matrix is zero initialized, while a single scalar initializes its diagonal. A default quaternion represents the identity rotation.

Vectors with two to four components expose spatial, color and texture coordinate aliases through compiler extensions. Use the primary `x`, `y`, `z`, `w` fields in constant expressions.

### Conversions

Scalar types and dimensions can be converted using `cast()`.

```cpp
vec3f position{1, 2, 3};
const auto precise = position.cast<double>();
const auto extended = position.cast<float, 4>();

mat4f transform{1.0f};
const auto upper = transform.cast<float, 3, 3>();
```

Vector expansion fills new components with zero. Matrix conversion preserves the overlapping upper-left block and initializes newly introduced diagonal entries to one.

### Matrices and Transformations

```cpp
const auto model = translation_matrix(vec3f{0, 0, -5})
                 * scale_matrix(vec3f{2, 2, 2});

const auto point = model * vec4f{1, 0, 0, 1};
const auto inverse_model = inverse(model);
```

Matrix multiplication uses column vectors. Component-wise matrix multiplication is available through `matrix_comp_mult()`.

### Quaternions

```cpp
const auto rotation = angle_axis(HALF_PI<float>, vec3f{0, 1, 0});
const auto direction = rotate_unit(rotation, vec3f{1, 0, 0});
const auto matrix = mat4_cast(rotation);
```

Quaternions store components in `w, x, y, z` order. Rotation axes and quaternions must be normalized for operations requiring unit inputs.

### Camera and Projections

```cpp
const auto view = look_at_rh(
    vec3f{0, 2, 5}, vec3f{0, 0, 0}, vec3f{0, 1, 0});

const auto projection = perspective_rh_zo(
    60.0f * DEG_TO_RAD<float>, 16.0f / 9.0f, 0.1f, 1000.0f);

const auto view_projection = projection * view;
```

Perspective, orthographic and frustum projections support right-handed and left-handed coordinates, with zero-to-one and negative-one-to-one depth conventions. Reverse Z and infinite perspective projections are also available. Angles are expressed in radians. Projection matrices do not apply a Y flip.

### Geometry

```cpp
aabb<float> bounds{{-1, -1, -1}, {1, 1, 1}};
ray<float> line{{0, 0, 5}, {0, 0, -1}};

const bool inside = bounds.contains(vec3f{0, 0, 0});
const auto hit = intersect(line, bounds);
```

### Colors and Packing

```cpp
constexpr color gold = colors::GOLD;
const auto linear = srgb_to_linear(gold);

const auto packed = pack_unorm4x8(gold);
const auto unpacked = unpack_unorm4x8(packed);
```

Named colors use sRGB values. Convert them to linear RGB when needed for lighting calculations. The library also provides normalized integer, integer and half-precision floating-point packing formats.

### Checked Operations

```cpp
const auto direction = try_normalize(vec3f{0, 0, 0});
const auto result = try_inverse(mat4f{});
```

Checked operations return `std::optional` to indicate failure. Unchecked operations require valid mathematical inputs and representable values. Integer arithmetic follows C++ rules.

### Intended Use

* Real-time rendering
* Camera and object transformations
* Skeletal animation
* Geometry and collision calculations
* Visibility and frustum testing
* Color processing
* GPU data preparation
* Numerical and parallel data processing

### License Notices

See [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md) for third-party attribution and license notices.
