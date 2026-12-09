#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstring>
#include <limits>
#include <optional>
#include <numbers>
#include <cstdint>
#include <utility>
#include <span>
#include <type_traits>

#ifndef TE_MATH_VEC3_PADDING
#define TE_MATH_VEC3_PADDING 0
#endif
#if TE_MATH_VEC3_PADDING != 0 && TE_MATH_VEC3_PADDING != 1
#error TE_MATH_VEC3_PADDING must be 0 or 1
#endif
namespace te::math {
    inline constexpr bool vec3_padded = TE_MATH_VEC3_PADDING != 0;
    // Scalar operations use normal C++ arithmetic rules, including signed overflow
    // and division preconditions. Floating point assumes no finite-math-only flags.
    template <class T>
    concept scalar = std::is_arithmetic_v<T> && !std::same_as<T, bool>;
    // A real initialized fourth storage lane with no public scalar access. Keeping
    // the outer members at one access level preserves standard-layout guarantees.
    namespace detail {
        template <scalar T> class reserved_storage {
            [[maybe_unused]] T value_{};
        };
        // Narrow unsigned integers otherwise promote to signed int on common targets.
        // Force unsigned arithmetic so modulo-2^width semantics do not invoke UB.
        template <scalar T> constexpr auto arithmetic_operand(T x) noexcept {
            if constexpr (std::unsigned_integral<T> && sizeof(T) < sizeof(unsigned int))
                return static_cast<unsigned int>(x);
            else
                return x;
        }
    } // namespace detail
    template <std::size_t N>
    concept small_dimension = (N >= 1 && N <= 4);
    template <scalar T, std::size_t N>
        requires small_dimension<N>
    struct vec;
    template <scalar T> struct vec<T, 1> {
        T x{};
        constexpr vec() noexcept = default;
        constexpr explicit vec(T value) noexcept : x(value) {}
        constexpr explicit vec(std::array<T, 1> v) noexcept : x(v[0]) {}
        template <scalar U, std::size_t M>
        constexpr explicit vec(const vec<U, M>& v) noexcept : x(static_cast<T>(v[0])) {}
        constexpr T& operator[](std::size_t i) noexcept {
            assert(i == 0);
            return x;
        }
        constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i == 0);
            return x;
        }
        constexpr T& r() noexcept {
            return x;
        }
        constexpr const T& r() const noexcept {
            return x;
        }
        constexpr T& s() noexcept {
            return x;
        }
        constexpr const T& s() const noexcept {
            return x;
        }
    };
    template <scalar T> struct vec<T, 2> {
        T x{}, y{};
        constexpr vec() noexcept = default;
        constexpr explicit vec(T s) noexcept : x(s), y(s) {}
        constexpr vec(T x_, T y_) noexcept : x(x_), y(y_) {}
        template <scalar U>
        constexpr explicit vec(const vec<U, 2>& v) noexcept : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}
        template <scalar U, std::size_t M>
            requires(M > 2 && M <= 4)
        constexpr explicit vec(const vec<U, M>& v) noexcept : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}
        constexpr T& operator[](std::size_t i) noexcept {
            assert(i < 2);
            return i == 0 ? x : y;
        }
        constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < 2);
            return i == 0 ? x : y;
        }
        constexpr T& r() noexcept {
            return x;
        }
        constexpr const T& r() const noexcept {
            return x;
        }
        constexpr T& g() noexcept {
            return y;
        }
        constexpr const T& g() const noexcept {
            return y;
        }
        constexpr T& s() noexcept {
            return x;
        }
        constexpr const T& s() const noexcept {
            return x;
        }
        constexpr T& t() noexcept {
            return y;
        }
        constexpr const T& t() const noexcept {
            return y;
        }
        constexpr explicit vec(std::array<T, 2> v) noexcept : x(v[0]), y(v[1]) {}
    };
    template <scalar T> struct alignas(vec3_padded ? 4 * sizeof(T) : alignof(T)) vec<T, 3> {
        T x{}, y{}, z{};
#if TE_MATH_VEC3_PADDING
        [[maybe_unused]] detail::reserved_storage<T> reserved_lane{};
#endif
        constexpr vec() noexcept = default;
        constexpr explicit vec(T s) noexcept : x(s), y(s), z(s) {}
        constexpr vec(T x_, T y_, T z_) noexcept : x(x_), y(y_), z(z_) {}
        constexpr vec(vec<T, 2> v, T z_) noexcept : x(v.x), y(v.y), z(z_) {}
        template <scalar U>
        constexpr explicit vec(const vec<U, 3>& v) noexcept
            : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z)) {}
        template <scalar U, std::size_t M>
            requires(M > 3 && M <= 4)
        constexpr explicit vec(const vec<U, M>& v) noexcept
            : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z)) {}
        constexpr T& operator[](std::size_t i) noexcept {
            assert(i < 3);
            return i == 0 ? x : i == 1 ? y : z;
        }
        constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < 3);
            return i == 0 ? x : i == 1 ? y : z;
        }
        constexpr T& r() noexcept {
            return x;
        }
        constexpr const T& r() const noexcept {
            return x;
        }
        constexpr T& g() noexcept {
            return y;
        }
        constexpr const T& g() const noexcept {
            return y;
        }
        constexpr T& b() noexcept {
            return z;
        }
        constexpr const T& b() const noexcept {
            return z;
        }
        constexpr T& s() noexcept {
            return x;
        }
        constexpr const T& s() const noexcept {
            return x;
        }
        constexpr T& t() noexcept {
            return y;
        }
        constexpr const T& t() const noexcept {
            return y;
        }
        constexpr T& p() noexcept {
            return z;
        }
        constexpr const T& p() const noexcept {
            return z;
        }
        constexpr explicit vec(std::array<T, 3> v) noexcept : x(v[0]), y(v[1]), z(v[2]) {}
    };
    template <scalar T> struct vec<T, 4> {
        T x{}, y{}, z{}, w{};
        constexpr vec() noexcept = default;
        constexpr explicit vec(T s) noexcept : x(s), y(s), z(s), w(s) {}
        constexpr vec(T x_, T y_, T z_, T w_) noexcept : x(x_), y(y_), z(z_), w(w_) {}
        constexpr vec(vec<T, 3> v, T w_) noexcept : x(v.x), y(v.y), z(v.z), w(w_) {}
        constexpr vec(vec<T, 2> a, vec<T, 2> b) noexcept : x(a.x), y(a.y), z(b.x), w(b.y) {}
        template <scalar U>
        constexpr explicit vec(const vec<U, 4>& v) noexcept
            : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z)), w(static_cast<T>(v.w)) {}
        constexpr T& operator[](std::size_t i) noexcept {
            assert(i < 4);
            return i == 0 ? x : i == 1 ? y : i == 2 ? z : w;
        }
        constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < 4);
            return i == 0 ? x : i == 1 ? y : i == 2 ? z : w;
        }
        constexpr T& r() noexcept {
            return x;
        }
        constexpr const T& r() const noexcept {
            return x;
        }
        constexpr T& g() noexcept {
            return y;
        }
        constexpr const T& g() const noexcept {
            return y;
        }
        constexpr T& b() noexcept {
            return z;
        }
        constexpr const T& b() const noexcept {
            return z;
        }
        constexpr T& a() noexcept {
            return w;
        }
        constexpr const T& a() const noexcept {
            return w;
        }
        constexpr T& s() noexcept {
            return x;
        }
        constexpr const T& s() const noexcept {
            return x;
        }
        constexpr T& t() noexcept {
            return y;
        }
        constexpr const T& t() const noexcept {
            return y;
        }
        constexpr T& p() noexcept {
            return z;
        }
        constexpr const T& p() const noexcept {
            return z;
        }
        constexpr T& q() noexcept {
            return w;
        }
        constexpr const T& q() const noexcept {
            return w;
        }
        constexpr explicit vec(std::array<T, 4> v) noexcept : x(v[0]), y(v[1]), z(v[2]), w(v[3]) {}
    };
    using vec1 = vec<float, 1>;
    using dvec1 = vec<double, 1>;
    using ivec1 = vec<int, 1>;
    using uvec1 = vec<unsigned, 1>;
    using vec2 = vec<float, 2>;
    using vec3 = vec<float, 3>;
    using vec4 = vec<float, 4>;
    using dvec2 = vec<double, 2>;
    using dvec3 = vec<double, 3>;
    using dvec4 = vec<double, 4>;
    using ivec2 = vec<int, 2>;
    using ivec3 = vec<int, 3>;
    using ivec4 = vec<int, 4>;
    using uvec2 = vec<unsigned, 2>;
    using uvec3 = vec<unsigned, 3>;
    using uvec4 = vec<unsigned, 4>;
    template <scalar T, std::size_t N, class F> constexpr vec<T, N> generate(F f) {
        if constexpr (N == 1)
            return vec<T, 1>(T(f(0)));
        else if constexpr (N == 2)
            return {T(f(0)), T(f(1))};
        else if constexpr (N == 3)
            return {T(f(0)), T(f(1)), T(f(2))};
        else if constexpr (N == 4)
            return {T(f(0)), T(f(1)), T(f(2)), T(f(3))};
        else {
            vec<T, N> r{};
            for (std::size_t i = 0; i < N; ++i)
                r[i] = T(f(i));
            return r;
        }
    }
#define TE_MATH_VEC_OP(op)                                                                                             \
    template <scalar T, std::size_t N> constexpr vec<T, N> operator op(const vec<T, N>& a, const vec<T, N>& b) {       \
        return generate<T, N>(                                                                                         \
            [&](auto i) { return detail::arithmetic_operand(a[i]) op detail::arithmetic_operand(b[i]); });             \
    }                                                                                                                  \
    template <scalar T, std::size_t N>                                                                                 \
    constexpr vec<T, N> operator op(const vec<T, N>& a, std::type_identity_t<T> b) {                                   \
        return generate<T, N>(                                                                                         \
            [&](auto i) { return detail::arithmetic_operand(a[i]) op detail::arithmetic_operand(b); });                \
    }                                                                                                                  \
    template <scalar T, std::size_t N>                                                                                 \
    constexpr vec<T, N> operator op(std::type_identity_t<T> a, const vec<T, N>& b) {                                   \
        return generate<T, N>(                                                                                         \
            [&](auto i) { return detail::arithmetic_operand(a) op detail::arithmetic_operand(b[i]); });                \
    }
    TE_MATH_VEC_OP(+)
    TE_MATH_VEC_OP(-) TE_MATH_VEC_OP(*)
#undef TE_MATH_VEC_OP
    template <scalar T, std::size_t N> constexpr vec<T, N> operator/(const vec<T, N>& a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return a[i] / b[i]; });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> operator/(const vec<T, N>& a, std::type_identity_t<T> b) {
        return generate<T, N>([&](auto i) { return a[i] / b; });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> operator/(std::type_identity_t<T> a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return a / b[i]; });
    }

        template <scalar T, std::size_t N>
        constexpr vec<T, N> operator-(vec<T, N> a) {
        return generate<T, N>([&](auto i) { return -a[i]; });
    }
    template <scalar T, std::size_t N> constexpr bool operator==(vec<T, N> a, vec<T, N> b) {
        for (std::size_t i = 0; i < N; ++i)
            if (a[i] != b[i])
                return false;
        return true;
    }
    template <scalar T, std::size_t N> constexpr T dot(vec<T, N> a, vec<T, N> b) {
        auto v = a * b;
        if constexpr (N == 2)
            return v.x + v.y;
        else if constexpr (N == 3)
            return (v.x + v.y) + v.z;
        else if constexpr (N == 4)
            return (v.x + v.y) + (v.z + v.w);
        else {
            T r = v[0];
            for (std::size_t i = 1; i < N; ++i)
                r += v[i];
            return r;
        }
    }
    template <scalar T> constexpr vec<T, 3> cross(vec<T, 3> a, vec<T, 3> b) {
        auto diff = [](T x, T y, T z, T w) {
            return T(detail::arithmetic_operand(x) * detail::arithmetic_operand(y) -
                     detail::arithmetic_operand(z) * detail::arithmetic_operand(w));
        };
        return {diff(a.y, b.z, a.z, b.y), diff(a.z, b.x, a.x, b.z), diff(a.x, b.y, a.y, b.x)};
    }
    template <std::floating_point T, std::size_t N> constexpr bool finite(vec<T, N> a) {
        for (std::size_t i = 0; i < N; ++i)
            if (!std::isfinite(a[i]))
                return false;
        return true;
    }
    template <std::floating_point T, std::size_t N> constexpr T length_squared(vec<T, N> a) {
        return dot(a, a);
    }
    // A binary64 accumulator represents every square of a finite binary32 exactly,
    // including subnormals. Up to four terms cannot overflow/underflow binary64.
    namespace detail {
        template <std::size_t N> constexpr double norm2_wide(const vec<float, N>& a) {
            const double x = a.x;
            if constexpr (N == 1)
                return x * x;
            else {
                const double y = a.y;
                if constexpr (N == 2)
                    return x * x + y * y;
                else {
                    const double z = a.z;
                    if constexpr (N == 3)
                        return (x * x + y * y) + z * z;
                    else {
                        const double w = a.w;
                        return (x * x + y * y) + (z * z + w * w);
                    }
                }
            }
        }
    } // namespace detail
    // Fast path: squared length must be finite, normal and positive (N>1).
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> normalize_unchecked(vec<T, N> a) {
        if constexpr (N == 1)
            return vec<T, 1>(std::copysign(T(1), a.x));
        else if constexpr (N == 3) {
            T inv = T(1) / std::sqrt((a.x * a.x + a.y * a.y) + a.z * a.z);
            return {a.x * inv, a.y * inv, a.z * inv};
        } else
            return a * (T(1) / std::sqrt(dot(a, a)));
    }
    // Robust finite nonzero input, including subnormal and huge vectors.
    template <std::floating_point T, std::size_t N> constexpr std::optional<vec<T, N>> try_normalize(vec<T, N> a) {
        if constexpr (N == 1) {
            if (!std::isfinite(a.x) || a.x == 0)
                return {};
            return normalize_unchecked(a);
        } else if constexpr (std::same_as<T, float> && std::numeric_limits<float>::is_iec559 &&
                             std::numeric_limits<double>::digits >= 2 * std::numeric_limits<float>::digits &&
                             std::numeric_limits<double>::min_exponent <
                                 2 * (std::numeric_limits<float>::min_exponent - std::numeric_limits<float>::digits) &&
                             std::numeric_limits<double>::max_exponent >
                                 2 * std::numeric_limits<float>::max_exponent + 2) {
            double d = detail::norm2_wide(a);
            if (!(d > 0 && d <= std::numeric_limits<double>::max()))
                return {};
            const double inv = 1.0 / std::sqrt(d);
            return generate<T, N>([&](auto i) { return double(a[i]) * inv; });
        } else {
            T d = dot(a, a);
            if (d >= std::numeric_limits<T>::min() && d <= std::numeric_limits<T>::max())
                return a * (T(1) / std::sqrt(d));
            T m = 0;
            for (std::size_t i = 0; i < N; ++i) {
                if (!std::isfinite(a[i]))
                    return {};
                m = std::max(m, std::abs(a[i]));
            }
            if (m == 0)
                return {};
            return normalize_unchecked(a / m);
        }
    }
    template <std::floating_point T, std::size_t N> constexpr T length_unchecked(vec<T, N> a) {
        if constexpr (N == 1)
            return std::abs(a.x);
        else
            return std::sqrt(dot(a, a));
    }
    template <std::floating_point T, std::size_t N> constexpr T length_robust(vec<T, N> a) {
        if constexpr (N == 1)
            return std::abs(a.x);
        else if constexpr (std::same_as<T, float> && std::numeric_limits<float>::is_iec559 &&
                           std::numeric_limits<double>::digits >= 2 * std::numeric_limits<float>::digits &&
                           std::numeric_limits<double>::min_exponent <
                               2 * (std::numeric_limits<float>::min_exponent - std::numeric_limits<float>::digits) &&
                           std::numeric_limits<double>::max_exponent >
                               2 * std::numeric_limits<float>::max_exponent + 2) {
            const double d = detail::norm2_wide(a);
            if (std::isnan(d)) {
                for (std::size_t i = 0; i < N; ++i)
                    if (std::isinf(a[i]))
                        return std::numeric_limits<T>::infinity();
                return std::numeric_limits<T>::quiet_NaN();
            }
            return T(std::sqrt(d));
        } else {
            T d = dot(a, a);
            if (d >= std::numeric_limits<T>::min() && d <= std::numeric_limits<T>::max())
                return std::sqrt(d);
            T m = 0;
            bool nan = false;
            for (std::size_t i = 0; i < N; ++i) {
                if (std::isinf(a[i]))
                    return std::numeric_limits<T>::infinity();
                if (std::isnan(a[i]))
                    nan = true;
                else
                    m = std::max(m, std::abs(a[i]));
            }
            if (nan)
                return std::numeric_limits<T>::quiet_NaN();
            if (m == 0)
                return 0;
            return m * length_unchecked(a / m);
        }
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> normalize(vec<T, N> a) {
        return normalize_unchecked(a);
    }
    template <std::floating_point T, std::size_t N> constexpr T length(vec<T, N> a) {
        return length_unchecked(a);
    }
    template <std::floating_point T, std::size_t N> constexpr T distance_robust(vec<T, N> a, vec<T, N> b) {
        if constexpr (std::same_as<T, float> &&
                      std::numeric_limits<double>::max_exponent > 2 * std::numeric_limits<float>::max_exponent + 4 &&
                      std::numeric_limits<double>::min_exponent <
                          2 * (std::numeric_limits<float>::min_exponent - std::numeric_limits<float>::digits)) {
            auto d = generate<double, N>([&](auto i) { return double(a[i]) - double(b[i]); });
            return T(length_robust(d));
        } else
            return length_robust(a - b);
    }
    template <std::floating_point T, std::size_t N> constexpr T distance(vec<T, N> a, vec<T, N> b) {
        return length(a - b);
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> reflect(vec<T, N> a, vec<T, N> n) {
        return a - (T(2) * dot(n, a)) * n;
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> mix(const vec<T, N>& a, const vec<T, N>& b, T t) {
        T u = T(1) - t;
        if constexpr (N == 2)
            return {a.x * u + b.x * t, a.y * u + b.y * t};
        else if constexpr (N == 3)
            return {a.x * u + b.x * t, a.y * u + b.y * t, a.z * u + b.z * t};
        else if constexpr (N == 4)
            return {a.x * u + b.x * t, a.y * u + b.y * t, a.z * u + b.z * t, a.w * u + b.w * t};
        else
            return generate<T, N>([&](auto i) { return a[i] * u + b[i] * t; });
    }
    // Column-major: C columns, R rows. Default construction is zero, not identity.
    template <scalar T, std::size_t C, std::size_t R = C>
        requires(small_dimension<C> && small_dimension<R>)
    struct mat {
        std::array<vec<T, R>, C> col{};
        constexpr mat() noexcept = default;
        constexpr explicit mat(T diagonal) noexcept {
            for (std::size_t i = 0; i < std::min(C, R); ++i)
                col[i][i] = diagonal;
        }
        constexpr mat(std::array<vec<T, R>, C> columns) noexcept : col(columns) {}
        template <class... V>
            requires(sizeof...(V) == C && (std::same_as<std::remove_cvref_t<V>, vec<T, R>> && ...))
        constexpr mat(V&&... v) noexcept : col{std::forward<V>(v)...} {}
        constexpr auto& operator[](std::size_t i) {
            return col[i];
        }
        constexpr const auto& operator[](std::size_t i) const {
            return col[i];
        }
        static constexpr mat identity()
            requires(C == R)
        {
            mat a{};
            for (std::size_t i = 0; i < C; ++i)
                a[i][i] = 1;
            return a;
        }
    };
    using mat1 = mat<float, 1>;
    using dmat1 = mat<double, 1>;
    using mat2 = mat<float, 2>;
    using mat3 = mat<float, 3>;
    using mat4 = mat<float, 4>;
    using mat4x3 = mat<float, 4, 3>;
    using dmat2 = mat<double, 2>;
    using dmat3 = mat<double, 3>;
    using dmat4 = mat<double, 4>;
    template <scalar T, std::size_t C, std::size_t R>
    constexpr vec<T, R> operator*(const mat<T, C, R>& a, const vec<T, C>& b) {
        if constexpr (C == 4 && R == 4 && std::same_as<T, float>) {
            const auto r = (a[0] * b.x + a[1] * b.y) + (a[2] * b.z + a[3] * b.w);
            if consteval {
                return r;
            } else {
                // Keep the result as a single object copy for compiler SLP.
                vec<T, 4> out;
                std::memcpy(&out, &r, sizeof(out));
                return out;
            }
        } else if constexpr (C == 4 && R == 4 && std::floating_point<T>) {
            auto calc = [&](auto field) {
                return ((a[0].*field) * b.x + (a[1].*field) * b.y) + ((a[2].*field) * b.z + (a[3].*field) * b.w);
            };
            return {calc(&vec<T, 4>::x), calc(&vec<T, 4>::y), calc(&vec<T, 4>::z), calc(&vec<T, 4>::w)};
        } else if constexpr (C == 1)
            return a[0] * b[0];
        else {
            auto r = a[0] * b[0] + a[1] * b[1];
            if constexpr (C == 3)
                return r + a[2] * b[2];
            else if constexpr (C == 4)
                return r + (a[2] * b[2] + a[3] * b[3]);
            else {
                for (std::size_t i = 2; i < C; ++i)
                    r = r + a[i] * b[i];
                return r;
            }
        }
    }
    template <scalar T, std::size_t K, std::size_t R, std::size_t C>
    constexpr mat<T, C, R> operator*(const mat<T, K, R>& a, const mat<T, C, K>& b) {
        auto column = [&](const vec<T, K>& v) {
            if constexpr (K == 1)
                return a[0] * v[0];
            else {
                auto q = a[0] * v[0] + a[1] * v[1];
                if constexpr (K == 4)
                    return q + (a[2] * v[2] + a[3] * v[3]);
                else if constexpr (K == 3)
                    return q + a[2] * v[2];
                else {
                    for (std::size_t i = 2; i < K; ++i)
                        q = q + a[i] * v[i];
                    return q;
                }
            }
        };
        if constexpr (C == 2)
            return {{column(b[0]), column(b[1])}};
        else if constexpr (C == 3)
            return {{column(b[0]), column(b[1]), column(b[2])}};
        else if constexpr (C == 4)
            return {{column(b[0]), column(b[1]), column(b[2]), column(b[3])}};
        else {
            mat<T, C, R> out{};
            for (std::size_t i = 0; i < C; ++i)
                out[i] = column(b[i]);
            return out;
        }
    }
    template <scalar T> constexpr mat<T, 4> operator*(const mat<T, 4>& a, const mat<T, 4>& b) {
        using V = vec<T, 4>;
        if constexpr (std::same_as<T, float>) {
            const auto column = [&](const V& v) {
                const auto component = [&](auto field) {
                    return (((a[0].*field) * v.x + (a[1].*field) * v.y) + (a[2].*field) * v.z) + (a[3].*field) * v.w;
                };
                return V{component(&V::x), component(&V::y), component(&V::z), component(&V::w)};
            };
            return {column(b[0]), column(b[1]), column(b[2]), column(b[3])};
        } else {
            const auto column = [&](const V& v) { return ((a[0] * v.x + a[1] * v.y) + a[2] * v.z) + a[3] * v.w; };
            return {column(b[0]), column(b[1]), column(b[2]), column(b[3])};
        }
    }
    template <scalar T, std::size_t C, std::size_t R> constexpr mat<T, R, C> transpose(const mat<T, C, R>& a) {
        mat<T, R, C> r{};
        for (std::size_t i = 0; i < C; ++i)
            for (std::size_t j = 0; j < R; ++j)
                r[j][i] = a[i][j];
        return r;
    }
#define TE_MATH_MAT_OP(op)                                                                                             \
    template <scalar T, std::size_t C, std::size_t R>                                                                  \
    constexpr mat<T, C, R> operator op(mat<T, C, R> a, mat<T, C, R> b) {                                               \
        for (std::size_t i = 0; i < C; ++i)                                                                            \
            a[i] = a[i] op b[i];                                                                                       \
        return a;                                                                                                      \
    }
    TE_MATH_MAT_OP(+)
    TE_MATH_MAT_OP(-)
#undef TE_MATH_MAT_OP
        template <scalar T, std::size_t C, std::size_t R>
        constexpr mat<T, C, R> operator*(mat<T, C, R> a, std::type_identity_t<T> s) {
        for (auto& c : a.col)
            c = c * s;
        return a;
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr mat<T, C, R> operator/(mat<T, C, R> a, std::type_identity_t<T> s) {
        for (auto& c : a.col)
            c = c / s;
        return a;
    }
    // Checked inverse using scaled partial pivoting in wider precision. Not a fast-path replacement.
    template <std::floating_point T, std::size_t N> constexpr std::optional<mat<T, N>> try_inverse(const mat<T, N>& a) {
        using W = std::conditional_t<std::same_as<T, float>, double, long double>;
        W b[N][2 * N]{}, scale[N]{};
        for (std::size_t i = 0; i < N; ++i) {
            for (std::size_t j = 0; j < N; ++j) {
                if (!std::isfinite(a[j][i]))
                    return {};
                b[i][j] = a[j][i];
                scale[i] = std::max(scale[i], std::abs(b[i][j]));
            }
            if (scale[i] == 0)
                return {};
            b[i][N + i] = 1;
        }
        for (std::size_t k = 0; k < N; ++k) {
            std::size_t p = k;
            for (std::size_t i = k + 1; i < N; ++i)
                if (std::abs(b[i][k]) / scale[i] > std::abs(b[p][k]) / scale[p])
                    p = i;
            if (std::abs(b[p][k]) / scale[p] <= W(8 * N) * std::numeric_limits<W>::epsilon())
                return {};
            if (p != k) {
                for (std::size_t j = 0; j < 2 * N; ++j)
                    std::swap(b[p][j], b[k][j]);
                std::swap(scale[p], scale[k]);
            }
            W d = b[k][k];
            for (auto& x : b[k])
                x /= d;
            for (std::size_t i = 0; i < N; ++i)
                if (i != k) {
                    W f = b[i][k];
                    for (std::size_t j = 0; j < 2 * N; ++j)
                        b[i][j] -= f * b[k][j];
                }
        }
        mat<T, N> r{};
        for (std::size_t i = 0; i < N; ++i)
            for (std::size_t j = 0; j < N; ++j) {
                W x = b[i][N + j];
                if (!std::isfinite(x) || std::abs(x) > std::numeric_limits<T>::max())
                    return {};
                r[j][i] = T(x);
            } // Conservatively reject inaccurate rounded inverses.
        for (std::size_t i = 0; i < N; ++i)
            for (std::size_t j = 0; j < N; ++j) {
                W z = 0, y = 0;
                for (std::size_t k = 0; k < N; ++k) {
                    z += W(a[k][i]) * W(r[j][k]);
                    y += W(r[k][i]) * W(a[j][k]);
                }
                W target = i == j ? W(1) : W(0);
                W tol = W(32 * N) * std::numeric_limits<T>::epsilon();
                if (!std::isfinite(z) || !std::isfinite(y) || std::abs(z - target) > tol || std::abs(y - target) > tol)
                    return {};
            }
        return r;
    }
    template <std::floating_point T> struct quat_t {
        T w{1}, x{}, y{}, z{};
        constexpr vec<T, 3> xyz() const {
            return {x, y, z};
        }
    };
    using quat = quat_t<float>;
    using dquat = quat_t<double>;
    template <std::floating_point T> constexpr quat_t<T> operator*(quat_t<T> a, quat_t<T> b) {
        return {a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z, a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
                a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z, a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x};
    }
    template <std::floating_point T> constexpr quat_t<T> conjugate(quat_t<T> a) {
        return {a.w, -a.x, -a.y, -a.z};
    }
    template <std::floating_point T> constexpr vec<T, 3> rotate_unit(quat_t<T> q, vec<T, 3> v) {
        if constexpr (!vec3_padded) {
            auto u = q.xyz();
            auto uv = cross(u, v);
            return v + (uv * q.w + cross(u, uv)) * T(2);
        } else {
            T ux = q.y * v.z - q.z * v.y, uy = q.z * v.x - q.x * v.z, uz = q.x * v.y - q.y * v.x;
            return {v.x + T(2) * (ux * q.w + (q.y * uz - q.z * uy)), v.y + T(2) * (uy * q.w + (q.z * ux - q.x * uz)),
                    v.z + T(2) * (uz * q.w + (q.x * uy - q.y * ux))};
        }
    }
    template <std::floating_point T> constexpr std::optional<quat_t<T>> try_normalize(quat_t<T> q) {
        auto v = try_normalize(vec<T, 4>{q.w, q.x, q.y, q.z});
        if (!v)
            return {};
        return quat_t<T>{v->x, v->y, v->z, v->w};
    }
    namespace detail {
        // FP32 products are exactly representable in FP64. Use the wider sum only
        // near the sign boundary; this protects shortest-arc selection at normal ranges.
        template <std::floating_point T> constexpr T rotation_dot(quat_t<T> a, quat_t<T> b) {
            T d = dot(vec<T, 4>{a.w, a.x, a.y, a.z}, vec<T, 4>{b.w, b.x, b.y, b.z});
            if constexpr (std::same_as<T, float>) {
                if (std::abs(d) < T(8) * std::numeric_limits<T>::epsilon())
                    d = T((double(a.w) * b.w + double(a.x) * b.x) + (double(a.y) * b.y + double(a.z) * b.z));
            }
            return d;
        }
    } // namespace detail
    // Shortest arc, unit inputs, interpolation parameter in [0,1].
    template <std::floating_point T> constexpr quat_t<T> slerp_unit(quat_t<T> a, quat_t<T> b, T t) {
        vec<T, 4> x{a.w, a.x, a.y, a.z}, y{b.w, b.x, b.y, b.z};
        T d = detail::rotation_dot(a, b);
        if (d < 0) {
            d = -d;
            y = -y;
        }
        d = std::clamp(d, T(0), T(1));
        vec<T, 4> v{};
        if (t == 0)
            v = x;
        else if (t == 1)
            v = y;
        else if (d >= T(1) - std::numeric_limits<T>::epsilon() * T(4))
            v = normalize_unchecked(mix(x, y, t));
        else if constexpr (std::same_as<T, float>) {
            // sin(theta)=sqrt((1-d)*(1+d)); use the sine subtraction identity
            // to eliminate a transcendental call. No polynomial approximation.
            const T phi = t * std::acos(d), k = std::sin(phi) / std::sqrt((T(1) - d) * (T(1) + d));
            v = x * (std::cos(phi) - d * k) + y * k;
        } else {
            const T theta = std::acos(d), s = std::sin(theta);
            v = (std::sin((T(1) - t) * theta) * x + std::sin(t * theta) * y) / s;
        }
        return {v.x, v.y, v.z, v.w};
    }
    // Duff et al., JCGT 2017: unit normal required.
    template <std::floating_point T> constexpr std::array<vec<T, 3>, 2> orthonormal_basis_unit(vec<T, 3> n) {
        T s = std::copysign(T(1), n.z), a = -T(1) / (s + n.z), b = n.x * n.y * a;
        return {vec<T, 3>{T(1) + s * n.x * n.x * a, s * b, -s * n.x}, vec<T, 3>{b, s + n.y * n.y * a, -n.y}};
    }
    // Vulkan RH zero-to-one depth, positive finite aspect/near, far>near, 0<fovy<pi. No Y flip.
    template <std::floating_point T> constexpr mat<T, 4> perspective_rh_zo(T fovy, T aspect, T near, T far) {
        T f = T(1) / std::tan(fovy / T(2));
        mat<T, 4> r{};
        r[0][0] = f / aspect;
        r[1][1] = f;
        r[2][2] = far / (near - far);
        r[2][3] = -1;
        r[3][2] = -(far / (far - near)) * near;
        return r;
    }
} // namespace te::math

namespace te::math {
// Component-wise shader-style functions. Floating-point exceptional values follow std math.
#define TM_UNARY(fn, expr)                                                                                             \
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fn(vec<T, N> a) {                              \
        return generate<T, N>([&](auto i) { return (expr); });                                                         \
    }
    TM_UNARY(abs, std::abs(a[i]))
    TM_UNARY(floor, std::floor(a[i])) TM_UNARY(ceil, std::ceil(a[i])) TM_UNARY(round, std::round(a[i]))
        TM_UNARY(trunc, std::trunc(a[i])) TM_UNARY(fract, a[i] - std::floor(a[i])) TM_UNARY(sin, std::sin(a[i]))
            TM_UNARY(cos, std::cos(a[i])) TM_UNARY(tan, std::tan(a[i])) TM_UNARY(asin, std::asin(a[i]))
                TM_UNARY(acos, std::acos(a[i])) TM_UNARY(atan, std::atan(a[i])) TM_UNARY(exp, std::exp(a[i]))
                    TM_UNARY(exp2, std::exp2(a[i])) TM_UNARY(log, std::log(a[i])) TM_UNARY(log2, std::log2(a[i]))
                        TM_UNARY(sqrt, std::sqrt(a[i])) TM_UNARY(inversesqrt, T(1) / std::sqrt(a[i]))
                            TM_UNARY(radians, a[i] * (std::numbers::pi_v<T> / T(180)))
                                TM_UNARY(degrees, a[i] * (T(180) / std::numbers::pi_v<T>))
#undef TM_UNARY
#define TM_BINARY(fn, expr)                                                                                            \
    template <scalar T, std::size_t N> constexpr vec<T, N> fn(vec<T, N> a, vec<T, N> b) {                              \
        return generate<T, N>([&](auto i) { return (expr); });                                                         \
    }
                                    TM_BINARY(min, std::min(a[i], b[i])) TM_BINARY(max, std::max(a[i], b[i]))
#undef TM_BINARY
                                        template <std::floating_point T, std::size_t N>
                                        constexpr vec<T, N> pow(vec<T, N> a, vec<T, N> b) {
        return generate<T, N>([&](auto i) { return std::pow(a[i], b[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> atan2(vec<T, N> a, vec<T, N> b) {
        return generate<T, N>([&](auto i) { return std::atan2(a[i], b[i]); });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> clamp(vec<T, N> a, T l, T h) {
        return generate<T, N>([&](auto i) { return std::clamp(a[i], l, h); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> saturate(vec<T, N> a) {
        return clamp(a, T(0), T(1));
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> mix_robust(vec<T, N> a, vec<T, N> b, T t) {
        return generate<T, N>([&](auto i) { return std::lerp(a[i], b[i], t); });
    }
    template <std::floating_point T> constexpr T smoothstep(T a, T b, T x) {
        T t = std::clamp((x - a) / (b - a), T(0), T(1));
        return t * t * (T(3) - T(2) * t);
    } // a<b
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> refract_unit(vec<T, N> i, vec<T, N> n, T eta) {
        T d = dot(n, i), k = 1 - eta * eta * (1 - d * d);
        return k < 0 ? vec<T, N>{} : eta * i - (eta * d + std::sqrt(k)) * n;
    }
    template <std::floating_point T, std::size_t N> constexpr T distance_squared(vec<T, N> a, vec<T, N> b) {
        const auto d = a - b;
        return dot(d, d);
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> faceforward(vec<T, N> n, vec<T, N> i, vec<T, N> nr) {
        return dot(nr, i) < 0 ? n : -n;
    }
    template <scalar T, std::size_t N> constexpr vec<T, N>& operator+=(vec<T, N>& a, vec<T, N> b) {
        return a = a + b;
    }
    template <scalar T, std::size_t N> constexpr vec<T, N>& operator-=(vec<T, N>& a, vec<T, N> b) {
        return a = a - b;
    }
    template <scalar T, std::size_t N> constexpr vec<T, N>& operator*=(vec<T, N>& a, std::type_identity_t<T> b) {
        return a = a * b;
    }
    template <scalar T, std::size_t N> constexpr vec<T, N>& operator/=(vec<T, N>& a, std::type_identity_t<T> b) {
        return a = a / b;
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr vec<T, C> operator*(vec<T, R> a, const mat<T, C, R>& b) {
        return generate<T, C>([&](auto i) { return dot(a, b[i]); });
    }
    template <scalar T, std::size_t C, std::size_t R> constexpr mat<T, C, R> outer_product(vec<T, R> a, vec<T, C> b) {
        mat<T, C, R> r{};
        for (std::size_t j = 0; j < C; ++j)
            r[j] = a * b[j];
        return r;
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr bool operator==(const mat<T, C, R>& a, const mat<T, C, R>& b) {
        return a.col == b.col;
    }
    // Cofactors: fast unchecked inverse, requires well-conditioned nonsingular input and representable intermediates.
    namespace detail {
        template <std::floating_point T, std::size_t N>
            requires(N >= 2 && N <= 4)
        constexpr T minor_det(const mat<T, N>& a, std::size_t c, std::size_t r) {
            if constexpr (N == 2)
                return a[1 - c][1 - r];
            else {
                mat<T, N - 1> m{};
                for (std::size_t j = 0, jj = 0; j < N; ++j)
                    if (j != c) {
                        for (std::size_t i = 0, ii = 0; i < N; ++i)
                            if (i != r)
                                m[jj][ii++] = a[j][i];
                        ++jj;
                    }
                if constexpr (N == 3)
                    return m[0][0] * m[1][1] - m[1][0] * m[0][1];
                else
                    return dot(m[0], cross(m[1], m[2]));
            }
        }
        // 4x4 block of shared 2x2 minors, column-major.
        template <std::floating_point T> constexpr std::pair<mat<T, 4>, T> adj4(const mat<T, 4>& a) {
            T a00 = a[0][0], a01 = a[0][1], a02 = a[0][2], a03 = a[0][3], a10 = a[1][0], a11 = a[1][1], a12 = a[1][2],
              a13 = a[1][3], a20 = a[2][0], a21 = a[2][1], a22 = a[2][2], a23 = a[2][3], a30 = a[3][0], a31 = a[3][1],
              a32 = a[3][2], a33 = a[3][3];
            T b00 = a00 * a11 - a01 * a10, b01 = a00 * a12 - a02 * a10, b02 = a00 * a13 - a03 * a10,
              b03 = a01 * a12 - a02 * a11, b04 = a01 * a13 - a03 * a11, b05 = a02 * a13 - a03 * a12,
              b06 = a20 * a31 - a21 * a30, b07 = a20 * a32 - a22 * a30, b08 = a20 * a33 - a23 * a30,
              b09 = a21 * a32 - a22 * a31, b10 = a21 * a33 - a23 * a31, b11 = a22 * a33 - a23 * a32;
            mat<T, 4> r{{vec<T, 4>{a11 * b11 - a12 * b10 + a13 * b09, a02 * b10 - a01 * b11 - a03 * b09,
                                   a31 * b05 - a32 * b04 + a33 * b03, a22 * b04 - a21 * b05 - a23 * b03},
                         vec<T, 4>{a12 * b08 - a10 * b11 - a13 * b07, a00 * b11 - a02 * b08 + a03 * b07,
                                   a32 * b02 - a30 * b05 - a33 * b01, a20 * b05 - a22 * b02 + a23 * b01},
                         vec<T, 4>{a10 * b10 - a11 * b08 + a13 * b06, a01 * b08 - a00 * b10 - a03 * b06,
                                   a30 * b04 - a31 * b02 + a33 * b00, a21 * b02 - a20 * b04 - a23 * b00},
                         vec<T, 4>{a11 * b07 - a10 * b09 - a12 * b06, a00 * b09 - a01 * b07 + a02 * b06,
                                   a31 * b01 - a30 * b03 - a32 * b00, a20 * b03 - a21 * b01 + a22 * b00}}};
            return {r, b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06};
        }
    } // namespace detail
    template <std::floating_point T, std::size_t N> constexpr T determinant(const mat<T, N>& a) {
        if constexpr (N == 1)
            return a[0][0];
        else if constexpr (N == 2)
            return a[0][0] * a[1][1] - a[1][0] * a[0][1];
        else if constexpr (N == 3)
            return dot(a[0], cross(a[1], a[2]));
        else if constexpr (N == 4)
            return detail::adj4(a).second;
        else {
            // Partial-pivot elimination, O(N^3); normal-range finite operands.
            auto b = a;
            T d = 1;
            for (std::size_t k = 0; k < N; ++k) {
                std::size_t p = k;
                for (std::size_t i = k + 1; i < N; ++i)
                    if (std::abs(b[k][i]) > std::abs(b[k][p]))
                        p = i;
                if (b[k][p] == 0)
                    return T(0);
                if (p != k) {
                    for (std::size_t j = 0; j < N; ++j)
                        std::swap(b[j][p], b[j][k]);
                    d = -d;
                }
                T pivot = b[k][k];
                d *= pivot;
                for (std::size_t i = k + 1; i < N; ++i) {
                    T f = b[k][i] / pivot;
                    for (std::size_t j = k + 1; j < N; ++j)
                        b[j][i] -= f * b[j][k];
                }
            }
            return d;
        }
    }
    namespace detail {
        template <std::floating_point T> constexpr auto inverse3(mat<T, 3> a) {
            const auto x = a[0], y = a[1], z = a[2];
            const T c00 = y.y * z.z - y.z * z.y, c01 = y.z * z.x - y.x * z.z, c02 = y.x * z.y - y.y * z.x;
            const T c10 = z.y * x.z - z.z * x.y, c11 = z.z * x.x - z.x * x.z, c12 = z.x * x.y - z.y * x.x;
            const T c20 = x.y * y.z - x.z * y.y, c21 = x.z * y.x - x.x * y.z, c22 = x.x * y.y - x.y * y.x;
            const T r = T(1) / ((x.x * c00 + x.y * c01) + x.z * c02);
            return mat<T, 3>{vec<T, 3>{c00 * r, c10 * r, c20 * r},
                    vec<T, 3>{c01 * r, c11 * r, c21 * r},
                    vec<T, 3>{c02 * r, c12 * r, c22 * r}};
        }
    }
    template <std::floating_point T, std::size_t N> constexpr mat<T, N> inverse_unchecked(const mat<T, N>& a) {
        if constexpr (N == 4) {
            auto [r, d] = detail::adj4(a);
            if constexpr (std::same_as<T, float>)
                d = dot(a[0], vec<T, 4>{r[0][0], r[1][0], r[2][0], r[3][0]});
            return r * (T(1) / d);
        } else if constexpr (N == 3) {
            return detail::inverse3(a);
        } else if constexpr (N == 2) {
            mat<T, 2> r{{vec<T, 2>{a[1][1], -a[0][1]}, vec<T, 2>{-a[1][0], a[0][0]}}};
            return r * (T(1) / determinant(a));
        } else if constexpr (N == 1) {
            return mat<T, 1>(T(1) / a[0][0]);
        } else {
            // Gauss-Jordan with partial pivoting; unchecked nonsingular input.
            auto b = a;
            auto r = mat<T, N>::identity();
            for (std::size_t k = 0; k < N; ++k) {
                std::size_t p = k;
                for (std::size_t i = k + 1; i < N; ++i)
                    if (std::abs(b[k][i]) > std::abs(b[k][p]))
                        p = i;
                if (p != k)
                    for (std::size_t j = 0; j < N; ++j) {
                        std::swap(b[j][p], b[j][k]);
                        std::swap(r[j][p], r[j][k]);
                    }
                T d = b[k][k];
                for (std::size_t j = 0; j < N; ++j) {
                    b[j][k] /= d;
                    r[j][k] /= d;
                }
                for (std::size_t i = 0; i < N; ++i)
                    if (i != k) {
                        T f = b[k][i];
                        for (std::size_t j = 0; j < N; ++j) {
                            b[j][i] -= f * b[j][k];
                            r[j][i] -= f * r[j][k];
                        }
                    }
            }
            return r;
        }
    }
    template <std::floating_point T> constexpr quat_t<T> operator+(quat_t<T> a, quat_t<T> b) {
        return {a.w + b.w, a.x + b.x, a.y + b.y, a.z + b.z};
    }
    template <std::floating_point T> constexpr quat_t<T> operator-(quat_t<T> a, quat_t<T> b) {
        return {a.w - b.w, a.x - b.x, a.y - b.y, a.z - b.z};
    }
    template <std::floating_point T> constexpr quat_t<T> operator*(quat_t<T> a, std::type_identity_t<T> b) {
        return {a.w * b, a.x * b, a.y * b, a.z * b};
    }
    template <std::floating_point T> constexpr quat_t<T> operator*(std::type_identity_t<T> b, quat_t<T> a) {
        return a * b;
    }
    template <std::floating_point T> constexpr quat_t<T> operator/(quat_t<T> a, std::type_identity_t<T> b) {
        return {a.w / b, a.x / b, a.y / b, a.z / b};
    }
    template <std::floating_point T> constexpr T dot(quat_t<T> a, quat_t<T> b) {
        return dot(vec<T, 4>{a.w, a.x, a.y, a.z}, vec<T, 4>{b.w, b.x, b.y, b.z});
    }
    template <std::floating_point T> constexpr quat_t<T> inverse_unchecked(quat_t<T> q) {
        return conjugate(q) * (T(1) / dot(q, q));
    }
    template <std::floating_point T> constexpr vec<T, 3> operator*(quat_t<T> q, vec<T, 3> v) {
        return rotate_unit(q, v);
    }
    // Principal quaternion logarithm, negative real axis chooses +i. log(0) is undefined.
    // exp/pow finite normal-range inputs and representable outputs/intermediates.
    template <std::floating_point T> constexpr quat_t<T> exp(quat_t<T> q) {
        T r = length_robust(q.xyz()), e = std::exp(q.w);
        if (r == 0)
            return {e, 0, 0, 0};
        T k = e * (std::sin(r) / r);
        return {e * std::cos(r), q.x * k, q.y * k, q.z * k};
    }
    template <std::floating_point T> constexpr quat_t<T> log(quat_t<T> q) {
        T r = length_robust(q.xyz()), m = length_robust(vec<T, 4>{q.w, q.x, q.y, q.z});
        if (r == 0) {
            if (q.w < 0)
                return {std::log(-q.w), std::numbers::pi_v<T>, 0, 0};
            return {std::log(q.w), 0, 0, 0};
        }
        T angle = std::atan2(r, q.w);
        auto v = (q.xyz() / r) * angle;
        return {std::log(m), v.x, v.y, v.z};
    }
    template <std::floating_point T> constexpr quat_t<T> pow(quat_t<T> q, std::type_identity_t<T> p) {
        if (p == 0)
            return {};
        if (p == 1)
            return q;
        if (p == 2)
            return q * q;
        if (p == -1)
            return inverse_unchecked(q);
        T r = length_robust(q.xyz());
        if (r == 0 && q.w == 0) {
            if (p > 0)
                return {0, 0, 0, 0};
            T nan = std::numeric_limits<T>::quiet_NaN();
            return {nan, nan, nan, nan};
        }
        return exp(log(q) * p);
    }
    template <std::floating_point T> constexpr quat_t<T> sqrt(quat_t<T> q) {
        T r = length_robust(q.xyz());
        if (r == 0) {
            if (q.w < 0)
                return {0, std::sqrt(-q.w), 0, 0};
            return {std::sqrt(q.w), 0, 0, 0};
        }
        T m = length_robust(vec<T, 2>{q.w, r});
        T a = std::sqrt(m / T(2) + std::abs(q.w) / T(2));
        if (q.w >= 0) {
            auto v = q.xyz() / (T(2) * a);
            return {a, v.x, v.y, v.z};
        }
        auto v = (q.xyz() / r) * a;
        return {r / (T(2) * a), v.x, v.y, v.z};
    }
    template <std::floating_point T> constexpr quat_t<T> angle_axis_unit(T angle, vec<T, 3> axis) {
        T h = angle / T(2), s = std::sin(h);
        return {std::cos(h), axis.x * s, axis.y * s, axis.z * s};
    }
    template <std::floating_point T> constexpr mat<T, 3> mat3_cast_unit(quat_t<T> q) {
        T x = q.x + q.x, y = q.y + q.y, z = q.z + q.z, xx = q.x * x, yy = q.y * y, zz = q.z * z, xy = q.x * y,
          xz = q.x * z, yz = q.y * z, wx = q.w * x, wy = q.w * y, wz = q.w * z;
        return {{vec<T, 3>{1 - yy - zz, xy + wz, xz - wy}, vec<T, 3>{xy - wz, 1 - xx - zz, yz + wx},
                 vec<T, 3>{xz + wy, yz - wx, 1 - xx - yy}}};
    }
    template <std::floating_point T> constexpr mat<T, 4> trs_matrix(vec<T, 3> p, quat_t<T> q, vec<T, 3> s) {
        auto m = mat3_cast_unit(q);
        mat<T, 4> a{};
        for (std::size_t j = 0; j < 3; j++) {
            auto c = m[j] * s[j];
            a[j] = {c.x, c.y, c.z, 0};
        }
        a[3] = {p.x, p.y, p.z, 1};
        return a;
    }
    template <std::floating_point T>
    constexpr std::optional<mat<T, 4>> try_look_at_rh(vec<T, 3> eye, vec<T, 3> target, vec<T, 3> up) {
        auto f = try_normalize(target - eye);
        if (!f)
            return {};
        auto s = try_normalize(cross(*f, up));
        if (!s)
            return {};
        auto u = cross(*s, *f);
        return mat<T, 4>{{vec<T, 4>{s->x, u.x, -f->x, 0}, vec<T, 4>{s->y, u.y, -f->y, 0},
                          vec<T, 4>{s->z, u.z, -f->z, 0}, vec<T, 4>{-dot(*s, eye), -dot(u, eye), dot(*f, eye), 1}}};
    }
    template <std::floating_point T> struct aabb {
        vec<T, 3> min, max;
        constexpr bool contains(vec<T, 3> p) const {
            return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y && p.z >= min.z && p.z <= max.z;
        }
        constexpr bool overlaps(aabb b) const {
            return min.x <= b.max.x && max.x >= b.min.x && min.y <= b.max.y && max.y >= b.min.y && min.z <= b.max.z &&
                   max.z >= b.min.z;
        }
    };
    template <std::floating_point T> struct affine3 {
        mat<T, 3> linear = mat<T, 3>::identity();
        vec<T, 3> translation{};
        constexpr vec<T, 3> point(vec<T, 3> p) const {
            return linear * p + translation;
        }
        constexpr vec<T, 3> direction(vec<T, 3> p) const {
            return linear * p;
        }
        constexpr affine3 operator*(const affine3& b) const {
            return {linear * b.linear, point(b.translation)};
        }
    };
    // Exact same-size or disjoint input/output spans; no partial overlaps; false on size mismatch.
    template <class In, class Out, class F>
        requires requires(F f, const In& i, Out& o) { o = f(i); }
    constexpr bool transform_batch(std::span<const In> a, std::span<Out> out, F f) {
        if (a.size() != out.size())
            return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            out[i] = f(a[i]);
        return true;
    }
    template <class A, class B, class Out, class F>
        requires requires(F f, const A& a, const B& b, Out& o) { o = f(a, b); }
    constexpr bool zip_batch(std::span<const A> a, std::span<const B> b, std::span<Out> out, F f) {
        if (a.size() != b.size() || a.size() != out.size())
            return false;
        for (std::size_t i = 0; i < a.size(); ++i)
            out[i] = f(a[i], b[i]);
        return true;
    }
} // namespace te::math

#include <array>
namespace te::math::color::detail {
    // Generated from IEC sRGB EOTF using 60 decimal digits; binary32 values.
    inline constexpr std::array<float, 256> srgb8_table{0x0.0p+0f,
                                                        0x1.3e45680000000p-12f,
                                                        0x1.3e45680000000p-11f,
                                                        0x1.dd681c0000000p-11f,
                                                        0x1.3e45680000000p-10f,
                                                        0x1.8dd6c20000000p-10f,
                                                        0x1.dd681c0000000p-10f,
                                                        0x1.167cba0000000p-9f,
                                                        0x1.3e45680000000p-9f,
                                                        0x1.660e140000000p-9f,
                                                        0x1.8dd6c20000000p-9f,
                                                        0x1.b6a31c0000000p-9f,
                                                        0x1.e1e31e0000000p-9f,
                                                        0x1.07c38c0000000p-8f,
                                                        0x1.1fcc2c0000000p-8f,
                                                        0x1.390ffa0000000p-8f,
                                                        0x1.53936c0000000p-8f,
                                                        0x1.6f5ade0000000p-8f,
                                                        0x1.8c6a940000000p-8f,
                                                        0x1.aac6c00000000p-8f,
                                                        0x1.ca73820000000p-8f,
                                                        0x1.eb74e20000000p-8f,
                                                        0x1.06e76c0000000p-7f,
                                                        0x1.18c2a60000000p-7f,
                                                        0x1.2b4e0a0000000p-7f,
                                                        0x1.3e8b7c0000000p-7f,
                                                        0x1.527cd60000000p-7f,
                                                        0x1.6723ee0000000p-7f,
                                                        0x1.7c82920000000p-7f,
                                                        0x1.929a880000000p-7f,
                                                        0x1.a96d920000000p-7f,
                                                        0x1.c0fd680000000p-7f,
                                                        0x1.d94bbe0000000p-7f,
                                                        0x1.f25a440000000p-7f,
                                                        0x1.0615520000000p-6f,
                                                        0x1.135f3e0000000p-6f,
                                                        0x1.210bb80000000p-6f,
                                                        0x1.2f1b8c0000000p-6f,
                                                        0x1.3d8f840000000p-6f,
                                                        0x1.4c68660000000p-6f,
                                                        0x1.5ba6fa0000000p-6f,
                                                        0x1.6b4c040000000p-6f,
                                                        0x1.7b58420000000p-6f,
                                                        0x1.8bcc740000000p-6f,
                                                        0x1.9ca9580000000p-6f,
                                                        0x1.adefaa0000000p-6f,
                                                        0x1.bfa0200000000p-6f,
                                                        0x1.d1bb740000000p-6f,
                                                        0x1.e4425a0000000p-6f,
                                                        0x1.f735860000000p-6f,
                                                        0x1.054ad40000000p-5f,
                                                        0x1.0f31ba0000000p-5f,
                                                        0x1.194fcc0000000p-5f,
                                                        0x1.23a55e0000000p-5f,
                                                        0x1.2e32c80000000p-5f,
                                                        0x1.38f8600000000p-5f,
                                                        0x1.43f6780000000p-5f,
                                                        0x1.4f2d640000000p-5f,
                                                        0x1.5a9d760000000p-5f,
                                                        0x1.6647020000000p-5f,
                                                        0x1.722a560000000p-5f,
                                                        0x1.7e47c80000000p-5f,
                                                        0x1.8a9fa40000000p-5f,
                                                        0x1.97323a0000000p-5f,
                                                        0x1.a3ffd80000000p-5f,
                                                        0x1.b108d00000000p-5f,
                                                        0x1.be4d6c0000000p-5f,
                                                        0x1.cbcdfa0000000p-5f,
                                                        0x1.d98ac60000000p-5f,
                                                        0x1.e7841c0000000p-5f,
                                                        0x1.f5ba480000000p-5f,
                                                        0x1.0216ca0000000p-4f,
                                                        0x1.096f260000000p-4f,
                                                        0x1.10e65c0000000p-4f,
                                                        0x1.187c900000000p-4f,
                                                        0x1.2031e80000000p-4f,
                                                        0x1.2806880000000p-4f,
                                                        0x1.2ffa920000000p-4f,
                                                        0x1.380e2a0000000p-4f,
                                                        0x1.4041740000000p-4f,
                                                        0x1.4894940000000p-4f,
                                                        0x1.5107ac0000000p-4f,
                                                        0x1.599ade0000000p-4f,
                                                        0x1.624e4e0000000p-4f,
                                                        0x1.6b221e0000000p-4f,
                                                        0x1.7416700000000p-4f,
                                                        0x1.7d2b660000000p-4f,
                                                        0x1.8661200000000p-4f,
                                                        0x1.8fb7c00000000p-4f,
                                                        0x1.992f680000000p-4f,
                                                        0x1.a2c83a0000000p-4f,
                                                        0x1.ac82560000000p-4f,
                                                        0x1.b65ddc0000000p-4f,
                                                        0x1.c05aec0000000p-4f,
                                                        0x1.ca79a80000000p-4f,
                                                        0x1.d4ba300000000p-4f,
                                                        0x1.df1ca20000000p-4f,
                                                        0x1.e9a1200000000p-4f,
                                                        0x1.f447ca0000000p-4f,
                                                        0x1.ff10bc0000000p-4f,
                                                        0x1.04fe0c0000000p-3f,
                                                        0x1.0a84fe0000000p-3f,
                                                        0x1.101d440000000p-3f,
                                                        0x1.15c6ee0000000p-3f,
                                                        0x1.1b82080000000p-3f,
                                                        0x1.214ea60000000p-3f,
                                                        0x1.272cd40000000p-3f,
                                                        0x1.2d1ca20000000p-3f,
                                                        0x1.331e1e0000000p-3f,
                                                        0x1.3931580000000p-3f,
                                                        0x1.3f56600000000p-3f,
                                                        0x1.458d420000000p-3f,
                                                        0x1.4bd60e0000000p-3f,
                                                        0x1.5230d40000000p-3f,
                                                        0x1.589da00000000p-3f,
                                                        0x1.5f1c840000000p-3f,
                                                        0x1.65ad8a0000000p-3f,
                                                        0x1.6c50c40000000p-3f,
                                                        0x1.73063e0000000p-3f,
                                                        0x1.79ce060000000p-3f,
                                                        0x1.80a82e0000000p-3f,
                                                        0x1.8794c00000000p-3f,
                                                        0x1.8e93cc0000000p-3f,
                                                        0x1.95a55e0000000p-3f,
                                                        0x1.9cc9860000000p-3f,
                                                        0x1.a400520000000p-3f,
                                                        0x1.ab49ce0000000p-3f,
                                                        0x1.b2a60a0000000p-3f,
                                                        0x1.ba15120000000p-3f,
                                                        0x1.c196f40000000p-3f,
                                                        0x1.c92bbe0000000p-3f,
                                                        0x1.d0d37c0000000p-3f,
                                                        0x1.d88e3e0000000p-3f,
                                                        0x1.e05c0e0000000p-3f,
                                                        0x1.e83cfc0000000p-3f,
                                                        0x1.f031160000000p-3f,
                                                        0x1.f838660000000p-3f,
                                                        0x1.00297e0000000p-2f,
                                                        0x1.0440720000000p-2f,
                                                        0x1.0861160000000p-2f,
                                                        0x1.0c8b700000000p-2f,
                                                        0x1.10bf860000000p-2f,
                                                        0x1.14fd600000000p-2f,
                                                        0x1.1945020000000p-2f,
                                                        0x1.1d96760000000p-2f,
                                                        0x1.21f1be0000000p-2f,
                                                        0x1.2656e40000000p-2f,
                                                        0x1.2ac5ec0000000p-2f,
                                                        0x1.2f3ede0000000p-2f,
                                                        0x1.33c1c00000000p-2f,
                                                        0x1.384e980000000p-2f,
                                                        0x1.3ce56c0000000p-2f,
                                                        0x1.4186420000000p-2f,
                                                        0x1.4631200000000p-2f,
                                                        0x1.4ae60e0000000p-2f,
                                                        0x1.4fa5100000000p-2f,
                                                        0x1.546e2c0000000p-2f,
                                                        0x1.59416c0000000p-2f,
                                                        0x1.5e1ed00000000p-2f,
                                                        0x1.6306640000000p-2f,
                                                        0x1.67f82a0000000p-2f,
                                                        0x1.6cf4280000000p-2f,
                                                        0x1.71fa680000000p-2f,
                                                        0x1.770aec0000000p-2f,
                                                        0x1.7c25bc0000000p-2f,
                                                        0x1.814adc0000000p-2f,
                                                        0x1.867a540000000p-2f,
                                                        0x1.8bb4280000000p-2f,
                                                        0x1.90f8600000000p-2f,
                                                        0x1.9647000000000p-2f,
                                                        0x1.9ba0100000000p-2f,
                                                        0x1.a103940000000p-2f,
                                                        0x1.a671920000000p-2f,
                                                        0x1.abea100000000p-2f,
                                                        0x1.b16d140000000p-2f,
                                                        0x1.b6faa40000000p-2f,
                                                        0x1.bc92c60000000p-2f,
                                                        0x1.c2357e0000000p-2f,
                                                        0x1.c7e2d20000000p-2f,
                                                        0x1.cd9aca0000000p-2f,
                                                        0x1.d35d6a0000000p-2f,
                                                        0x1.d92ab60000000p-2f,
                                                        0x1.df02b80000000p-2f,
                                                        0x1.e4e5700000000p-2f,
                                                        0x1.ead2e80000000p-2f,
                                                        0x1.f0cb260000000p-2f,
                                                        0x1.f6ce2c0000000p-2f,
                                                        0x1.fcdc000000000p-2f,
                                                        0x1.017a560000000p-1f,
                                                        0x1.048c180000000p-1f,
                                                        0x1.07a34a0000000p-1f,
                                                        0x1.0abfee0000000p-1f,
                                                        0x1.0de2080000000p-1f,
                                                        0x1.11099a0000000p-1f,
                                                        0x1.1436a80000000p-1f,
                                                        0x1.1769320000000p-1f,
                                                        0x1.1aa13e0000000p-1f,
                                                        0x1.1ddeca0000000p-1f,
                                                        0x1.2121de0000000p-1f,
                                                        0x1.246a7a0000000p-1f,
                                                        0x1.27b8a00000000p-1f,
                                                        0x1.2b0c540000000p-1f,
                                                        0x1.2e65980000000p-1f,
                                                        0x1.31c46e0000000p-1f,
                                                        0x1.3528dc0000000p-1f,
                                                        0x1.3892e00000000p-1f,
                                                        0x1.3c02800000000p-1f,
                                                        0x1.3f77bc0000000p-1f,
                                                        0x1.42f29a0000000p-1f,
                                                        0x1.4673180000000p-1f,
                                                        0x1.49f93e0000000p-1f,
                                                        0x1.4d850a0000000p-1f,
                                                        0x1.5116820000000p-1f,
                                                        0x1.54ada40000000p-1f,
                                                        0x1.584a780000000p-1f,
                                                        0x1.5becfe0000000p-1f,
                                                        0x1.5f95380000000p-1f,
                                                        0x1.6343280000000p-1f,
                                                        0x1.66f6d40000000p-1f,
                                                        0x1.6ab03a0000000p-1f,
                                                        0x1.6e6f600000000p-1f,
                                                        0x1.7234480000000p-1f,
                                                        0x1.75fef40000000p-1f,
                                                        0x1.79cf640000000p-1f,
                                                        0x1.7da59e0000000p-1f,
                                                        0x1.8181a40000000p-1f,
                                                        0x1.8563780000000p-1f,
                                                        0x1.894b1c0000000p-1f,
                                                        0x1.8d38920000000p-1f,
                                                        0x1.912bde0000000p-1f,
                                                        0x1.9525000000000p-1f,
                                                        0x1.9923fe0000000p-1f,
                                                        0x1.9d28d80000000p-1f,
                                                        0x1.a133920000000p-1f,
                                                        0x1.a5442c0000000p-1f,
                                                        0x1.a95aac0000000p-1f,
                                                        0x1.ad77100000000p-1f,
                                                        0x1.b1995e0000000p-1f,
                                                        0x1.b5c1980000000p-1f,
                                                        0x1.b9efbe0000000p-1f,
                                                        0x1.be23d40000000p-1f,
                                                        0x1.c25dde0000000p-1f,
                                                        0x1.c69ddc0000000p-1f,
                                                        0x1.cae3d20000000p-1f,
                                                        0x1.cf2fc00000000p-1f,
                                                        0x1.d381aa0000000p-1f,
                                                        0x1.d7d9940000000p-1f,
                                                        0x1.dc377e0000000p-1f,
                                                        0x1.e09b6a0000000p-1f,
                                                        0x1.e5055c0000000p-1f,
                                                        0x1.e975560000000p-1f,
                                                        0x1.edeb5c0000000p-1f,
                                                        0x1.f2676c0000000p-1f,
                                                        0x1.f6e98c0000000p-1f,
                                                        0x1.fb71bc0000000p-1f,
                                                        0x1.0000000000000p+0f};
} // namespace te::math::color::detail

#include <bit>
namespace te::math::color {
    // RGB: linear-light or encoded sRGB as indicated by function names; alpha is linear.
    // Default transfer functions use the standard positive domain (no clipping);
    // extended scalar variants explicitly reflect negative values.
    using rgb = vec3;
    using rgba = vec4;
    template <std::floating_point T> constexpr T srgb_to_linear(T x) {
        return x <= T(.04045) ? x * T(1.0 / 12.92) : std::pow((x + T(.055)) * T(1.0 / 1.055), T(2.4));
    }
    template <std::floating_point T> constexpr T srgb_to_linear_extended(T x) {
        return std::copysign(srgb_to_linear(std::abs(x)), x);
    }
    template <std::floating_point T> constexpr T linear_to_srgb(T x) {
        return x <= T(.0031308) ? x * T(12.92) : T(1.055) * std::pow(x, T(1) / T(2.4)) - T(.055);
    }
    template <std::floating_point T> constexpr T linear_to_srgb_extended(T x) {
        return std::copysign(linear_to_srgb(std::abs(x)), x);
    }
    template <std::floating_point T> constexpr vec<T, 3> srgb_to_linear(vec<T, 3> x) {
        return generate<T, 3>([&](auto i) { return srgb_to_linear(x[i]); });
    }
    template <std::floating_point T> constexpr vec<T, 3> linear_to_srgb(vec<T, 3> x) {
        return generate<T, 3>([&](auto i) { return linear_to_srgb(x[i]); });
    }
    template <std::floating_point T> constexpr vec<T, 4> srgb_to_linear(vec<T, 4> x) {
        auto c = srgb_to_linear(vec<T, 3>{x.x, x.y, x.z});
        return {c.x, c.y, c.z, x.w};
    }
    template <std::floating_point T> constexpr vec<T, 4> linear_to_srgb(vec<T, 4> x) {
        auto c = linear_to_srgb(vec<T, 3>{x.x, x.y, x.z});
        return {c.x, c.y, c.z, x.w};
    }
    template <std::floating_point T> constexpr T luminance(vec<T, 3> c) {
        return dot(c, vec<T, 3>{T(.2126), T(.7152), T(.0722)});
    }
    // HSV/HSL: hue in turns, S/V/L in [0,1]; RGB in [0,1]. Hue of achromatic colors is zero.
    template <std::floating_point T> constexpr vec<T, 3> rgb_to_hsv(vec<T, 3> c) {
        T hi = std::max({c.x, c.y, c.z}), lo = std::min({c.x, c.y, c.z}), d = hi - lo, h = 0;
        if (d != 0) {
            if (hi == c.x)
                h = (c.y - c.z) / d;
            else if (hi == c.y)
                h = (c.z - c.x) / d + 2;
            else
                h = (c.x - c.y) / d + 4;
            h /= 6;
            if (h < 0)
                h += 1;
        }
        return {h, hi == 0 ? T(0) : d / hi, hi};
    }
    template <std::floating_point T> constexpr vec<T, 3> hsv_to_rgb(vec<T, 3> c) {
        T h = c.x - std::floor(c.x);
        auto f = [&](T o) {
            T x = h + o;
            x -= std::floor(x);
            return c.z * (T(1) - c.y * (T(1) - std::clamp(std::abs(x * T(6) - T(3)) - T(1), T(0), T(1))));
        };
        return {f(0), f(T(2) / 3), f(T(1) / 3)};
    }
    template <std::floating_point T> constexpr vec<T, 3> rgb_to_hsl(vec<T, 3> c) {
        auto h = rgb_to_hsv(c);
        T hi = h.z, lo = std::min({c.x, c.y, c.z}), d = hi - lo, l = lo + d / T(2);
        T denom = l <= T(.5) ? hi + lo : (T(1) - hi) + (T(1) - lo);
        return {h.x, d == 0 ? T(0) : d / denom, l};
    }
    template <std::floating_point T> constexpr vec<T, 3> hsl_to_rgb(vec<T, 3> c) {
        T v = c.z + c.y * std::min(c.z, T(1) - c.z);
        return hsv_to_rgb(vec<T, 3>{c.x, v == 0 ? T(0) : T(2) * (T(1) - c.z / v), v});
    }
    // IEC sRGB primaries, D65; no clipping or gamut mapping.
    template <std::floating_point T> constexpr vec<T, 3> linear_to_xyz(vec<T, 3> c) {
        return {dot(c, vec<T, 3>{T(.4123907992659595), T(.357584339383878), T(.1804807884018343)}),
                dot(c, vec<T, 3>{T(.2126390058715104), T(.715168678767756), T(.0721923153607337)}),
                dot(c, vec<T, 3>{T(.01933081871559185), T(.1191947797946259), T(.9505321522496607)})};
    }
    template <std::floating_point T> constexpr vec<T, 3> xyz_to_linear(vec<T, 3> c) {
        return {dot(c, vec<T, 3>{T(3.2409699419045226), T(-1.537383177570094), T(-.4986107602930034)}),
                dot(c, vec<T, 3>{T(-.9692436362808796), T(1.8759675015077202), T(.0415550574071756)}),
                dot(c, vec<T, 3>{T(.0556300796969937), T(-.2039769588889765), T(1.0569715142428786)})};
    }
    // Ottosson 2021 coefficients, linear sRGB -> Oklab (not CSS gamut mapping).
    template <std::floating_point T> constexpr vec<T, 3> linear_to_oklab(vec<T, 3> c) {
        T l = std::cbrt(dot(c, vec<T, 3>{T(.4122214708), T(.5363325363), T(.0514459929)})),
          m = std::cbrt(dot(c, vec<T, 3>{T(.2119034982), T(.6806995451), T(.1073969566)})),
          s = std::cbrt(dot(c, vec<T, 3>{T(.0883024619), T(.2817188376), T(.6299787005)}));
        return {T(.2104542553) * l + T(.7936177850) * m - T(.0040720468) * s,
                T(1.9779984951) * l - T(2.4285922050) * m + T(.4505937099) * s,
                T(.0259040371) * l + T(.7827717662) * m - T(.8086757660) * s};
    }
    template <std::floating_point T> constexpr vec<T, 3> oklab_to_linear(vec<T, 3> c) {
        T l = c.x + T(.3963377774) * c.y + T(.2158037573) * c.z, m = c.x - T(.1055613458) * c.y - T(.0638541728) * c.z,
          s = c.x - T(.0894841775) * c.y - T(1.2914855480) * c.z;
        l = l * l * l;
        m = m * m * m;
        s = s * s * s;
        return {T(4.0767416621) * l - T(3.3077115913) * m + T(.2309699292) * s,
                -T(1.2684380046) * l + T(2.6097574011) * m - T(.3413193965) * s,
                -T(.0041960863) * l - T(.7034186147) * m + T(1.7076147010) * s};
    }
    template <std::floating_point T> constexpr vec<T, 3> oklab_to_oklch(vec<T, 3> c) {
        T h = std::atan2(c.z, c.y) / (T(2) * std::numbers::pi_v<T>);
        if (h < 0)
            h += 1;
        return {c.x, std::hypot(c.y, c.z), h};
    }
    template <std::floating_point T> constexpr vec<T, 3> oklch_to_oklab(vec<T, 3> c) {
        T h = c.z * T(2) * std::numbers::pi_v<T>;
        return {c.x, c.y * std::cos(h), c.y * std::sin(h)};
    }
    template <std::floating_point T> constexpr vec<T, 4> premultiply(vec<T, 4> c) {
        return {c.x * c.w, c.y * c.w, c.z * c.w, c.w};
    }
    template <std::floating_point T> constexpr vec<T, 4> unpremultiply(vec<T, 4> c) {
        if (c.w == 0)
            return {};
        return {c.x / c.w, c.y / c.w, c.z / c.w, c.w};
    }
    template <std::floating_point T> constexpr vec<T, 4> over_premultiplied(vec<T, 4> src, vec<T, 4> dst) {
        return src + dst * (T(1) - src.w);
    }
    template <std::floating_point T> constexpr vec<T, 3> reinhard(vec<T, 3> c) {
        return c / (c + T(1));
    } // nonnegative HDR
    // RGBA8 integer layout R in least significant byte; not host-endian byte serialization. NaN -> 0.
    template <std::floating_point T> constexpr std::uint32_t pack_rgba8(vec<T, 4> c) {
        auto u = [](T v) {
            if (std::isnan(v))
                return std::uint32_t(0);
            return std::uint32_t(std::round(std::clamp(v, T(0), T(1)) * T(255)));
        };
        return u(c.x) | (u(c.y) << 8) | (u(c.z) << 16) | (u(c.w) << 24);
    }
    constexpr vec4 unpack_rgba8(std::uint32_t c) {
        constexpr float k = 1.0f / 255.0f;
        if constexpr (std::endian::native == std::endian::little) {
            auto b = std::bit_cast<std::array<std::uint8_t, 4>>(c);
            return vec4{float(b[0]), float(b[1]), float(b[2]), float(b[3])} * k;
        } else
            return vec4{float(c & 255), float((c >> 8) & 255), float((c >> 16) & 255), float(c >> 24)} * k;
    }
    // IEC EOTF evaluated offline for each of the 256 possible input codes; no dynamic initialization.
    constexpr float srgb8_to_linear(std::uint8_t v) {
        return detail::srgb8_table[v];
    }
    constexpr vec4 decode_srgba8(std::uint32_t c) {
        return {srgb8_to_linear(std::uint8_t(c)), srgb8_to_linear(std::uint8_t(c >> 8)),
                srgb8_to_linear(std::uint8_t(c >> 16)), float(c >> 24) * (1.f / 255.f)};
    }
} // namespace te::math::color

namespace te::math::color {
    // CIE Lab, D65 reference white, XYZ on a 0..1 relative scale, Lab L on 0..100.
    template <std::floating_point T> constexpr vec<T, 3> xyz_to_lab(vec<T, 3> c) {
        constexpr T e = T(216) / T(24389), k = T(24389) / T(27);
        auto f = [&](T v) { return v > e ? std::cbrt(v) : (k * v + 16) / 116; };
        T x = f(c.x / T(.9504559270516716)), y = f(c.y), z = f(c.z / T(1.0890577507598784));
        return {116 * y - 16, 500 * (x - y), 200 * (y - z)};
    }
    template <std::floating_point T> constexpr vec<T, 3> lab_to_xyz(vec<T, 3> c) {
        constexpr T e = T(6) / T(29), k = T(24389) / T(27);
        auto f = [&](T v) { return v > e ? v * v * v : (116 * v - 16) / k; };
        T y = (c.x + 16) / 116, x = y + c.y / 500, z = y - c.z / 200;
        return {T(.9504559270516716) * f(x), f(y), T(1.0890577507598784) * f(z)};
    }
    template <std::floating_point T> constexpr T delta_e76(vec<T, 3> a, vec<T, 3> b) {
        return distance(a, b);
    }
    template <std::floating_point T> constexpr vec<T, 3> exposure(vec<T, 3> c, T stops) {
        return c * std::exp2(stops);
    }
    template <std::floating_point T> constexpr vec<T, 3> grayscale(vec<T, 3> c) {
        T l = luminance(c);
        return {l, l, l};
    }
    template <std::floating_point T> constexpr vec<T, 3> adjust_saturation(vec<T, 3> c, T s) {
        return mix(grayscale(c), c, s);
    }
    template <std::floating_point T> constexpr vec<T, 4> over(vec<T, 4> src, vec<T, 4> dst) {
        return unpremultiply(over_premultiplied(premultiply(src), premultiply(dst)));
    }
} // namespace te::math::color

#include <bit>
#include <functional>
#include <ranges>
namespace te::math {
    template <class> struct vector_traits;
    template <scalar T, std::size_t N> struct vector_traits<vec<T, N>> {
        using value_type = T;
        static constexpr std::size_t size = N;
    };
    template <class V>
    concept vector_type = requires { typename vector_traits<std::remove_cvref_t<V>>::value_type; };
    template <class V>
    concept floating_vector =
        vector_type<V> && std::floating_point<typename vector_traits<std::remove_cvref_t<V>>::value_type>;
    template <class> struct matrix_traits;
    template <scalar T, std::size_t C, std::size_t R> struct matrix_traits<mat<T, C, R>> {
        using value_type = T;
        static constexpr std::size_t columns = C, rows = R;
    };
    template <class M>
    concept matrix_type = requires { typename matrix_traits<std::remove_cvref_t<M>>::value_type; };
    template <std::size_t I, scalar T, std::size_t N>
        requires(I < N)
    constexpr T& get(vec<T, N>& v) noexcept {
        return v[I];
    }
    template <std::size_t I, scalar T, std::size_t N>
        requires(I < N)
    constexpr const T& get(const vec<T, N>& v) noexcept {
        return v[I];
    }
    template <std::size_t... I, scalar T, std::size_t N>
        requires(small_dimension<sizeof...(I)> && ((I < N) && ...))
    constexpr auto swizzle(vec<T, N> v) {
        return vec<T, sizeof...(I)>{get<I>(v)...};
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> splat(T v) {
        return generate<T, N>([&](auto) { return v; });
    }
    template <scalar U, scalar T, std::size_t N> constexpr vec<U, N> vector_cast(vec<T, N> v) {
        return generate<U, N>([&](auto i) { return static_cast<U>(v[i]); });
    } // conversions require representable values
    using mat2x2 = mat2;
    using mat2x3 = mat<float, 2, 3>;
    using mat2x4 = mat<float, 2, 4>;
    using mat3x2 = mat<float, 3, 2>;
    using mat3x3 = mat3;
    using mat3x4 = mat<float, 3, 4>;
    using mat4x2 = mat<float, 4, 2>;
    using mat4x4 = mat4;
    template <std::size_t N> using mask = std::array<bool, N>;
    template <std::size_t N> constexpr bool all(mask<N> m) {
        for (bool b : m)
            if (!b)
                return false;
        return true;
    }
    template <std::size_t N> constexpr bool any(mask<N> m) {
        for (bool b : m)
            if (b)
                return true;
        return false;
    }
    template <std::size_t N> constexpr bool none(mask<N> m) {
        return !any(m);
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> select(mask<N> m, vec<T, N> a, vec<T, N> b) {
        return generate<T, N>([&](auto i) { return m[i] ? a[i] : b[i]; });
    }
#define TM_COMPARE(fn, op)                                                                                             \
    template <scalar T, std::size_t N> constexpr mask<N> fn(vec<T, N> a, vec<T, N> b) {                                \
        mask<N> m{};                                                                                                   \
        for (std::size_t i = 0; i < N; ++i)                                                                            \
            m[i] = a[i] op b[i];                                                                                       \
        return m;                                                                                                      \
    }
    TM_COMPARE(less_than, <)
    TM_COMPARE(less_equal, <=) TM_COMPARE(greater_than, >) TM_COMPARE(greater_equal, >=) TM_COMPARE(equal, ==)
        TM_COMPARE(not_equal, !=)
#undef TM_COMPARE
#define TM_INT_OP(op)                                                                                                  \
    template <std::integral T, std::size_t N>                                                                          \
        requires scalar<T>                                                                                             \
    constexpr vec<T, N> operator op(vec<T, N> a, vec<T, N> b) {                                                        \
        return generate<T, N>([&](auto i) { return a[i] op b[i]; });                                                   \
    }
            TM_INT_OP(%) TM_INT_OP(&) TM_INT_OP(|) TM_INT_OP(^)
#undef TM_INT_OP
                template <std::unsigned_integral T, std::size_t N>
        requires scalar<T>
    constexpr vec<T, N> popcount(vec<T, N> a) {
        return generate<T, N>([&](auto i) { return std::popcount(a[i]); });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N>& operator*=(vec<T, N>& a, vec<T, N> b) {
        return a = a * b;
    }
    template <scalar T, std::size_t N> constexpr vec<T, N>& operator/=(vec<T, N>& a, vec<T, N> b) {
        return a = a / b;
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fma(vec<T, N> a, vec<T, N> b, vec<T, N> c) {
        return generate<T, N>([&](auto i) { return std::fma(a[i], b[i], c[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> mod(vec<T, N> a, vec<T, N> b) {
        return generate<T, N>([&](auto i) { return a[i] - b[i] * std::floor(a[i] / b[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> step(vec<T, N> edge, vec<T, N> x) {
        return generate<T, N>([&](auto i) { return x[i] < edge[i] ? T(0) : T(1); });
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> smoothstep(vec<T, N> a, vec<T, N> b, vec<T, N> x) {
        return generate<T, N>([&](auto i) { return smoothstep(a[i], b[i], x[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> mix(vec<T, N> a, vec<T, N> b, vec<T, N> x) {
        return a * (T(1) - x) + b * x;
    }
    template <std::floating_point T, std::size_t N> constexpr T angle_unit(vec<T, N> a, vec<T, N> b) {
        T d = dot(a, b);
        // acos is well-conditioned away from +/-1; the half-angle formula
        // preserves small angles (and the distance from pi) near the endpoints.
        if (std::abs(d) < T(.95))
            return std::acos(d);
        using W = std::conditional_t<std::same_as<T, float>, double, T>;
        auto x = vector_cast<W>(a), y = vector_cast<W>(b);
        if constexpr (N == 3 && std::same_as<T, float>) {
            // FP32 products fit exactly in FP64. atan2 of the cross norm and
            // dot remains valid even when rounded unit inputs have unequal norms.
            auto c = cross(x, y);
            return T(std::atan2(std::sqrt(dot(c, c)), dot(x, y)));
        } else if constexpr (N == 2 && std::same_as<T, float>) {
            return T(std::atan2(std::abs(x.x * y.y - x.y * y.x), dot(x, y)));
        } else
            return T(W(2) * std::atan2(length_robust(x - y), length_robust(x + y)));
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr mat<T, C, R> matrix_comp_mult(mat<T, C, R> a, const mat<T, C, R>& b) {
        for (std::size_t i = 0; i < C; ++i)
            a[i] = a[i] * b[i];
        return a;
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr mat<T, C, R> operator*(std::type_identity_t<T> s, mat<T, C, R> a) {
        return a * s;
    }
    template <scalar T, std::size_t C, std::size_t R> constexpr mat<T, C, R> operator-(mat<T, C, R> a) {
        for (auto& c : a.col)
            c = -c;
        return a;
    }
    template <std::floating_point T, std::size_t N>
    constexpr mat<T, N> operator/(const mat<T, N>& a, const mat<T, N>& b) {
        return a * inverse_unchecked(b);
    }
    template <std::floating_point T, std::size_t N> constexpr T trace(const mat<T, N>& a) {
        T r = 0;
        for (std::size_t i = 0; i < N; ++i)
            r += a[i][i];
        return r;
    }
    template <std::floating_point T>
    constexpr quat_t<T> quat_cast_unit(const mat<T, 3>& m) { // orthonormal proper rotation
        T d = trace(m);
        if (d > 0) {
            T s = std::sqrt(d + 1) * 2;
            return {s / 4, (m[1][2] - m[2][1]) / s, (m[2][0] - m[0][2]) / s, (m[0][1] - m[1][0]) / s};
        }
        std::size_t i = m[1][1] > m[0][0] ? 1 : 0;
        if (m[2][2] > m[i][i])
            i = 2;
        std::size_t j = (i + 1) % 3, k = (i + 2) % 3;
        T s = std::sqrt(1 + m[i][i] - m[j][j] - m[k][k]) * 2;
        vec<T, 3> v{};
        v[i] = s / 4;
        v[j] = (m[i][j] + m[j][i]) / s;
        v[k] = (m[i][k] + m[k][i]) / s;
        return {(m[j][k] - m[k][j]) / s, v.x, v.y, v.z};
    }
    template <std::floating_point T> constexpr mat<T, 4> translation_matrix(vec<T, 3> p) {
        auto m = mat<T, 4>::identity();
        m[3] = {p.x, p.y, p.z, 1};
        return m;
    }
    template <std::floating_point T> constexpr mat<T, 4> scale_matrix(vec<T, 3> s) {
        auto m = mat<T, 4>::identity();
        m[0][0] = s.x;
        m[1][1] = s.y;
        m[2][2] = s.z;
        return m;
    }
    template <std::floating_point T> constexpr mat<T, 4> orthographic_rh_zo(T l, T r, T b, T t, T n, T f) {
        mat<T, 4> m{};
        m[0][0] = 2 / (r - l);
        m[1][1] = 2 / (t - b);
        m[2][2] = 1 / (n - f);
        m[3] = {-(r + l) / (r - l), -(t + b) / (t - b), n / (n - f), 1};
        return m;
    }
    template <std::floating_point T> constexpr mat<T, 4> perspective_infinite_reverse_rh_zo(T fovy, T aspect, T near) {
        T f = 1 / std::tan(fovy / 2);
        mat<T, 4> m{};
        m[0][0] = f / aspect;
        m[1][1] = f;
        m[2][3] = -1;
        m[3][2] = near;
        return m;
    }
    template <std::floating_point T> struct rigid_transform {
        quat_t<T> rotation{};
        vec<T, 3> translation{};
        constexpr vec<T, 3> point(vec<T, 3> p) const {
            return rotate_unit(rotation, p) + translation;
        }
        constexpr rigid_transform operator*(const rigid_transform& b) const {
            return {rotation * b.rotation, point(b.translation)};
        }
        constexpr rigid_transform inverse() const {
            auto q = conjugate(rotation);
            return {q, rotate_unit(q, -translation)};
        }
    };
    template <std::floating_point T> constexpr vec<T, 3> closest_point(aabb<T> b, vec<T, 3> p) {
        return generate<T, 3>([&](auto i) { return std::clamp(p[i], b.min[i], b.max[i]); });
    }
    template <std::floating_point T> struct sphere {
        vec<T, 3> center{};
        T radius{};
    };
    template <std::floating_point T> constexpr bool intersects(sphere<T> s, aabb<T> b) {
        return distance_squared(s.center, closest_point(b, s.center)) <= s.radius * s.radius;
    }
    template <std::floating_point T> struct ray {
        vec<T, 3> origin{}, direction{};
    };
    template <std::floating_point T>
    constexpr std::optional<std::pair<T, T>> intersect(ray<T> r, aabb<T> b, T lo = 0,
                                                       T hi = std::numeric_limits<T>::infinity()) {
        if (lo > hi)
            return {};
        for (std::size_t i = 0; i < 3; ++i) {
            if (r.direction[i] == 0) {
                if (r.origin[i] < b.min[i] || r.origin[i] > b.max[i])
                    return {};
                continue;
            }
            T a = (b.min[i] - r.origin[i]) / r.direction[i], z = (b.max[i] - r.origin[i]) / r.direction[i];
            if (a > z)
                std::swap(a, z);
            lo = std::max(lo, a);
            hi = std::min(hi, z);
            if (lo > hi)
                return {};
        }
        return std::pair{lo, hi};
    }
    // Caller supplies non-overlapping spans. No temporary buffer; overflow-safe size test.
    template <class T>
        requires std::copyable<T>
    constexpr bool concatenate(std::span<const T> a, std::span<const T> b, std::span<T> out) {
        if (a.size() > out.size() || b.size() != out.size() - a.size())
            return false;
        auto it = std::ranges::copy(a, out.begin()).out;
        std::ranges::copy(b, it);
        return true;
    }
    template <class T>
        requires std::floating_point<T>
    constexpr bool transform_points(std::span<const vec<T, 3>> in, std::span<vec<T, 3>> out, const affine3<T>& m) {
        return transform_batch(in, out, [&](auto v) { return m.point(v); });
    }
} // namespace te::math

namespace te::math {
    // Common aliases for normal-range, well-conditioned operands; checked variants remain explicit.
    template <std::floating_point T, std::size_t N> constexpr mat<T, N> inverse(const mat<T, N>& a) {
        return inverse_unchecked(a);
    }
    template <std::floating_point T> constexpr quat_t<T> inverse(quat_t<T> q) {
        return inverse_unchecked(q);
    }
    template <std::floating_point T> constexpr T length(quat_t<T> q) {
        return std::sqrt(dot(q, q));
    }
    template <std::floating_point T> constexpr quat_t<T> normalize(quat_t<T> q) {
        return q * (T(1) / length(q));
    }
    template <std::floating_point T> constexpr quat_t<T> slerp(quat_t<T> a, quat_t<T> b, T t) {
        return slerp_unit(a, b, t);
    }
    template <std::floating_point T> constexpr bool operator==(quat_t<T> a, quat_t<T> b) {
        return a.w == b.w && a.x == b.x && a.y == b.y && a.z == b.z;
    }
    template <std::floating_point T> constexpr quat_t<T> operator-(quat_t<T> a) {
        return {-a.w, -a.x, -a.y, -a.z};
    }
    template <std::floating_point T> constexpr vec<T, 4> operator*(quat_t<T> q, vec<T, 4> v) {
        auto r = rotate_unit(q, vec<T, 3>{v.x, v.y, v.z});
        return {r.x, r.y, r.z, v.w};
    }
    template <std::floating_point T> constexpr mat<T, 4> mat4_cast_unit(quat_t<T> q) {
        const auto m = mat3_cast_unit(q);
        return {vec<T, 4>{m[0], T(0)}, vec<T, 4>{m[1], T(0)},
                vec<T, 4>{m[2], T(0)}, vec<T, 4>{0, 0, 0, 1}};
    }
    template <std::floating_point T> constexpr quat_t<T> nlerp_unit(quat_t<T> a, quat_t<T> b, T t) {
        return normalize(a * (T(1) - t) + (detail::rotation_dot(a, b) < 0 ? -b : b) * t);
    }
    template <std::floating_point T> constexpr vec<T, 3> project_onto(vec<T, 3> a, vec<T, 3> b) {
        return b * (dot(a, b) / dot(b, b));
    }
    template <std::floating_point T> constexpr vec<T, 3> reject_from(vec<T, 3> a, vec<T, 3> b) {
        return a - project_onto(a, b);
    }
    template <std::floating_point T> constexpr T triangle_area(vec<T, 3> a, vec<T, 3> b, vec<T, 3> c) {
        return length(cross(b - a, c - a)) / T(2);
    }
    template <std::floating_point T>
    constexpr vec<T, 3> barycentric(vec<T, 3> a, vec<T, 3> b, vec<T, 3> c, vec<T, 3> p) {
        auto u = b - a, v = c - a, w = p - a;
        T uu = dot(u, u), uv = dot(u, v), vv = dot(v, v), wu = dot(w, u), wv = dot(w, v), d = uu * vv - uv * uv;
        T y = (vv * wu - uv * wv) / d, z = (uu * wv - uv * wu) / d;
        return {T(1) - y - z, y, z};
    } // nondegenerate triangle
    // Explicit GPU serialization layouts. Never reinterpret_cast vec3 arrays as padded GPU arrays.
    struct alignas(16) gpu_vec3_f32 {
        float x, y, z, pad;
    };
    constexpr gpu_vec3_f32 to_gpu_vec3(vec3 v) {
        return {v.x, v.y, v.z, 0};
    }
    struct alignas(16) gpu_mat3_f32 {
        std::array<gpu_vec3_f32, 3> columns;
    };
    constexpr gpu_mat3_f32 to_gpu_mat3(mat3 m) {
        return {{to_gpu_vec3(m[0]), to_gpu_vec3(m[1]), to_gpu_vec3(m[2])}};
    }
    static_assert(sizeof(gpu_vec3_f32) == 16 && sizeof(gpu_mat3_f32) == 48);
} // namespace te::math

namespace te::math {
    using dmat2x2 = dmat2;
    using dmat2x3 = mat<double, 2, 3>;
    using dmat2x4 = mat<double, 2, 4>;
    using dmat3x2 = mat<double, 3, 2>;
    using dmat3x3 = dmat3;
    using dmat3x4 = mat<double, 3, 4>;
    using dmat4x2 = mat<double, 4, 2>;
    using dmat4x3 = mat<double, 4, 3>;
    using dmat4x4 = dmat4;
    template <std::floating_point T> constexpr T radians(T d) {
        return d * (std::numbers::pi_v<T> / T(180));
    }
    template <std::floating_point T> constexpr T degrees(T r) {
        return r * (T(180) / std::numbers::pi_v<T>);
    }
    template <scalar T> constexpr T saturate(T x) {
        return std::clamp(x, T(0), T(1));
    }
    template <std::floating_point T> constexpr T fract(T x) {
        return x - std::floor(x);
    }
    template <std::floating_point T> constexpr T mod(T x, T y) {
        return x - y * std::floor(x / y);
    }
    template <std::floating_point T> constexpr T mix(T a, T b, T t) {
        return a * (T(1) - t) + b * t;
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> normalize_or(vec<T, N> v, vec<T, N> fallback) {
        auto n = try_normalize(v);
        return n ? *n : fallback;
    }
    template <std::floating_point T> constexpr vec<T, 2> rotate(vec<T, 2> v, T radians) {
        T s = std::sin(radians), c = std::cos(radians);
        return {v.x * c - v.y * s, v.x * s + v.y * c};
    }
    template <std::floating_point T> constexpr T oriented_angle_unit(vec<T, 2> a, vec<T, 2> b) {
        return std::atan2(a.x * b.y - a.y * b.x, dot(a, b));
    }
    template <std::floating_point T> constexpr T oriented_angle_unit(vec<T, 3> a, vec<T, 3> b, vec<T, 3> axis) {
        return std::atan2(dot(axis, cross(a, b)), dot(a, b));
    } // a,b perpendicular to unit axis
    // Plane uses dot(normal,p)+offset >= 0 for inside. No implicit normalization.
    template <std::floating_point T> struct plane {
        vec<T, 3> normal{};
        T offset{};
        constexpr T evaluate(vec<T, 3> p) const {
            return dot(normal, p) + offset;
        }
    };
    template <std::floating_point T> struct frustum {
        std::array<plane<T>, 6> planes{};
        constexpr bool contains(vec<T, 3> p) const {
            for (auto f : planes)
                if (f.evaluate(p) < 0)
                    return false;
            return true;
        }
        constexpr bool overlaps(aabb<T> b) const {
            for (auto f : planes) {
                auto p = generate<T, 3>([&](auto i) { return f.normal[i] >= 0 ? b.max[i] : b.min[i]; });
                if (f.evaluate(p) < 0)
                    return false;
            }
            return true;
        }
    };
    template <std::floating_point T> constexpr frustum<T> frustum_from_zo(const mat<T, 4>& m) {
        auto row = [&](std::size_t i) { return vec<T, 4>{m[0][i], m[1][i], m[2][i], m[3][i]}; };
        auto a = row(0), b = row(1), c = row(2), d = row(3);
        auto make = [](vec<T, 4> v) { return plane<T>{{v.x, v.y, v.z}, v.w}; };
        return {{make(d + a), make(d - a), make(d + b), make(d - b), make(c), make(d - c)}};
    }
    template <std::floating_point T> constexpr aabb<T> transform_bounds(const affine3<T>& m, aabb<T> b) {
        auto center = b.min * T(.5) + b.max * T(.5), extent = b.max * T(.5) - b.min * T(.5);
        auto p = m.point(center);
        auto e = abs(m.linear[0]) * extent.x + abs(m.linear[1]) * extent.y + abs(m.linear[2]) * extent.z;
        return {p - e, p + e};
    }
    template <std::floating_point T> struct triangle_hit {
        T distance, u, v;
    };
    // Moller-Trumbore, two-sided; caller controls determinant tolerance for scene scale.
    template <std::floating_point T>
    constexpr std::optional<triangle_hit<T>> intersect_triangle(ray<T> r, vec<T, 3> a, vec<T, 3> b, vec<T, 3> c,
                                                                T epsilon, T tmin = 0,
                                                                T tmax = std::numeric_limits<T>::infinity()) {
        auto e1 = b - a, e2 = c - a, p = cross(r.direction, e2);
        T det = dot(e1, p);
        if (std::abs(det) <= epsilon)
            return {};
        T inv = 1 / det;
        auto s = r.origin - a;
        T u = dot(s, p) * inv;
        if (u < 0 || u > 1)
            return {};
        auto q = cross(s, e1);
        T v = dot(r.direction, q) * inv;
        if (v < 0 || u + v > 1)
            return {};
        T d = dot(e2, q) * inv;
        if (d < tmin || d > tmax)
            return {};
        return triangle_hit<T>{d, u, v};
    }
} // namespace te::math

namespace te::math {
    // Value conversion; do not pretend adjacent named scalar members form an array.
    template <scalar T, std::size_t N> constexpr std::array<T, N> to_array(const vec<T, N>& v) noexcept {
        std::array<T, N> out{};
        for (std::size_t i = 0; i < N; ++i)
            out[i] = v[i];
        return out;
    }
    template <scalar T, std::size_t N>
        requires small_dimension<N>
    constexpr vec<T, N> from_array(const std::array<T, N>& a) noexcept {
        return vec<T, N>(a);
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr std::array<T, C * R> to_array(const mat<T, C, R>& m) noexcept {
        std::array<T, C * R> out{};
        for (std::size_t c = 0; c < C; ++c)
            for (std::size_t r = 0; r < R; ++r)
                out[c * R + r] = m[c][r];
        return out;
    }
    template <scalar T, std::size_t C, std::size_t R = C>
    constexpr mat<T, C, R> matrix_from_array(const std::array<T, C * R>& a) noexcept {
        mat<T, C, R> out{};
        for (std::size_t c = 0; c < C; ++c)
            for (std::size_t r = 0; r < R; ++r)
                out[c][r] = a[c * R + r];
        return out;
    }

    // Optional union view. The active member is position on construction.
    // Reading individual color/texcoord scalars at runtime is allowed by the
    // common-initial-sequence rule. Do not write inactive members or read/copy
    // whole inactive structs. In constant evaluation use position only.
    template <scalar T, std::size_t N>
        requires small_dimension<N>
    union vec_union;
    template <scalar T> union vec_union<T, 1> {
        struct position_type {
            T x;
        };
        struct color_type {
            T r;
        };
        struct texcoord_type {
            T s;
        };
        position_type position;
        color_type color;
        texcoord_type texcoord;
        constexpr vec_union() noexcept : position{} {}
        constexpr explicit vec_union(const vec<T, 1>& v) noexcept : position{v.x} {}
        constexpr vec<T, 1> to_vec() const noexcept {
            return vec<T, 1>(position.x);
        }
    };
    template <scalar T> union vec_union<T, 2> {
        struct position_type {
            T x, y;
        };
        struct color_type {
            T r, g;
        };
        struct texcoord_type {
            T s, t;
        };
        position_type position;
        color_type color;
        texcoord_type texcoord;
        constexpr vec_union() noexcept : position{} {}
        constexpr explicit vec_union(const vec<T, 2>& v) noexcept : position{v.x, v.y} {}
        constexpr vec<T, 2> to_vec() const noexcept {
            return {position.x, position.y};
        }
    };
    template <scalar T> union vec_union<T, 3> {
        struct position_type {
            T x, y, z;
        };
        struct color_type {
            T r, g, b;
        };
        struct texcoord_type {
            T s, t, p;
        };
        position_type position;
        color_type color;
        texcoord_type texcoord;
        constexpr vec_union() noexcept : position{} {}
        constexpr explicit vec_union(const vec<T, 3>& v) noexcept : position{v.x, v.y, v.z} {}
        constexpr vec<T, 3> to_vec() const noexcept {
            return {position.x, position.y, position.z};
        }
    };
    template <scalar T> union vec_union<T, 4> {
        struct position_type {
            T x, y, z, w;
        };
        struct color_type {
            T r, g, b, a;
        };
        struct texcoord_type {
            T s, t, p, q;
        };
        position_type position;
        color_type color;
        texcoord_type texcoord;
        constexpr vec_union() noexcept : position{} {}
        constexpr explicit vec_union(const vec<T, 4>& v) noexcept : position{v.x, v.y, v.z, v.w} {}
        constexpr vec<T, 4> to_vec() const noexcept {
            return {position.x, position.y, position.z, position.w};
        }
    };
    template <scalar T, std::size_t N>
        requires small_dimension<N>
    constexpr vec_union<T, N> as_union(const vec<T, N>& v) noexcept {
        return vec_union<T, N>(v);
    }
    using vec1_union = vec_union<float, 1>;
    using vec2_union = vec_union<float, 2>;
    using vec3_union = vec_union<float, 3>;
    using vec4_union = vec_union<float, 4>;
} // namespace te::math

#include <bit>
namespace te::math {
    // Structure-of-arrays view: no allocation or ownership, each plane is contiguous.
    // Output planes must be disjoint; input planes may alias only for exact in-place
    // operation in the corresponding plane. No cross-plane or partial overlap.
    template <class T, std::size_t N>
        requires(scalar<std::remove_const_t<T>> && small_dimension<N>)
    struct soa_view {
        std::array<std::span<T>, N> planes{};
        constexpr std::size_t size() const noexcept {
            return planes[0].size();
        }
        constexpr bool valid() const noexcept {
            for (auto p : planes)
                if (p.size() != size())
                    return false;
            return true;
        }
    };
    template <scalar T, std::size_t N>
    constexpr bool multiply_add(soa_view<const T, N> a, soa_view<const T, N> b, soa_view<const T, N> c,
                                soa_view<T, N> out) noexcept {
        if (!a.valid() || !b.valid() || !c.valid() || !out.valid() || a.size() != out.size() ||
            b.size() != out.size() || c.size() != out.size())
            return false;
        for (std::size_t k = 0; k < N; ++k) {
            auto x = a.planes[k], y = b.planes[k], z = c.planes[k], o = out.planes[k];
            for (std::size_t i = 0; i < o.size(); ++i)
                o[i] = T(detail::arithmetic_operand(x[i]) * detail::arithmetic_operand(y[i]) +
                         detail::arithmetic_operand(z[i]));
        }
        return true;
    }
} // namespace te::math

namespace te::math {
// GLSL-style component functions; standard library elementary functions,
// no lower-precision substitutions. Default floating contract is normal C++.
#define TM_COMPONENT(fn)                                                                                               \
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fn(vec<T, N> a) {                              \
        return generate<T, N>([&](auto i) { return std::fn(a[i]); });                                                  \
    }
    TM_COMPONENT(sinh)
    TM_COMPONENT(cosh) TM_COMPONENT(tanh) TM_COMPONENT(asinh) TM_COMPONENT(acosh) TM_COMPONENT(atanh)
        TM_COMPONENT(expm1) TM_COMPONENT(log1p) TM_COMPONENT(cbrt)
#undef TM_COMPONENT
        // GLSL roundEven, independent of the current rounding mode for finite values.
        template <std::floating_point T>
        constexpr T round_even(T x) {
        if (!std::isfinite(x) || x == T(0))
            return x;
        T a = std::abs(x), i = std::floor(a), f = a - i;
        if (f > T(.5) || (f == T(.5) && std::fmod(i, T(2)) != T(0)))
            i += T(1);
        return std::copysign(i, x);
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> round_even(vec<T, N> a) {
        return generate<T, N>([&](auto i) { return round_even(a[i]); });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> sign(vec<T, N> a) {
        return generate<T, N>([&](auto i) {
            if constexpr (std::unsigned_integral<T>)
                return T(a[i] > 0);
            else
                return T((a[i] > 0) - (a[i] < 0));
        });
    }
    template <std::floating_point T, std::size_t N> constexpr mask<N> isnan(vec<T, N> a) {
        mask<N> r{};
        for (std::size_t i = 0; i < N; ++i)
            r[i] = std::isnan(a[i]);
        return r;
    }
    template <std::floating_point T, std::size_t N> constexpr mask<N> isinf(vec<T, N> a) {
        mask<N> r{};
        for (std::size_t i = 0; i < N; ++i)
            r[i] = std::isinf(a[i]);
        return r;
    }
    template <std::size_t N> constexpr mask<N> not_(mask<N> a) {
        for (auto& x : a)
            x = !x;
        return a;
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> clamp(vec<T, N> a, vec<T, N> lo, vec<T, N> hi) {
        return generate<T, N>([&](auto i) { return std::clamp(a[i], lo[i], hi[i]); });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> min(vec<T, N> a, std::type_identity_t<T> b) {
        return min(a, vec<T, N>(b));
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> max(vec<T, N> a, std::type_identity_t<T> b) {
        return max(a, vec<T, N>(b));
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> modf(vec<T, N> a, vec<T, N>& whole) {
        return generate<T, N>([&](auto i) { return std::modf(a[i], &whole[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> frexp(vec<T, N> a, vec<int, N>& exponent) {
        return generate<T, N>([&](auto i) { return std::frexp(a[i], &exponent[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> ldexp(vec<T, N> a, vec<int, N> exponent) {
        return generate<T, N>([&](auto i) { return std::ldexp(a[i], exponent[i]); });
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> refract(vec<T, N> i, vec<T, N> n, std::type_identity_t<T> eta) {
        return refract_unit(i, n, eta);
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> mix(vec<T, N> a, vec<T, N> b, mask<N> m) {
        return select(m, b, a);
    }
    // Conventional GLSL scalar-broadcast overloads.
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> step(std::type_identity_t<T> edge, vec<T, N> x) {
        return step(vec<T, N>(edge), x);
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> smoothstep(std::type_identity_t<T> a, std::type_identity_t<T> b, vec<T, N> x) {
        return smoothstep(vec<T, N>(a), vec<T, N>(b), x);
    }
    // Robust norm API; unlike length, no normal-range precondition.
    template <std::floating_point T, std::size_t N> constexpr T hypot(vec<T, N> a) {
        return length_robust(a);
    }
    // Fixed-size broadcast, no allocation; matrix fill is not diagonal construction.
    template <scalar T, std::size_t N> constexpr void fill(vec<T, N>& v, std::type_identity_t<T> x) noexcept {
        v = vec<T, N>(x);
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr void fill(mat<T, C, R>& m, std::type_identity_t<T> x) noexcept {
        m.col.fill(vec<T, R>(x));
    }
} // namespace te::math

namespace te::math::research {
    // Perminov cn122 tensor, Sidebottom's 55-addition schedule (arXiv:2610.27451, Appendix A).
    // Algebraically exact; floating-point rounding and range differ from ordinary multiplication.
    // Signed integer inputs require all intermediates to be representable.
    template <scalar T> constexpr mat<T, 3> multiply_rank23(const mat<T, 3>& a, const mat<T, 3>& b) {
        const T a11 = a[0][0], a12 = a[1][0], a13 = a[2][0], a21 = a[0][1], a22 = a[1][1], a23 = a[2][1], a31 = a[0][2],
                a32 = a[1][2], a33 = a[2][2];
        const T b11 = b[0][0], b12 = b[1][0], b13 = b[2][0], b21 = b[0][1], b22 = b[1][1], b23 = b[2][1], b31 = b[0][2],
                b32 = b[1][2], b33 = b[2][2];
        const T A0 = a13 - a23, A1 = a11 - A0, A2 = a12 + A1, A3 = A2 - a23, A4 = A2 - a22, A5 = a33 + A3,
                A6 = A5 - a12, A7 = A4 - a21, A8 = a31 + A7, A9 = a32 + A8, A10 = A5 - a32, A11 = a21 - a31,
                A12 = A1 - A11;
        const T B0 = b13 + b33, B1 = b11 + b31, B2 = b11 - b21, B3 = b11 + b13, B4 = b23 + b33, B5 = b13 + B2,
                B6 = B2 - B4, B7 = B5 - b23, B8 = b32 + B1, B9 = b12 + B8, B10 = B8 - B6, B11 = b22 + B10,
                B12 = B10 - b21, B13 = B12 - b23;
        const T M1 = A2 * B10, M2 = A8 * B5, M3 = a11 * B0, M4 = a32 * b22, M5 = a11 * B9, M6 = A6 * B4, M7 = A10 * b23,
                M8 = a33 * b31, M9 = A9 * b21, M10 = A1 * B6, M11 = a33 * b32, M12 = A3 * B13, M13 = a23 * b32,
                M14 = A7 * B3, M15 = a21 * b12, M16 = a31 * b12, M17 = a31 * b13, M18 = A0 * B1, M19 = A5 * B12,
                M20 = A12 * B2, M21 = a12 * B11, M22 = a22 * b22, M23 = A4 * B7;
        const T C0 = M6 - M19, C1 = C0 + M11, C2 = M8 + C1, C3 = -M12 - C2, C4 = -M17 - C3, C5 = M2 + C4, C6 = M1 - M13,
                C7 = C6 + M10, C8 = -M14 - M12, C9 = C8 + C5, C10 = M18 + C7, C11 = C2 + C10, C12 = M5 + M21,
                C13 = C12 - C10, C14 = M3 + C3, C15 = C7 - M20, C16 = C15 + C9, C17 = M15 + M22, C18 = C17 + M13,
                C19 = M23 - C5, C20 = C19 - M10, C21 = C20 + M20, C22 = M9 - C1, C23 = C22 + C9, C24 = M4 + M16,
                C25 = C24 + M11, C26 = M6 - M7, C27 = C26 - C4;
        return {vec<T, 3>{C11, C16, C23}, vec<T, 3>{C13, C18, C25}, vec<T, 3>{C14, C21, C27}};
    }
    // Exhaustive basis-pair verification proves the bilinear coefficient identity over integers.
    consteval bool rank23_certificate() {
        for (std::size_t i = 0; i < 9; ++i)
            for (std::size_t j = 0; j < 9; ++j) {
                mat<int, 3> a{}, b{};
                a[i / 3][i % 3] = 1;
                b[j / 3][j % 3] = 1;
                auto c = multiply_rank23(a, b);
                auto r = a * b;
                for (std::size_t k = 0; k < 9; ++k)
                    if (c[k / 3][k % 3] != r[k / 3][k % 3])
                        return false;
            }
        return true;
    }
} // namespace te::math::research

namespace te::math {
    // Kahan's compensated difference of products. Assumes finite normal-range intermediates.
    // J. Jeannerod, N. Louvet, J.-M. Muller, Further analysis of Kahan's algorithm (2013).
    template <std::floating_point T> constexpr T difference_of_products(T a, T b, T c, T d) {
        T cd = c * d;
        return std::fma(a, b, -cd) + std::fma(-c, d, cd);
    }
    template <std::floating_point T> constexpr vec<T, 3> cross_accurate(vec<T, 3> a, vec<T, 3> b) {
        return {difference_of_products(a.y, b.z, a.z, b.y), difference_of_products(a.z, b.x, a.x, b.z),
                difference_of_products(a.x, b.y, a.y, b.x)};
    }
    // Unit endpoints; shortest arc. Cache invariant trigonometric terms for repeated samples.
    // Same interpolation formula as SLERP, not a polynomial approximation.
    template <std::floating_point T> class slerp_segment {
        quat_t<T> a_, b_;
        T theta_{}, inv_sin_{};
        bool linear_{};

      public:
        constexpr slerp_segment(quat_t<T> a, quat_t<T> b) : a_(a), b_(b) {
            T d = detail::rotation_dot(a, b);
            if (d < T(0)) {
                b_ = -b_;
                d = -d;
            }
            d = std::clamp(d, T(0), T(1));
            linear_ = d >= T(1) - T(4) * std::numeric_limits<T>::epsilon();
            if (!linear_) {
                theta_ = std::acos(d);
                inv_sin_ = T(1) / std::sin(theta_);
            }
        }
        constexpr quat_t<T> operator()(T t) const {
            if (t == T(0))
                return a_;
            if (t == T(1))
                return b_;
            if (linear_)
                return normalize(a_ * (T(1) - t) + b_ * t);
            return (a_ * std::sin((T(1) - t) * theta_) + b_ * std::sin(t * theta_)) * inv_sin_;
        }
    };
    // Eberly's Chebyshev-ratio approximation, unit endpoints and t in [0,1].
    // Deliberately separate from the default, trigonometric slerp.
    namespace detail {
        template <unsigned D, std::floating_point T>
            requires(D >= 1 && D <= 16)
        constexpr T slerp_ratio(T t, T y) {
            constexpr long double u[] = {1.514965656L, 1.641017995L, 1.712488078L, 1.759354503L,
                                         1.792705476L, 1.817747963L, 1.837287297L, 1.852980514L,
                                         1.865873911L, 1.876662670L, 1.885827695L, 1.893712749L,
                                         1.900570353L, 1.906590328L, 1.911918203L, 1.916667481L};
            T term = t, sum = t, tt = t * t;
            for (unsigned i = 1; i <= D; ++i) {
                T a = (i == D ? T(u[D - 1]) : T(1)) / T(i * (2 * i + 1));
                term *= (T(i * i) * a - a * tt) * y;
                sum += term;
            }
            return sum;
        }
    } // namespace detail
    template <unsigned D = 12, std::floating_point T>
        requires(D >= 1 && D <= 16)
    constexpr quat_t<T> slerp_approx(quat_t<T> a, quat_t<T> b, T t) {
        T d = detail::rotation_dot(a, b);
        if (d < T(0))
            b = -b;
        T y = T(1) - std::min(std::abs(d), T(1));
        if (t == T(0))
            return a;
        if (t == T(1))
            return b;
        return a * detail::slerp_ratio<D>(T(1) - t, y) + b * detail::slerp_ratio<D>(t, y);
    }
    // Explicit FMA kernel: one rounding per fused operation. No reassociation flags.
    // Hardware FMA is strongly recommended; otherwise the standard library may be slower.
    template <std::floating_point T> constexpr mat<T, 4> multiply_fused(const mat<T, 4>& a, const mat<T, 4>& b) {
        const auto col = [&](const vec<T, 4>& v) {
            return fma(a[3], vec<T, 4>(v.w), fma(a[2], vec<T, 4>(v.z), fma(a[1], vec<T, 4>(v.y), a[0] * v.x)));
        };
        return {col(b[0]), col(b[1]), col(b[2]), col(b[3])};
    }
    // Cache matrix for repeated rotations by the same unit quaternion.
    template <std::floating_point T> class rotation_cache {
        mat<T, 3> m_;

      public:
        constexpr explicit rotation_cache(quat_t<T> q) : m_(mat3_cast_unit(q)) {}
        constexpr vec<T, 3> operator()(vec<T, 3> v) const {
            return m_ * v;
        }
        constexpr const mat<T, 3>& matrix() const noexcept {
            return m_;
        }
    };
    // Cached slab intersection (Smits/Barnes family). Finite ray, ordered finite box.
    // Zero and subnormal directions retain a division fallback, avoiding 0*infinity.
    template <std::floating_point T> class ray_cache {
        ray<T> ray_;
        vec<T, 3> inv_{};
        std::array<bool, 3> reciprocal_ok_{};

      public:
        constexpr explicit ray_cache(ray<T> r) : ray_(r) {
            for (std::size_t k = 0; k < 3; ++k) {
                T d = r.direction[k];
                if (d != 0 && std::abs(d) >= T(1) / std::numeric_limits<T>::max()) {
                    inv_[k] = T(1) / d;
                    reciprocal_ok_[k] = std::isfinite(inv_[k]);
                }
            }
        }
        constexpr std::optional<std::pair<T, T>> intersect(aabb<T> b, T lo = 0,
                                                           T hi = std::numeric_limits<T>::infinity()) const {
            if (lo > hi)
                return {};
            for (std::size_t k = 0; k < 3; ++k) {
                T d = ray_.direction[k], p = ray_.origin[k];
                if (d == 0) {
                    if (p < b.min[k] || p > b.max[k])
                        return {};
                    continue;
                }
                T a = b.min[k] - p, z = b.max[k] - p;
                if (reciprocal_ok_[k]) {
                    a *= inv_[k];
                    z *= inv_[k];
                } else {
                    a /= d;
                    z /= d;
                }
                if (a > z)
                    std::swap(a, z);
                lo = std::max(lo, a);
                hi = std::min(hi, z);
                if (lo > hi)
                    return {};
            }
            return std::pair{lo, hi};
        }
    };
} // namespace te::math
