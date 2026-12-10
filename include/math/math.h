#pragma once

#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <limits>
#include <numbers>
#include <optional>
#include <ranges>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

#if defined(__GNUC__) || defined(__clang__)
#define TE_MATH_HOT_INLINE [[gnu::always_inline]]
#elif defined(_MSC_VER)
#define TE_MATH_HOT_INLINE __forceinline
#else
#define TE_MATH_HOT_INLINE
#endif

namespace te::math {
    template <class T>
    concept scalar = std::is_arithmetic_v<T> && !std::same_as<T, bool>;
    namespace detail {
        // Narrow unsigned integers otherwise promote to signed int on common targets.
        // Force unsigned arithmetic so modulo-2^width semantics do not invoke UB.
        template <scalar T> TE_MATH_HOT_INLINE constexpr auto arithmetic_operand(T x) noexcept {
            if constexpr (std::unsigned_integral<T> && sizeof(T) < sizeof(unsigned int))
                return static_cast<unsigned int>(x);
            else
                return x;
        }
        template <scalar T> TE_MATH_HOT_INLINE constexpr T product(T a, T b) noexcept {
            return T(arithmetic_operand(a) * arithmetic_operand(b));
        }
        template <scalar T> TE_MATH_HOT_INLINE constexpr T sum(T a, T b) noexcept {
            return T(arithmetic_operand(a) + arithmetic_operand(b));
        }
    }
    template <std::size_t N>
    concept small_dimension = (N >= 2 && N <= 4);
    template <scalar T, std::size_t N>
        requires(N >= 2)
    struct vec {
        std::array<T, N> values{};
        constexpr vec() noexcept = default;
        constexpr explicit vec(T value) noexcept { values.fill(value); }
        constexpr explicit vec(std::array<T, N> v) noexcept : values(v) {}
        template <class... U>
            requires(sizeof...(U) == N && (std::convertible_to<U, T> && ...))
        constexpr vec(U... v) noexcept : values{static_cast<T>(v)...} {}
        template <scalar U, std::size_t M>
            requires(M >= N)
        constexpr explicit vec(const vec<U, M>& v) noexcept {
            for (std::size_t i = 0; i < N; ++i)
                values[i] = static_cast<T>(v[i]);
        }
        template <scalar U, std::size_t M = N> requires(M >= 2)
        TE_MATH_HOT_INLINE constexpr vec<U, M> cast() const noexcept {
            vec<U, M> result{};
            for (std::size_t i = 0; i < std::min(std::size_t(N), M); ++i)
                result[i] = static_cast<U>((*this)[i]);
            return result;
        }
        TE_MATH_HOT_INLINE constexpr T& operator[](std::size_t i) noexcept {
            assert(i < N);
            return values[i];
        }
        TE_MATH_HOT_INLINE constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < N);
            return values[i];
        }
    };
    template <scalar T> struct vec<T, 2> {
        union {
            struct { T x, y; };
            struct { T r, g; };
            struct { T s, t; };
        };
        constexpr vec() noexcept : x{}, y{} {}
        constexpr explicit vec(T s) noexcept : x(s), y(s) {}
        constexpr vec(T x_, T y_) noexcept : x(x_), y(y_) {}
        template <scalar U>
        constexpr explicit vec(const vec<U, 2>& v) noexcept : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}
        template <scalar U, std::size_t M>
            requires(M > 2 && M <= 4)
        constexpr explicit vec(const vec<U, M>& v) noexcept : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)) {}
        template <scalar U, std::size_t M>
            requires(M > 4)
        constexpr explicit vec(const vec<U, M>& v) noexcept : x(static_cast<T>(v[0])), y(static_cast<T>(v[1])) {}
        template <scalar U, std::size_t M = 2> requires(M >= 2)
        TE_MATH_HOT_INLINE constexpr vec<U, M> cast() const noexcept {
            if constexpr (M == 2) return {static_cast<U>(x), static_cast<U>(y)};
            else if constexpr (M == 3) return {static_cast<U>(x), static_cast<U>(y), U(0)};
            else if constexpr (M == 4) return {static_cast<U>(x), static_cast<U>(y), U(0), U(0)};
            else {
            vec<U, M> result{};
            for (std::size_t i = 0; i < std::min(std::size_t(2), M); ++i)
                result[i] = static_cast<U>((*this)[i]);
            return result;
            }
        }
        TE_MATH_HOT_INLINE constexpr T& operator[](std::size_t i) noexcept {
            assert(i < 2);
            return i == 0 ? x : y;
        }
        TE_MATH_HOT_INLINE constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < 2);
            return i == 0 ? x : y;
        }
        constexpr explicit vec(std::array<T, 2> v) noexcept : x(v[0]), y(v[1]) {}
    };
    template <scalar T> struct vec<T, 3> {
        union {
            struct { T x, y, z; };
            struct { T r, g, b; };
            struct { T s, t, p; };
        };
        constexpr vec() noexcept : x{}, y{}, z{} {}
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
        template <scalar U, std::size_t M>
            requires(M > 4)
        constexpr explicit vec(const vec<U, M>& v) noexcept : x(static_cast<T>(v[0])), y(static_cast<T>(v[1])), z(static_cast<T>(v[2])) {}
        template <scalar U, std::size_t M = 3> requires(M >= 2)
        TE_MATH_HOT_INLINE constexpr vec<U, M> cast() const noexcept {
            if constexpr (M == 2) return {static_cast<U>(x), static_cast<U>(y)};
            else if constexpr (M == 3) return {static_cast<U>(x), static_cast<U>(y), static_cast<U>(z)};
            else if constexpr (M == 4) return {static_cast<U>(x), static_cast<U>(y), static_cast<U>(z), U(0)};
            else {
            vec<U, M> result{};
            for (std::size_t i = 0; i < std::min(std::size_t(3), M); ++i)
                result[i] = static_cast<U>((*this)[i]);
            return result;
            }
        }
        TE_MATH_HOT_INLINE constexpr T& operator[](std::size_t i) noexcept {
            assert(i < 3);
            return i == 0 ? x : i == 1 ? y : z;
        }
        TE_MATH_HOT_INLINE constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < 3);
            return i == 0 ? x : i == 1 ? y : z;
        }
        constexpr explicit vec(std::array<T, 3> v) noexcept : x(v[0]), y(v[1]), z(v[2]) {}
    };
    template <scalar T> struct vec<T, 4> {
        union {
            struct { T x, y, z, w; };
            struct { T r, g, b, a; };
            struct { T s, t, p, q; };
        };
        constexpr vec() noexcept : x{}, y{}, z{}, w{} {}
        constexpr explicit vec(T s) noexcept : x(s), y(s), z(s), w(s) {}
        constexpr vec(T x_, T y_, T z_, T w_) noexcept : x(x_), y(y_), z(z_), w(w_) {}
        constexpr vec(vec<T, 3> v, T w_) noexcept : x(v.x), y(v.y), z(v.z), w(w_) {}
        constexpr vec(vec<T, 2> a, vec<T, 2> b) noexcept : x(a.x), y(a.y), z(b.x), w(b.y) {}
        template <scalar U>
        constexpr explicit vec(const vec<U, 4>& v) noexcept
            : x(static_cast<T>(v.x)), y(static_cast<T>(v.y)), z(static_cast<T>(v.z)), w(static_cast<T>(v.w)) {}
        template <scalar U, std::size_t M>
            requires(M > 4)
        constexpr explicit vec(const vec<U, M>& v) noexcept : x(static_cast<T>(v[0])), y(static_cast<T>(v[1])), z(static_cast<T>(v[2])), w(static_cast<T>(v[3])) {}
        template <scalar U, std::size_t M = 4> requires(M >= 2)
        TE_MATH_HOT_INLINE constexpr vec<U, M> cast() const noexcept {
            if constexpr (M == 2) return {static_cast<U>(x), static_cast<U>(y)};
            else if constexpr (M == 3) return {static_cast<U>(x), static_cast<U>(y), static_cast<U>(z)};
            else if constexpr (M == 4) return {static_cast<U>(x), static_cast<U>(y), static_cast<U>(z), static_cast<U>(w)};
            else {
            vec<U, M> result{};
            for (std::size_t i = 0; i < std::min(std::size_t(4), M); ++i)
                result[i] = static_cast<U>((*this)[i]);
            return result;
            }
        }
        TE_MATH_HOT_INLINE constexpr T& operator[](std::size_t i) noexcept {
            assert(i < 4);
            return i == 0 ? x : i == 1 ? y : i == 2 ? z : w;
        }
        TE_MATH_HOT_INLINE constexpr const T& operator[](std::size_t i) const noexcept {
            assert(i < 4);
            return i == 0 ? x : i == 1 ? y : i == 2 ? z : w;
        }
        constexpr explicit vec(std::array<T, 4> v) noexcept : x(v[0]), y(v[1]), z(v[2]), w(v[3]) {}
    };
    template <scalar T, std::size_t N> requires(N >= 2)
    using vector = vec<T, N>;
    template <scalar T = float> using vec2 = vec<T, 2>;
    template <scalar T = float> using vec3 = vec<T, 3>;
    template <scalar T = float> using vec4 = vec<T, 4>;
    using vec2f = vec<float, 2>;
    using vec2d = vec<double, 2>;
    using vec2b = vec<std::int8_t, 2>;
    using vec2ub = vec<std::uint8_t, 2>;
    using vec2s = vec<std::int16_t, 2>;
    using vec2us = vec<std::uint16_t, 2>;
    using vec2i = vec<std::int32_t, 2>;
    using vec2ui = vec<std::uint32_t, 2>;
    using vec2l = vec<std::int64_t, 2>;
    using vec2ul = vec<std::uint64_t, 2>;
    using vec2ld = vec<long double, 2>;
    using vec3f = vec<float, 3>;
    using vec3d = vec<double, 3>;
    using vec3b = vec<std::int8_t, 3>;
    using vec3ub = vec<std::uint8_t, 3>;
    using vec3s = vec<std::int16_t, 3>;
    using vec3us = vec<std::uint16_t, 3>;
    using vec3i = vec<std::int32_t, 3>;
    using vec3ui = vec<std::uint32_t, 3>;
    using vec3l = vec<std::int64_t, 3>;
    using vec3ul = vec<std::uint64_t, 3>;
    using vec3ld = vec<long double, 3>;
    using vec4f = vec<float, 4>;
    using vec4d = vec<double, 4>;
    using vec4b = vec<std::int8_t, 4>;
    using vec4ub = vec<std::uint8_t, 4>;
    using vec4s = vec<std::int16_t, 4>;
    using vec4us = vec<std::uint16_t, 4>;
    using vec4i = vec<std::int32_t, 4>;
    using vec4ui = vec<std::uint32_t, 4>;
    using vec4l = vec<std::int64_t, 4>;
    using vec4ul = vec<std::uint64_t, 4>;
    using vec4ld = vec<long double, 4>;
    template <scalar T, std::size_t N, class F> TE_MATH_HOT_INLINE constexpr vec<T, N> generate(F f) {
        if constexpr (N == 2) return vec<T,N>{T(f(0)),T(f(1))};
        else if constexpr (N == 3) return vec<T,N>{T(f(0)),T(f(1)),T(f(2))};
        else if constexpr (N == 4) return vec<T,N>{T(f(0)),T(f(1)),T(f(2)),T(f(3))};
        else {
            vec<T, N> out{};
            for (std::size_t i = 0; i < N; ++i)
                out[i] = T(f(i));
            return out;
        }
    }
#define TE_MATH_VEC_OP(op)                                                                                             \
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator op(const vec<T, N>& a, const vec<T, N>& b) {       \
        return generate<T, N>(                                                                                         \
            [&](auto i) { return detail::arithmetic_operand(a[i]) op detail::arithmetic_operand(b[i]); });             \
    }                                                                                                                  \
    template <scalar T, std::size_t N>                                                                                 \
    TE_MATH_HOT_INLINE constexpr vec<T, N> operator op(const vec<T, N>& a, std::type_identity_t<T> b) {                                   \
        return generate<T, N>(                                                                                         \
            [&](auto i) { return detail::arithmetic_operand(a[i]) op detail::arithmetic_operand(b); });                \
    }                                                                                                                  \
    template <scalar T, std::size_t N>                                                                                 \
    TE_MATH_HOT_INLINE constexpr vec<T, N> operator op(std::type_identity_t<T> a, const vec<T, N>& b) {                                   \
        return generate<T, N>(                                                                                         \
            [&](auto i) { return detail::arithmetic_operand(a) op detail::arithmetic_operand(b[i]); });                \
    }
    TE_MATH_VEC_OP(+)
    TE_MATH_VEC_OP(-) TE_MATH_VEC_OP(*)
#undef TE_MATH_VEC_OP
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator/(const vec<T, N>& a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return a[i] / b[i]; });
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator/(const vec<T, N>& a, std::type_identity_t<T> b) {
        return generate<T, N>([&](auto i) { return a[i] / b; });
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator/(std::type_identity_t<T> a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return a / b[i]; });
    }

        template <scalar T, std::size_t N>
        TE_MATH_HOT_INLINE constexpr vec<T, N> operator-(const vec<T, N>& a) {
        return generate<T, N>([&](auto i) { return -a[i]; });
    }
    namespace detail {
        // For padding-free integer objects only, equality of value bits is
        // equivalent to component-wise equality. No pointer punning, no
        // overreads, no endian dependency. constexpr uses the field path.
        template<class V> inline constexpr bool packed_equality_available =
            std::is_trivially_copyable_v<V> && std::has_unique_object_representations_v<V> &&
            (sizeof(V)==2 || sizeof(V)==4 || sizeof(V)%8==0);
        template<class V> TE_MATH_HOT_INLINE constexpr bool packed_equality(const V& a,const V& b) noexcept {
            if constexpr(sizeof(V)==2) return std::bit_cast<std::uint16_t>(a)==std::bit_cast<std::uint16_t>(b);
            else if constexpr(sizeof(V)==4) return std::bit_cast<std::uint32_t>(a)==std::bit_cast<std::uint32_t>(b);
            else if constexpr(sizeof(V)==8) return std::bit_cast<std::uint64_t>(a)==std::bit_cast<std::uint64_t>(b);
            else {
                auto aa=std::bit_cast<std::array<std::uint64_t,sizeof(V)/8>>(a);
                auto bb=std::bit_cast<std::array<std::uint64_t,sizeof(V)/8>>(b);
                for(std::size_t i=0;i<aa.size();++i) if(aa[i]!=bb[i]) return false;
                return true;
            }
        }
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr bool operator==(const vec<T, N>& a, const vec<T, N>& b) {
        if constexpr (std::integral<T> && N==4 && sizeof(T)<=2 && detail::packed_equality_available<vec<T, N>>) {
            if (!std::is_constant_evaluated()) return detail::packed_equality(a,b);
        }
        if constexpr (N == 2) return a.x == b.x && a.y == b.y;
        else if constexpr (N == 3) return a.x == b.x && a.y == b.y && a.z == b.z;
        else if constexpr (N == 4) return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
        else {
            for (std::size_t i = 0; i < N; ++i)
                if (a[i] != b[i]) return false;
            return true;
        }
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr T dot(const vec<T, N>& a, const vec<T, N>& b) {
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
    template <scalar T> TE_MATH_HOT_INLINE constexpr vec<T, 3> cross(const vec<T, 3>& a, const vec<T, 3>& b) {
        auto diff = [](T x, T y, T z, T w) {
            return T(detail::arithmetic_operand(x) * detail::arithmetic_operand(y) -
                     detail::arithmetic_operand(z) * detail::arithmetic_operand(w));
        };
        return {diff(a.y, b.z, a.z, b.y), diff(a.z, b.x, a.x, b.z), diff(a.x, b.y, a.y, b.x)};
    }
    template <std::floating_point T, std::size_t N> constexpr bool finite(const vec<T, N>& a) {
        for (std::size_t i = 0; i < N; ++i)
            if (!std::isfinite(a[i]))
                return false;
        return true;
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T length_squared(const vec<T, N>& a) {
        return dot(a, a);
    }
    // A binary64 accumulator represents every square of a finite binary32 exactly,
    // including subnormals. Up to four terms cannot overflow/underflow binary64.
    namespace detail {
        template <std::size_t N> TE_MATH_HOT_INLINE constexpr double norm2_wide(const vec<float, N>& a) {
            if constexpr (N > 4) {
                double sum = 0;
                for (std::size_t i = 0; i < N; ++i) {
                    const double v = a[i];
                    sum += v * v;
                }
                return sum;
            } else {
            const double x = a.x;
            {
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
        }
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> normalize_unchecked(const vec<T, N>& a) {
        if constexpr (N == 3) {
            T inv = T(1) / std::sqrt((a.x * a.x + a.y * a.y) + a.z * a.z);
            return {a.x * inv, a.y * inv, a.z * inv};
        } else
            return a * (T(1) / std::sqrt(dot(a, a)));
    }
    template <std::floating_point T, std::size_t N> constexpr std::optional<vec<T, N>> try_normalize(const vec<T, N>& a) {
        if constexpr (std::same_as<T, float> && std::numeric_limits<float>::is_iec559 &&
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
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T length_unchecked(const vec<T, N>& a) {
        return std::sqrt(dot(a, a));
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T length_robust(const vec<T, N>& a) {
        if constexpr (std::same_as<T, float> && std::numeric_limits<float>::is_iec559 &&
                           std::numeric_limits<double>::digits >= 2 * std::numeric_limits<float>::digits &&
                           std::numeric_limits<double>::min_exponent <
                               2 * (std::numeric_limits<float>::min_exponent - std::numeric_limits<float>::digits) &&
                           std::numeric_limits<double>::max_exponent >
                               2 * std::numeric_limits<float>::max_exponent + 2) {
            const double d = detail::norm2_wide(a);
            if (d >= 0) [[likely]]
                return T(std::sqrt(d));
            for (std::size_t i = 0; i < N; ++i)
                if (std::isinf(a[i]))
                    return std::numeric_limits<T>::infinity();
            return std::numeric_limits<T>::quiet_NaN();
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
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> normalize(const vec<T, N>& a) {
        return normalize_unchecked(a);
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T length(const vec<T, N>& a) {
        return length_unchecked(a);
    }
    template <std::floating_point T, std::size_t N> constexpr T distance_robust(const vec<T, N>& a, const vec<T, N>& b) {
        if constexpr (std::same_as<T, float> &&
                      std::numeric_limits<double>::max_exponent > 2 * std::numeric_limits<float>::max_exponent + 4 &&
                      std::numeric_limits<double>::min_exponent <
                          2 * (std::numeric_limits<float>::min_exponent - std::numeric_limits<float>::digits)) {
            auto d = generate<double, N>([&](auto i) { return double(a[i]) - double(b[i]); });
            return T(length_robust(d));
        } else
            return length_robust(a - b);
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T distance(const vec<T, N>& a, const vec<T, N>& b) {
        return length(a - b);
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> reflect(const vec<T, N>& a, const vec<T, N>& n) {
        return a - (T(2) * dot(n, a)) * n;
    }
    template <std::floating_point T, std::size_t N>
    TE_MATH_HOT_INLINE constexpr vec<T, N> mix(const vec<T, N>& a, const vec<T, N>& b, T t) {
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
    template <scalar T, std::size_t C, std::size_t R = C>
        requires(C >= 2 && R >= 2)
    struct mat {
    private:
        template <std::size_t J, std::size_t I, scalar U, std::size_t D, std::size_t S>
        TE_MATH_HOT_INLINE static constexpr T converted_element(const mat<U,D,S>& other) noexcept {
            if constexpr (J < D && I < S) return static_cast<T>(other[J][I]);
            else return T(J == I);
        }
        template <std::size_t J, scalar U, std::size_t D, std::size_t S, std::size_t... I>
        TE_MATH_HOT_INLINE static constexpr vec<T,R> converted_column(const mat<U,D,S>& other, std::index_sequence<I...>) noexcept {
            if constexpr (J < D && R == S) return vec<T,R>(other[J]);
            else return {converted_element<J,I>(other)...};
        }
        template <scalar U, std::size_t D, std::size_t S, std::size_t... J>
        TE_MATH_HOT_INLINE static constexpr std::array<vec<T,R>,C> converted_small(const mat<U,D,S>& other, std::index_sequence<J...>) noexcept {
            return {converted_column<J>(other,std::make_index_sequence<R>{})...};
        }
        template <scalar U, std::size_t D, std::size_t S>
        TE_MATH_HOT_INLINE static constexpr std::array<vec<T,R>,C> converted_columns(const mat<U,D,S>& other) noexcept {
            if constexpr (C <= 4 && R <= 4) return converted_small(other,std::make_index_sequence<C>{});
            else {
                std::array<vec<T,R>,C> out{};
                for (std::size_t i=0;i<std::min(C,R);++i) out[i][i]=T(1);
                for (std::size_t j=0;j<std::min(C,D);++j)
                    for (std::size_t i=0;i<std::min(R,S);++i) out[j][i]=static_cast<T>(other[j][i]);
                return out;
            }
        }
        template <std::size_t J, std::size_t... I>
        TE_MATH_HOT_INLINE static constexpr vec<T,R> diagonal_column(T d, std::index_sequence<I...>) noexcept {
            return vec<T,R>{(I == J ? d : T(0))...};
        }
        template <std::size_t... J>
        TE_MATH_HOT_INLINE static constexpr std::array<vec<T,R>,C> diagonal_small(T d, std::index_sequence<J...>) noexcept {
            return {diagonal_column<J>(d,std::make_index_sequence<R>{})...};
        }
        TE_MATH_HOT_INLINE static constexpr std::array<vec<T,R>,C> diagonal_columns(T d) noexcept {
            if constexpr (C <= 4 && R <= 4) return diagonal_small(d,std::make_index_sequence<C>{});
            else {
                std::array<vec<T,R>,C> out{};
                for (std::size_t i=0;i<std::min(C,R);++i) out[i][i]=d;
                return out;
            }
        }
        template <std::size_t J, std::size_t... I>
        TE_MATH_HOT_INLINE static constexpr vec<T,R> flat_column(const std::array<T,C*R>& a, std::index_sequence<I...>) noexcept {
            return vec<T,R>{a[J*R+I]...};
        }
        template <std::size_t... J>
        TE_MATH_HOT_INLINE static constexpr std::array<vec<T,R>,C> flat_small(const std::array<T,C*R>& a,std::index_sequence<J...>) noexcept {
            return {flat_column<J>(a,std::make_index_sequence<R>{})...};
        }
        TE_MATH_HOT_INLINE static constexpr std::array<vec<T,R>,C> flat_columns(const std::array<T,C*R>& a) noexcept {
            if constexpr (C <= 4 && R <= 4) return flat_small(a,std::make_index_sequence<C>{});
            else {
                std::array<vec<T,R>,C> out{};
                for (std::size_t j=0;j<C;++j)
                    for (std::size_t i=0;i<R;++i) out[j][i]=a[j*R+i];
                return out;
            }
        }
    public:
        std::array<vec<T, R>, C> col{};
        constexpr mat() noexcept = default;
        TE_MATH_HOT_INLINE constexpr explicit mat(T diagonal) noexcept : col(diagonal_columns(diagonal)) {}
        constexpr mat(std::array<vec<T, R>, C> columns) noexcept : col(columns) {}
        template <class... V>
            requires(sizeof...(V) == C && (std::same_as<std::remove_cvref_t<V>, vec<T, R>> && ...))
        constexpr mat(V&&... v) noexcept : col{std::forward<V>(v)...} {}
        template <class... U>
            requires(sizeof...(U) == C * R && (std::convertible_to<U, T> && ...))
        TE_MATH_HOT_INLINE constexpr mat(U... values) noexcept : col(flat_columns(std::array<T,C*R>{static_cast<T>(values)...})) {}
        template <scalar U, std::size_t D, std::size_t S>
        TE_MATH_HOT_INLINE constexpr explicit(!std::same_as<T, U> || D < C || S < R)
        mat(const mat<U, D, S>& other) noexcept : col(converted_columns(other)) {}
        template <scalar U, std::size_t D = C, std::size_t S = R>
            requires(D >= 2 && S >= 2)
        TE_MATH_HOT_INLINE constexpr mat<U, D, S> cast() const noexcept {
            return mat<U, D, S>(*this);
        }
        TE_MATH_HOT_INLINE constexpr auto& operator[](std::size_t i) {
            return col[i];
        }
        TE_MATH_HOT_INLINE constexpr const auto& operator[](std::size_t i) const {
            return col[i];
        }
        TE_MATH_HOT_INLINE static constexpr mat identity()
            requires(C == R)
        {
            mat a{};
            for (std::size_t i = 0; i < C; ++i)
                a[i][i] = 1;
            return a;
        }
    };
    template <scalar T, std::size_t C, std::size_t R = C> requires(C >= 2 && R >= 2)
    using matrix = mat<T, C, R>;
    template <scalar T = float> using mat2 = mat<T, 2>;
    template <scalar T = float> using mat3 = mat<T, 3>;
    template <scalar T = float> using mat4 = mat<T, 4>;
    template <scalar T = float> using mat4x3 = mat<T, 4, 3>;
    namespace detail {
        // Compute each output lane directly, preserving addition order and narrowing.
        template <std::size_t I, bool Balanced, scalar T, std::size_t C, std::size_t R>
        TE_MATH_HOT_INLINE constexpr T small_column_lane(const mat<T, C, R>& a, const vec<T, C>& b) {
            const T s = sum(product(a[0][I], b[0]), product(a[1][I], b[1]));
            if constexpr (C == 2) return s;
            else if constexpr (C == 3) return sum(s, product(a[2][I], b[2]));
            else if constexpr (Balanced) return sum(s, sum(product(a[2][I], b[2]), product(a[3][I], b[3])));
            else return sum(sum(s, product(a[2][I], b[2])), product(a[3][I], b[3]));
        }
        template <bool Balanced, scalar T, std::size_t C, std::size_t R>
        TE_MATH_HOT_INLINE constexpr vec<T, R> small_column_product(const mat<T, C, R>& a, const vec<T, C>& b) {
            static_assert(small_dimension<C> && small_dimension<R>);
            if constexpr (R == 2) return {small_column_lane<0,Balanced>(a,b), small_column_lane<1,Balanced>(a,b)};
            else if constexpr (R == 3) return {small_column_lane<0,Balanced>(a,b), small_column_lane<1,Balanced>(a,b), small_column_lane<2,Balanced>(a,b)};
            else return {small_column_lane<0,Balanced>(a,b), small_column_lane<1,Balanced>(a,b), small_column_lane<2,Balanced>(a,b), small_column_lane<3,Balanced>(a,b)};
        }
    }
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr vec<T, R> operator*(const mat<T, C, R>& a, const vec<T, C>& b) {
        if constexpr (!small_dimension<C> || !small_dimension<R>) {
            vec<T, R> dst{};
            for (std::size_t i = 0; i < R; ++i)
                dst[i] = detail::sum(detail::product(a[0][i], b[0]), detail::product(a[1][i], b[1]));
            if constexpr (C == 4) {
                for (std::size_t i = 0; i < R; ++i)
                    dst[i] = detail::sum(dst[i], detail::sum(detail::product(a[2][i], b[2]), detail::product(a[3][i], b[3])));
            } else {
                for (std::size_t k = 2; k < C; ++k) {
                    const T scale = b[k];
                    for (std::size_t i = 0; i < R; ++i)
                        dst[i] = detail::sum(dst[i], detail::product(a[k][i], scale));
                }
            }
            return dst;
        } else {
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
    TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator*(const mat<T, K, R>& a, const mat<T, C, K>& b) {
        // Measured fixed-size policies. Keep each output lane's accumulation
        // order; avoid creating a full temporary vector for every inner step.
        if constexpr (K >= 3 && K <= 4 && R >= 3 && R <= 4 && C >= 3 && C <= 4) {
            // Fixed small shapes: force each scalar lane to inline rather than
            // relying on the compiler to inline a chain of vector temporaries.
            if constexpr (C == 3) return {detail::small_column_product<true>(a,b[0]), detail::small_column_product<true>(a,b[1]), detail::small_column_product<true>(a,b[2])};
            else return {detail::small_column_product<true>(a,b[0]), detail::small_column_product<true>(a,b[1]), detail::small_column_product<true>(a,b[2]), detail::small_column_product<true>(a,b[3])};
        } else if constexpr (K == 4 && R == 3 && C == 2) {
            // GLM-style scalar expansion of small rectangular products.
            // Each output row is independent, which helps SLP vectorization.
            const auto column = [&](const vec<T, K>& v) {
                return generate<T, R>([&](auto i) {
                    return detail::sum(detail::sum(detail::sum(detail::product(a[0][i], v[0]), detail::product(a[1][i], v[1])), detail::product(a[2][i], v[2])), detail::product(a[3][i], v[3]));
                });
            };
            if constexpr (C == 2) return {column(b[0]), column(b[1])};
            else return {column(b[0]), column(b[1]), column(b[2]), column(b[3])};
        } else if constexpr (!small_dimension<K> || !small_dimension<R> || !small_dimension<C>) {
            mat<T, C, R> out{};
            for (std::size_t j = 0; j < C; ++j)
                out[j] = a * b[j];
            return out;
        } else {
        auto column = [&](const vec<T, K>& v) {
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
    }
    template <scalar T> TE_MATH_HOT_INLINE constexpr mat<T, 4> operator*(const mat<T, 4>& a, const mat<T, 4>& b) {
        return {detail::small_column_product<false>(a,b[0]), detail::small_column_product<false>(a,b[1]), detail::small_column_product<false>(a,b[2]), detail::small_column_product<false>(a,b[3])};
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, R, C> transpose(const mat<T, C, R>& a) {
        if constexpr (small_dimension<C> && small_dimension<R>) {
            return [&]<std::size_t... J>(std::index_sequence<J...>) {
                return mat<T, R, C>{generate<T, C>([&](auto i) { return a[i][J]; })...};
            }(std::make_index_sequence<R>{});
        } else {
            mat<T, R, C> r{};
            if constexpr (C >= 128 && R >= 128) {
                constexpr std::size_t block = 16;
                for (std::size_t j = 0; j < R; j += block)
                    for (std::size_t i = 0; i < C; i += block)
                        for (std::size_t jj = j; jj < std::min(j + block, R); ++jj)
                            for (std::size_t ii = i; ii < std::min(i + block, C); ++ii)
                                r[jj][ii] = a[ii][jj];
            } else {
                for (std::size_t i = 0; i < C; ++i)
                    for (std::size_t j = 0; j < R; ++j)
                        r[j][i] = a[i][j];
            }
            return r;
        }
    }
    namespace detail {
        template <scalar T, std::size_t C, std::size_t R, class F>
        TE_MATH_HOT_INLINE constexpr mat<T, C, R> map_columns(F f) {
            if constexpr (C == 2) return mat<T,C,R>{f(std::size_t(0)),f(std::size_t(1))};
            else if constexpr (C == 3) return mat<T,C,R>{f(std::size_t(0)),f(std::size_t(1)),f(std::size_t(2))};
            else if constexpr (C == 4) return mat<T,C,R>{f(std::size_t(0)),f(std::size_t(1)),f(std::size_t(2)),f(std::size_t(3))};
            else {
                mat<T, C, R> out{};
                for (std::size_t i = 0; i < C; ++i) out[i] = f(i);
                return out;
            }
        }
    }
#define TE_MATH_MAT_OP(op) \
    template <scalar T, std::size_t C, std::size_t R> \
    TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator op(const mat<T, C, R>& a, const mat<T, C, R>& b) { \
        if constexpr (C == 3 && R == 3) return {a[0] op b[0], a[1] op b[1], a[2] op b[2]}; \
        else return detail::map_columns<T, C, R>([&](auto i){return a[i] op b[i];}); \
    }
    TE_MATH_MAT_OP(+)
    TE_MATH_MAT_OP(-)
#undef TE_MATH_MAT_OP
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator*(const mat<T, C, R>& a, std::type_identity_t<T> s) {
        return detail::map_columns<T, C, R>([&](auto i){return a[i] * s;});
    }
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator/(const mat<T, C, R>& a, std::type_identity_t<T> s) {
        return detail::map_columns<T, C, R>([&](auto i){return a[i] / s;});
    }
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
            W score = std::abs(b[k][k]) / scale[k];
            for (std::size_t i = k + 1; i < N; ++i) {
                const W candidate = std::abs(b[i][k]) / scale[i];
                if (candidate > score) { p = i; score = candidate; }
            }
            if (score <= W(8 * N) * std::numeric_limits<W>::epsilon())
                return {};
            if (p != k) {
                for (std::size_t j = k; j < 2 * N; ++j)
                    std::swap(b[p][j], b[k][j]);
                std::swap(scale[p], scale[k]);
            }
            const W d = b[k][k];
            for (std::size_t j = k + 1; j < 2 * N; ++j)
                b[k][j] /= d;
            for (std::size_t i = 0; i < N; ++i)
                if (i != k) {
                    const W f = b[i][k];
                    for (std::size_t j = k + 1; j < 2 * N; ++j)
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
            }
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
        template <std::floating_point U>
        constexpr quat_t<U> cast() const noexcept {
            return {static_cast<U>(w), static_cast<U>(x), static_cast<U>(y), static_cast<U>(z)};
        }
        TE_MATH_HOT_INLINE constexpr vec<T, 3> xyz() const {
            return {x, y, z};
        }
    };
    template <std::floating_point T = float> using quaternion = quat_t<T>;
    using quat = quat_t<float>;
    using quatf = quat_t<float>;
    using quatd = quat_t<double>;
    using quatld = quat_t<long double>;
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator*(quat_t<T> a, quat_t<T> b) {
        return {a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z, a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
                a.w * b.y + a.y * b.w + a.z * b.x - a.x * b.z, a.w * b.z + a.z * b.w + a.x * b.y - a.y * b.x};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> conjugate(quat_t<T> a) {
        return {a.w, -a.x, -a.y, -a.z};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr vec<T, 3> rotate_unit(const quat_t<T>& q, const vec<T, 3>& v) {
        auto u = q.xyz();
        auto uv = cross(u, v);
        return v + (uv * q.w + cross(u, uv)) * T(2);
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
        template <std::floating_point T> TE_MATH_HOT_INLINE constexpr T rotation_dot(quat_t<T> a, quat_t<T> b) {
            T d = dot(vec<T, 4>{a.w, a.x, a.y, a.z}, vec<T, 4>{b.w, b.x, b.y, b.z});
            if constexpr (std::same_as<T, float>) {
                if (std::abs(d) < T(8) * std::numeric_limits<T>::epsilon())
                    d = T((double(a.w) * b.w + double(a.x) * b.x) + (double(a.y) * b.y + double(a.z) * b.z));
            }
            return d;
        }
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> slerp_unit(quat_t<T> a, quat_t<T> b, T t) {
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
        else {
            // sin(theta)=sqrt((1-d)*(1+d)); use the sine subtraction identity
            // to eliminate a transcendental call. No polynomial approximation.
            const T phi = t * std::acos(d), k = std::sin(phi) / std::sqrt((T(1) - d) * (T(1) + d));
            v = x * (std::cos(phi) - d * k) + y * k;

        }
        return {v.x, v.y, v.z, v.w};
    }
    // Duff et al., JCGT 2017: unit normal required.
    template <std::floating_point T> constexpr std::array<vec<T, 3>, 2> orthonormal_basis_unit(vec<T, 3> n) {
        T s = std::copysign(T(1), n.z), a = -T(1) / (s + n.z), b = n.x * n.y * a;
        return {vec<T, 3>{T(1) + s * n.x * n.x * a, s * b, -s * n.x}, vec<T, 3>{b, s + n.y * n.y * a, -n.y}};
    }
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
}

namespace te::math {
#define TM_UNARY(fn, expr)                                                                                             \
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fn(const vec<T, N>& a) {                              \
        return generate<T, N>([&](auto i) { return (expr); });                                                         \
    }
    TM_UNARY(abs, std::abs(a[i]))
      TM_UNARY(round, std::round(a[i]))
          TM_UNARY(sin, std::sin(a[i]))
            TM_UNARY(cos, std::cos(a[i])) TM_UNARY(tan, std::tan(a[i])) TM_UNARY(asin, std::asin(a[i]))
                TM_UNARY(acos, std::acos(a[i])) TM_UNARY(atan, std::atan(a[i])) TM_UNARY(exp, std::exp(a[i]))
                    TM_UNARY(exp2, std::exp2(a[i])) TM_UNARY(log, std::log(a[i])) TM_UNARY(log2, std::log2(a[i]))
                        TM_UNARY(sqrt, std::sqrt(a[i]))
                            TM_UNARY(radians, a[i] * (std::numbers::pi_v<T> / T(180)))
                                TM_UNARY(degrees, a[i] * (T(180) / std::numbers::pi_v<T>))
#undef TM_UNARY
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fract(const vec<T, N>& a) {
        if constexpr (N == 2) return {a.x - std::floor(a.x), a.y - std::floor(a.y)};
        else if constexpr (N == 3) return {a.x - std::floor(a.x), a.y - std::floor(a.y), a.z - std::floor(a.z)};
        else if constexpr (N == 4) return {a.x - std::floor(a.x), a.y - std::floor(a.y), a.z - std::floor(a.z), a.w - std::floor(a.w)};
        else return generate<T, N>([&](auto i) { return a[i] - std::floor(a[i]); });
    }

    template <std::floating_point T, std::size_t N> constexpr vec<T, N> trunc(const vec<T, N>& a) {
        if constexpr (N == 2) return {std::trunc(a.x), std::trunc(a.y)};
        else if constexpr (N == 3) return {std::trunc(a.x), std::trunc(a.y), std::trunc(a.z)};
        else if constexpr (N == 4) return {std::trunc(a.x), std::trunc(a.y), std::trunc(a.z), std::trunc(a.w)};
        else return generate<T, N>([&](auto i) { return std::trunc(a[i]); });
    }

    template <std::floating_point T, std::size_t N> constexpr vec<T, N> ceil(const vec<T, N>& a) {
        if constexpr (N == 2) return {std::ceil(a.x), std::ceil(a.y)};
        else if constexpr (N == 3) return {std::ceil(a.x), std::ceil(a.y), std::ceil(a.z)};
        else if constexpr (N == 4) return {std::ceil(a.x), std::ceil(a.y), std::ceil(a.z), std::ceil(a.w)};
        else return generate<T, N>([&](auto i) { return std::ceil(a[i]); });
    }

    template <std::floating_point T, std::size_t N> constexpr vec<T, N> floor(const vec<T, N>& a) {
        if constexpr (N == 2) return {std::floor(a.x), std::floor(a.y)};
        else if constexpr (N == 3) return {std::floor(a.x), std::floor(a.y), std::floor(a.z)};
        else if constexpr (N == 4) return {std::floor(a.x), std::floor(a.y), std::floor(a.z), std::floor(a.w)};
        else return generate<T, N>([&](auto i) { return std::floor(a[i]); });
    }

    template <std::floating_point T, std::size_t N> constexpr vec<T, N> inversesqrt(const vec<T, N>& a) {
        return T(1) / sqrt(a);
    }

#define TM_BINARY(fn, expr)                                                                                            \
    template <scalar T, std::size_t N> constexpr vec<T, N> fn(const vec<T, N>& a, const vec<T, N>& b) {                              \
        return generate<T, N>([&](auto i) { return (expr); });                                                         \
    }
                                    TM_BINARY(min, std::min(a[i], b[i])) TM_BINARY(max, std::max(a[i], b[i]))
#undef TM_BINARY
                                        template <std::floating_point T, std::size_t N>
                                        TE_MATH_HOT_INLINE constexpr vec<T, N> pow(const vec<T, N>& a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return std::pow(a[i], b[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> atan2(const vec<T, N>& a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return std::atan2(a[i], b[i]); });
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> clamp(const vec<T, N>& a, T l, T h) {
        assert(!(h < l));
        if constexpr (small_dimension<N>)
            return min(max(a, vec<T, N>(l)), vec<T, N>(h));
        else
            return generate<T, N>([&](auto i) { return std::clamp(a[i], l, h); });
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> saturate(const vec<T, N>& a) {
        return clamp(a, T(0), T(1));
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> mix_robust(const vec<T, N>& a, const vec<T, N>& b, T t) {
        return generate<T, N>([&](auto i) { return std::lerp(a[i], b[i], t); });
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr T smoothstep(T a, T b, T x) {
        T t = std::clamp((x - a) / (b - a), T(0), T(1));
        return t * t * (T(3) - T(2) * t);
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> refract_unit(const vec<T, N>& i, const vec<T, N>& n, T eta) {
        T d = dot(n, i), k = 1 - eta * eta * (1 - d * d);
        return k < 0 ? vec<T, N>{} : eta * i - (eta * d + std::sqrt(k)) * n;
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T distance_squared(const vec<T, N>& a, const vec<T, N>& b) {
        const auto d = a - b;
        return dot(d, d);
    }
    template <std::floating_point T, std::size_t N>
    TE_MATH_HOT_INLINE constexpr vec<T, N> faceforward(const vec<T, N>& n, const vec<T, N>& i, const vec<T, N>& nr) {
        return dot(nr, i) < 0 ? n : -n;
    }
    namespace detail {
        enum class assign_op { minus,times };
        template <assign_op Op, scalar T>
        TE_MATH_HOT_INLINE constexpr T assign_lane(T a,T b) {
            if constexpr (Op==assign_op::minus) return T(arithmetic_operand(a)-arithmetic_operand(b));
            else return T(arithmetic_operand(a)*arithmetic_operand(b));
        }
        template <assign_op Op, scalar T,std::size_t N>
        TE_MATH_HOT_INLINE constexpr vec<T,N>& assign_lanes(vec<T,N>& a,const vec<T,N>& b) {
            if constexpr (N<=4) {
                a.x=assign_lane<Op>(a.x,b.x);a.y=assign_lane<Op>(a.y,b.y);
                if constexpr(N>=3) a.z=assign_lane<Op>(a.z,b.z);
                if constexpr(N==4) a.w=assign_lane<Op>(a.w,b.w);
            } else for(std::size_t i=0;i<N;++i) a[i]=assign_lane<Op>(a[i],b[i]);
            return a;
        }
        template <assign_op Op, scalar T,std::size_t N>
        TE_MATH_HOT_INLINE constexpr vec<T,N>& assign_lanes(vec<T,N>& a,std::type_identity_t<T> b) {
            if constexpr (N<=4) {
                a.x=assign_lane<Op>(a.x,b);a.y=assign_lane<Op>(a.y,b);
                if constexpr(N>=3) a.z=assign_lane<Op>(a.z,b);
                if constexpr(N==4) a.w=assign_lane<Op>(a.w,b);
            } else for(std::size_t i=0;i<N;++i) a[i]=assign_lane<Op>(a[i],b);
            return a;
        }
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator+=(vec<T, N>& a, vec<T, N> b) {
        if constexpr (N <= 4) {
            a.x = detail::sum(a.x,b.x);
            a.y = detail::sum(a.y,b.y);
            if constexpr (N >= 3) a.z = detail::sum(a.z,b.z);
            if constexpr (N == 4) a.w = detail::sum(a.w,b.w);
        } else for (std::size_t i=0;i<N;++i) a[i]=detail::sum(a[i],b[i]);
        return a;
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator-=(vec<T, N>& a, vec<T, N> b) {
        if constexpr (N == 4 && sizeof(T) <= 4) return detail::assign_lanes<detail::assign_op::minus>(a,b);
        else return a = a - b;
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator*=(vec<T, N>& a, std::type_identity_t<T> b) {
        if constexpr (N <= 4 && std::signed_integral<T> && sizeof(T) <= 2) return detail::assign_lanes<detail::assign_op::times>(a,b);
        else return a = a * b;
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator/=(vec<T, N>& a, std::type_identity_t<T> b) {
        return a = a / b;
    }
    namespace detail {
        template <scalar T, std::size_t R>
        TE_MATH_HOT_INLINE constexpr T row_product_lane(const vec<T,R>& a, const vec<T,R>& b) {
            if constexpr (R == 2) return sum(product(a.x,b.x),product(a.y,b.y));
            else if constexpr (R == 3) return sum(sum(product(a.x,b.x),product(a.y,b.y)),product(a.z,b.z));
            else if constexpr (R == 4) return sum(sum(product(a.x,b.x),product(a.y,b.y)),sum(product(a.z,b.z),product(a.w,b.w)));
            else return dot(a,b);
        }
        template <std::size_t J, scalar T, std::size_t C, std::size_t R, std::size_t... I>
        TE_MATH_HOT_INLINE constexpr vec<T,R> outer_col(const vec<T,R>& a, const vec<T,C>& b, std::index_sequence<I...>) {
            return {product(a[I],b[J])...};
        }
        template <scalar T, std::size_t C, std::size_t R, std::size_t... J>
        TE_MATH_HOT_INLINE constexpr mat<T,C,R> outer_small(const vec<T,R>& a,const vec<T,C>& b,std::index_sequence<J...>) {
            return {outer_col<J>(a,b,std::make_index_sequence<R>{})...};
        }
    }
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr vec<T, C> operator*(vec<T, R> a, const mat<T, C, R>& b) {

        if constexpr (C == 2) return {detail::row_product_lane(a,b[0]),detail::row_product_lane(a,b[1])};
        else if constexpr (C == 3) return {detail::row_product_lane(a,b[0]),detail::row_product_lane(a,b[1]),detail::row_product_lane(a,b[2])};
        else if constexpr (C == 4) return {detail::row_product_lane(a,b[0]),detail::row_product_lane(a,b[1]),detail::row_product_lane(a,b[2]),detail::row_product_lane(a,b[3])};
        else return generate<T, C>([&](auto i) { return dot(a, b[i]); });
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> outer_product(vec<T, R> a, vec<T, C> b) {
        // Preserve the compact loop for two-row matrices. Three-/four-row
        // products benefit from direct construction, particularly narrow lanes.
        if constexpr (C==3 && R==4 && std::integral<T> && sizeof(T)==8)
            return {a*b.x,a*b.y,a*b.z};
        else if constexpr ((C==3 && R==4) || (C==4 && R==3) ||
                           (C<=4 && R>=3 && R<=4 && sizeof(T)<=2))
            return detail::outer_small(a,b,std::make_index_sequence<C>{});
        else {
            mat<T, C, R> r{};
            for (std::size_t j = 0; j < C; ++j) r[j] = a * b[j];
            return r;
        }
    }
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr bool operator==(const mat<T, C, R>& a, const mat<T, C, R>& b) {
        if constexpr (std::integral<T> && (((C==2 && R==4) || (C==4 && R==2)) && sizeof(T)==1 || (C==4 && R==3 && sizeof(T)==2)) && detail::packed_equality_available<mat<T, C, R>>) {
            if (!std::is_constant_evaluated()) return detail::packed_equality(a,b);
        }
        if constexpr (std::integral<T> && C==2 && R==4 && sizeof(T)==2) {
            return a[0]==b[0] && a[1]==b[1];
        }
        // A 4x4 matrix with byte lanes: four independent, early-out word comparisons.
        if constexpr (std::integral<T> && C==4 && R==4 && sizeof(T)==1 && detail::packed_equality_available<vec<T,4>>) {
            if (!std::is_constant_evaluated()) return detail::packed_equality(a[0],b[0]) && detail::packed_equality(a[1],b[1]) && detail::packed_equality(a[2],b[2]) && detail::packed_equality(a[3],b[3]);
        }
        // Padding-free 12-byte matrices: compare exactly eight plus four bytes.
        if constexpr(std::integral<T> && C==3 && R==4 && sizeof(T)==1 && sizeof(mat<T,C,R>)==12 && std::has_unique_object_representations_v<mat<T,C,R>>) {
            if(!std::is_constant_evaluated()) {
                std::uint64_t a0,b0;std::uint32_t a1,b1;
                std::memcpy(&a0,&a,8);std::memcpy(&b0,&b,8);
                std::memcpy(&a1,reinterpret_cast<const unsigned char*>(&a)+8,4);std::memcpy(&b1,reinterpret_cast<const unsigned char*>(&b)+8,4);
                return ((a0^b0)|std::uint64_t(a1^b1))==0;
            }
        }
        if constexpr(std::integral<T> && R==4 && (C==3 || C==4) && sizeof(T)==2 && sizeof(mat<T,C,R>)==C*8 && std::has_unique_object_representations_v<mat<T,C,R>>) {
            if(!std::is_constant_evaluated()) {
                auto d=[&](std::size_t offset) [[gnu::always_inline]] {std::uint64_t x,y;std::memcpy(&x,reinterpret_cast<const unsigned char*>(&a)+offset,8);std::memcpy(&y,reinterpret_cast<const unsigned char*>(&b)+offset,8);return x^y;};
                if constexpr(C==3)return d(0)==0 && (d(8)|d(16))==0;else return d(0)==0 && (d(8)|d(16)|d(24))==0;
            }
        }
        // Keep the original per-lane short-circuit behavior for larger
        // four-row matrices, independently of vector-level packed equality.
        if constexpr (std::integral<T> && R==4 && C>=3 && sizeof(T)<=2) {
            return std::equal(a.col.begin(),a.col.end(),b.col.begin(),[](const auto& x,const auto& y) {
                return x.x==y.x && x.y==y.y && x.z==y.z && x.w==y.w;
            });
        }
        // Preserve the compiler's compact short-circuit loop for four-row
        // matrices; expanding those shapes degraded several SIMD profiles.
        if constexpr (R <= 3 && C == 2) return a[0]==b[0] && a[1]==b[1];
        else if constexpr (R <= 3 && C == 3) return a[0]==b[0] && a[1]==b[1] && a[2]==b[2];
        else if constexpr (R <= 3 && C == 4) return a[0]==b[0] && a[1]==b[1] && a[2]==b[2] && a[3]==b[3];
        else return a.col==b.col;
    }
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
        // 4x4 adjugate: reuse twelve 2x2 minors for the determinant and inverse; one reciprocal.
        template <bool Inverse, std::floating_point T> TE_MATH_HOT_INLINE constexpr auto cofactor4(const mat<T, 4>& a) {
            T a00 = a[0][0], a01 = a[0][1], a02 = a[0][2], a03 = a[0][3], a10 = a[1][0], a11 = a[1][1], a12 = a[1][2],
              a13 = a[1][3], a20 = a[2][0], a21 = a[2][1], a22 = a[2][2], a23 = a[2][3], a30 = a[3][0], a31 = a[3][1],
              a32 = a[3][2], a33 = a[3][3];
            T b00 = a00 * a11 - a01 * a10, b01 = a00 * a12 - a02 * a10, b02 = a00 * a13 - a03 * a10,
              b03 = a01 * a12 - a02 * a11, b04 = a01 * a13 - a03 * a11, b05 = a02 * a13 - a03 * a12,
              b06 = a20 * a31 - a21 * a30, b07 = a20 * a32 - a22 * a30, b08 = a20 * a33 - a23 * a30,
              b09 = a21 * a32 - a22 * a31, b10 = a21 * a33 - a23 * a31, b11 = a22 * a33 - a23 * a32;
            if constexpr (!Inverse) {
                return b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06;
            } else {
            mat<T, 4> r{{vec<T, 4>{a11 * b11 - a12 * b10 + a13 * b09, a02 * b10 - a01 * b11 - a03 * b09,
                                   a31 * b05 - a32 * b04 + a33 * b03, a22 * b04 - a21 * b05 - a23 * b03},
                         vec<T, 4>{a12 * b08 - a10 * b11 - a13 * b07, a00 * b11 - a02 * b08 + a03 * b07,
                                   a32 * b02 - a30 * b05 - a33 * b01, a20 * b05 - a22 * b02 + a23 * b01},
                         vec<T, 4>{a10 * b10 - a11 * b08 + a13 * b06, a01 * b08 - a00 * b10 - a03 * b06,
                                   a30 * b04 - a31 * b02 + a33 * b00, a21 * b02 - a20 * b04 - a23 * b00},
                         vec<T, 4>{a11 * b07 - a10 * b09 - a12 * b06, a00 * b09 - a01 * b07 + a02 * b06,
                                   a31 * b01 - a30 * b03 - a32 * b00, a20 * b03 - a21 * b01 + a22 * b00}}};
            const T d = b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06;
            const T inv = T(1) / d;
            return mat<T, 4>{r[0] * inv, r[1] * inv, r[2] * inv, r[3] * inv};
            }
        }
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T determinant(const mat<T, N>& a) {
        if constexpr (N == 2)
            return a[0][0] * a[1][1] - a[1][0] * a[0][1];
        else if constexpr (N == 3)
            return dot(a[0], cross(a[1], a[2]));
        else if constexpr (N == 4)
            return detail::cofactor4<false>(a);
        else {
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
                for (std::size_t i = k + 1; i < N; ++i)
                    b[k][i] /= pivot;
                for (std::size_t j = k + 1; j < N; ++j) {
                    const T top = b[j][k];
                    for (std::size_t i = k + 1; i < N; ++i)
                        b[j][i] -= b[k][i] * top;
                }
            }
            return d;
        }
    }
    namespace detail {
        // Adjugate in 3D cross-product blocks. Reduces the number of
        // simultaneously live 2x2 minors; no approximation or SIMD intrinsics.
        template <std::floating_point T> constexpr mat<T, 4> inverse4_cross(const mat<T, 4>& m) {
            using V = vec<T, 3>;
            const V a(m[0]), b(m[1]), c(m[2]), d(m[3]);
            const T x=m[0].w, y=m[1].w, z=m[2].w, w=m[3].w;
            const V s=cross(a,b), t=cross(c,d), u=a*y-b*x, v=c*w-d*z;
            const T inv=T(1)/(dot(s,v)+dot(t,u));
            const V r0=cross(b,v)+t*y, r1=cross(v,a)-t*x;
            const V r2=cross(d,u)+s*w, r3=cross(u,c)-s*z;
            return mat<T,4>{vec<T,4>{r0.x,r1.x,r2.x,r3.x},
                            vec<T,4>{r0.y,r1.y,r2.y,r3.y},
                            vec<T,4>{r0.z,r1.z,r2.z,r3.z},
                            vec<T,4>{-dot(b,t),dot(a,t),-dot(d,s),dot(c,s)}} * inv;
        }
        // 3x3 adjugate: share cofactors with the determinant and scale by one reciprocal.
        template <std::floating_point T> TE_MATH_HOT_INLINE constexpr auto inverse3(const mat<T, 3>& a) {
            const T a00 = a[0].x, a01 = a[0].y, a02 = a[0].z;
            const T a10 = a[1].x, a11 = a[1].y, a12 = a[1].z;
            const T a20 = a[2].x, a21 = a[2].y, a22 = a[2].z;
            const T c00 = a11 * a22 - a21 * a12;
            const T c10 = a01 * a22 - a21 * a02;
            const T c20 = a01 * a12 - a11 * a02;
            const T r = T(1) / ((a00 * c00 - a10 * c10) + a20 * c20);
            return mat<T, 3>{vec<T, 3>{c00 * r, -c10 * r, c20 * r},
                             vec<T, 3>{-(a10 * a22 - a20 * a12) * r, (a00 * a22 - a20 * a02) * r,
                                       -(a00 * a12 - a10 * a02) * r},
                             vec<T, 3>{(a10 * a21 - a20 * a11) * r, -(a00 * a21 - a20 * a01) * r,
                                       (a00 * a11 - a10 * a01) * r}};
        }
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr mat<T, N> inverse_unchecked(const mat<T, N>& a) {
        if constexpr (N == 4) {
            return detail::cofactor4<true>(a);
        } else if constexpr (N == 3) {
            return detail::inverse3(a);
        } else if constexpr (N == 2) {
            mat<T, 2> r{{vec<T, 2>{a[1][1], -a[0][1]}, vec<T, 2>{-a[1][0], a[0][0]}}};
            return r * (T(1) / determinant(a));
        } else {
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
                const auto factors = b[k];
                for (std::size_t j = 0; j < N; ++j) {
                    const T bp = b[j][k], rp = r[j][k];
                    for (std::size_t i = 0; i < k; ++i) {
                        b[j][i] -= factors[i] * bp;
                        r[j][i] -= factors[i] * rp;
                    }
                    for (std::size_t i = k + 1; i < N; ++i) {
                        b[j][i] -= factors[i] * bp;
                        r[j][i] -= factors[i] * rp;
                    }
                }
            }
            return r;
        }
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator+(quat_t<T> a, quat_t<T> b) {
        return {a.w + b.w, a.x + b.x, a.y + b.y, a.z + b.z};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator-(quat_t<T> a, quat_t<T> b) {
        return {a.w - b.w, a.x - b.x, a.y - b.y, a.z - b.z};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator*(quat_t<T> a, std::type_identity_t<T> b) {
        return {a.w * b, a.x * b, a.y * b, a.z * b};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator*(std::type_identity_t<T> b, quat_t<T> a) {
        return a * b;
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator/(quat_t<T> a, std::type_identity_t<T> b) {
        return {a.w / b, a.x / b, a.y / b, a.z / b};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr T dot(quat_t<T> a, quat_t<T> b) {
        return dot(vec<T, 4>{a.w, a.x, a.y, a.z}, vec<T, 4>{b.w, b.x, b.y, b.z});
    }
    template <std::floating_point T> constexpr quat_t<T> inverse_unchecked(quat_t<T> q) {
        return conjugate(q) * (T(1) / dot(q, q));
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr vec<T, 3> operator*(const quat_t<T>& q, const vec<T, 3>& v) {
        return rotate_unit(q, v);
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> exp(quat_t<T> q) {
        T r = length_robust(q.xyz()), e = std::exp(q.w);
        if (r == 0)
            return {e, 0, 0, 0};
        T k = e * (std::sin(r) / r);
        return {e * std::cos(r), q.x * k, q.y * k, q.z * k};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> log(quat_t<T> q) {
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
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> pow(quat_t<T> q, std::type_identity_t<T> p) {
        if (p == 0)
            return {};
        if (p == 1)
            return q;
        if (p == 2)
            return q * q;
        if (p == -1)
            return inverse_unchecked(q);
        const T r = length_robust(q.xyz());
        if (r == 0) {
            if (q.w == 0) {
                if (p > 0) return {0, 0, 0, 0};
                const T nan = std::numeric_limits<T>::quiet_NaN();
                return {nan, nan, nan, nan};
            }
            if (q.w > 0) return {std::pow(q.w, p), 0, 0, 0};
            const T magnitude = std::pow(-q.w, p), theta = p * std::numbers::pi_v<T>;
            return {magnitude * std::cos(theta), magnitude * std::sin(theta), 0, 0};
        }
        // Direct polar power: reuse the imaginary norm instead of computing
        // log(q), scaling the logarithm, and taking another imaginary norm.
        const T magnitude = std::pow(length_robust(vec<T, 4>{q.w, q.x, q.y, q.z}), p);
        const T theta = p * std::atan2(r, q.w);
        const auto v = (q.xyz() / r) * (magnitude * std::sin(theta));
        return {magnitude * std::cos(theta), v.x, v.y, v.z};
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
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr mat<T, 3> mat3_cast_unit(quat_t<T> q) {
        // Unit quaternion: group products before the exact power-of-two scale.
        const T xx=q.x*q.x, yy=q.y*q.y, zz=q.z*q.z, xy=q.x*q.y, xz=q.x*q.z,
                yz=q.y*q.z, wx=q.w*q.x, wy=q.w*q.y, wz=q.w*q.z;
        return {vec<T,3>{1-2*(yy+zz),2*(xy+wz),2*(xz-wy)},
                vec<T,3>{2*(xy-wz),1-2*(xx+zz),2*(yz+wx)},
                vec<T,3>{2*(xz+wy),2*(yz-wx),1-2*(xx+yy)}};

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
        TE_MATH_HOT_INLINE constexpr affine3 operator*(const affine3& b) const {
            return {linear * b.linear, point(b.translation)};
        }
    };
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
    template <class In, class Out, class F, std::size_t N, std::size_t M>
        requires(N != std::dynamic_extent && M != std::dynamic_extent &&
                 requires(F f, const In& i, Out& o) { o = f(i); })
    constexpr bool transform_batch(std::span<const In, N> a, std::span<Out, M> out, F f) {
        if constexpr (N != M)
            return false;
        else {
            for (std::size_t i = 0; i < N; ++i)
                out[i] = f(a[i]);
            return true;
        }
    }
    template <class A, class B, class Out, class F, std::size_t N, std::size_t M, std::size_t K>
        requires(N != std::dynamic_extent && M != std::dynamic_extent && K != std::dynamic_extent &&
                 requires(F f, const A& a, const B& b, Out& o) { o = f(a, b); })
    constexpr bool zip_batch(std::span<const A, N> a, std::span<const B, M> b, std::span<Out, K> out, F f) {
        if constexpr (N != M || N != K)
            return false;
        else {
            for (std::size_t i = 0; i < N; ++i)
                out[i] = f(a[i], b[i]);
            return true;
        }
    }

}

namespace te::math::colors::detail {
    inline constexpr double srgb_encoded_threshold = 0.04045;
    inline constexpr double srgb_linear_threshold = 0.0031308;
    inline constexpr double srgb_linear_scale = 12.92;
    inline constexpr double srgb_offset = 0.055;
    inline constexpr double srgb_scale = 1.055;
    inline constexpr double srgb_gamma = 2.4;
    inline constexpr auto unorm8_max = std::numeric_limits<std::uint8_t>::max();
    inline constexpr auto srgb8_table = []() consteval {
        std::array<float, std::size_t(unorm8_max) + 1> table{};
        for (std::size_t i = 0; i < table.size(); ++i) {
            const auto v = static_cast<long double>(i) / (table.size() - 1);
            table[i] = static_cast<float>(v <= srgb_encoded_threshold ? v / srgb_linear_scale
                : std::pow((v + srgb_offset) / srgb_scale, static_cast<long double>(srgb_gamma)));
        }
        return table;
    }();
}

namespace te::math::colors {
    using rgb = vec3<>;
    using rgba = vec4<>;
    template <std::floating_point T> constexpr T srgb_to_linear(T x) {
        return x <= T(detail::srgb_encoded_threshold) ? x * T(1.0 / detail::srgb_linear_scale)
            : std::pow((x + T(detail::srgb_offset)) * T(1.0 / detail::srgb_scale), T(detail::srgb_gamma));
    }
    template <std::floating_point T> constexpr T srgb_to_linear_extended(T x) {
        return std::copysign(srgb_to_linear(std::abs(x)), x);
    }
    template <std::floating_point T> constexpr T linear_to_srgb(T x) {
        return x <= T(detail::srgb_linear_threshold) ? x * T(detail::srgb_linear_scale)
            : T(detail::srgb_scale) * std::pow(x, T(1) / T(detail::srgb_gamma)) - T(detail::srgb_offset);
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
    }
    template <std::floating_point T> constexpr std::uint32_t pack_rgba8(vec<T, 4> c) {
        auto u = [](T v) {
            if (std::isnan(v))
                return std::uint32_t(0);
            return std::uint32_t(std::round(std::clamp(v, T(0), T(1)) * T(detail::unorm8_max)));
        };
        return u(c.x) | (u(c.y) << 8) | (u(c.z) << 16) | (u(c.w) << 24);
    }
    constexpr vec4<> unpack_rgba8(std::uint32_t c) {
        constexpr float k = 1.0f / detail::unorm8_max;
        if constexpr (std::endian::native == std::endian::little) {
            auto b = std::bit_cast<std::array<std::uint8_t, 4>>(c);
            return vec4<>{float(b[0]), float(b[1]), float(b[2]), float(b[3])} * k;
        } else
            return vec4<>{float(c & detail::unorm8_max), float((c >> 8) & detail::unorm8_max), float((c >> 16) & detail::unorm8_max), float(c >> 24)} * k;
    }
    constexpr float srgb8_to_linear(std::uint8_t v) {
        return detail::srgb8_table[v];
    }
    constexpr vec4<> decode_srgba8(std::uint32_t c) {
        return {srgb8_to_linear(std::uint8_t(c)), srgb8_to_linear(std::uint8_t(c >> 8)),
                srgb8_to_linear(std::uint8_t(c >> 16)), float(c >> 24) * (1.f / detail::unorm8_max)};
    }
}

namespace te::math::colors {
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
}

namespace te::math {
    using color = vec<float, 4>;
    using colors::srgb_to_linear;
    using colors::srgb_to_linear_extended;
    using colors::linear_to_srgb;
    using colors::linear_to_srgb_extended;
    using colors::luminance;
    using colors::rgb_to_hsv;
    using colors::hsv_to_rgb;
    using colors::rgb_to_hsl;
    using colors::hsl_to_rgb;
    using colors::linear_to_xyz;
    using colors::xyz_to_linear;
    using colors::linear_to_oklab;
    using colors::oklab_to_linear;
    using colors::oklab_to_oklch;
    using colors::oklch_to_oklab;
    using colors::premultiply;
    using colors::unpremultiply;
    using colors::over_premultiplied;
    using colors::reinhard;
    using colors::pack_rgba8;
    using colors::unpack_rgba8;
    using colors::srgb8_to_linear;
    using colors::decode_srgba8;
    using colors::xyz_to_lab;
    using colors::lab_to_xyz;
    using colors::delta_e76;
    using colors::exposure;
    using colors::grayscale;
    using colors::adjust_saturation;
    using colors::over;
    template <scalar T = float, std::size_t N = 3> requires(N >= 2)
    inline constexpr vector<T, N> zeros{};
    template <scalar T = float, std::size_t N = 3> requires(N >= 2)
    inline constexpr vector<T, N> ones{T(1)};
    template <scalar T = float, std::size_t C = 4, std::size_t R = C>
        requires(C >= 2 && R >= 2)
    inline constexpr matrix<T, C, R> zero_matrix{};
    template <scalar T = float, std::size_t C = 4, std::size_t R = C>
        requires(C >= 2 && R >= 2)
    inline constexpr matrix<T, C, R> one_matrix = []() consteval {
        matrix<T, C, R> m{};
        for (auto& c : m.col) c = vector<T, R>(T(1));
        return m;
    }();
    template <scalar T = float, std::size_t N = 4> requires(N >= 2)
    inline constexpr matrix<T, N> identity = matrix<T, N>::identity();
    template <std::floating_point T = float>
    inline constexpr quaternion<T> identity_quaternion{};
    template <scalar T = float> inline constexpr vector<T, 3> up{0, 1, 0};
    template <scalar T = float> inline constexpr vector<T, 3> right{1, 0, 0};
    template <scalar T = float> requires(!std::unsigned_integral<T>)
    inline constexpr vector<T, 3> down{0, -1, 0};
    template <scalar T = float> requires(!std::unsigned_integral<T>)
    inline constexpr vector<T, 3> left{-1, 0, 0};
    template <scalar T = float> requires(!std::unsigned_integral<T>)
    inline constexpr vector<T, 3> forward{0, 0, -1};
    template <scalar T = float> inline constexpr vector<T, 3> backward{0, 0, 1};
    inline constexpr color transparent{0, 0, 0, 0};
    inline constexpr color black{0, 0, 0, 1}, white{1, 1, 1, 1};
    inline constexpr color red{1, 0, 0, 1}, green{0, 1, 0, 1}, blue{0, 0, 1, 1};
}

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
        requires(sizeof...(I) > 0 && ((I < N) && ...))
    constexpr auto swizzle(const vec<T, N>& v) {
        if constexpr (sizeof...(I) == 1)
            return (get<I>(v), ...);
        else
            return vec<T, sizeof...(I)>{get<I>(v)...};
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> splat(T v) {
        return generate<T, N>([&](auto) { return v; });
    }
    template <scalar U, scalar T, std::size_t N> constexpr vec<U, N> vector_cast(const vec<T, N>& v) {
        return vec<U, N>(v);
    }
    template <scalar T = float> using mat2x2 = mat2<T>;
    template <scalar T = float> using mat2x3 = mat<T, 2, 3>;
    template <scalar T = float> using mat2x4 = mat<T, 2, 4>;
    template <scalar T = float> using mat3x2 = mat<T, 3, 2>;
    template <scalar T = float> using mat3x3 = mat3<T>;
    template <scalar T = float> using mat3x4 = mat<T, 3, 4>;
    template <scalar T = float> using mat4x2 = mat<T, 4, 2>;
    template <scalar T = float> using mat4x4 = mat4<T>;
    template <std::size_t N> requires(N >= 2) using mask = std::array<bool, N>;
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
    template <scalar T, std::size_t N> constexpr vec<T, N> select(mask<N> m, const vec<T, N>& a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return m[i] ? a[i] : b[i]; });
    }
#define TM_COMPARE(fn, op) \
    template <scalar T, std::size_t N> constexpr mask<N> fn(const vec<T, N>& a, const vec<T, N>& b) { \
        if constexpr (N == 2) return {a.x op b.x, a.y op b.y}; \
        else if constexpr (N == 3) return {a.x op b.x, a.y op b.y, a.z op b.z}; \
        else if constexpr (N == 4) return {a.x op b.x, a.y op b.y, a.z op b.z, a.w op b.w}; \
        else { mask<N> m{}; for (std::size_t i = 0; i < N; ++i) m[i] = a[i] op b[i]; return m; } \
    }
    TM_COMPARE(less_than, <)
    TM_COMPARE(less_equal, <=) TM_COMPARE(greater_than, >) TM_COMPARE(greater_equal, >=) TM_COMPARE(equal, ==)
        TM_COMPARE(not_equal, !=)
#undef TM_COMPARE
#define TM_INT_OP(op)                                                                                                  \
    template <std::integral T, std::size_t N>                                                                          \
        requires scalar<T>                                                                                             \
    TE_MATH_HOT_INLINE constexpr vec<T, N> operator op(const vec<T, N>& a, const vec<T, N>& b) {                                                        \
        return generate<T, N>([&](auto i) { return a[i] op b[i]; });                                                   \
    }
            TM_INT_OP(%) TM_INT_OP(&) TM_INT_OP(|) TM_INT_OP(^)
#undef TM_INT_OP
                template <std::unsigned_integral T, std::size_t N>
        requires scalar<T>
    constexpr vec<T, N> popcount(const vec<T, N>& a) {
        return generate<T, N>([&](auto i) { return std::popcount(a[i]); });
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator*=(vec<T, N>& a, vec<T, N> b) {
        if constexpr (N <= 4 && ((std::signed_integral<T> && sizeof(T) <= 2) || (N == 4 && sizeof(T) <= 4))) return detail::assign_lanes<detail::assign_op::times>(a,b);
        else return a = a * b;
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator/=(vec<T, N>& a, vec<T, N> b) {
        return a = a / b;
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fma(const vec<T, N>& a, const vec<T, N>& b, const vec<T, N>& c) {
        return generate<T, N>([&](auto i) { return std::fma(a[i], b[i], c[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> mod(const vec<T, N>& a, const vec<T, N>& b) {
        return generate<T, N>([&](auto i) { return a[i] - b[i] * std::floor(a[i] / b[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> step(const vec<T, N>& edge, const vec<T, N>& x) {
        return generate<T, N>([&](auto i) { return x[i] < edge[i] ? T(0) : T(1); });
    }
    template <std::floating_point T, std::size_t N>
    TE_MATH_HOT_INLINE constexpr vec<T, N> smoothstep(const vec<T, N>& a, const vec<T, N>& b, const vec<T, N>& x) {
        return generate<T, N>([&](auto i) { return smoothstep(a[i], b[i], x[i]); });
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> mix(const vec<T, N>& a, const vec<T, N>& b, const vec<T, N>& x) {
        return a * (T(1) - x) + b * x;
    }
    template <std::floating_point T, std::size_t N> constexpr T angle_unit(const vec<T, N>& a, const vec<T, N>& b) {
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
    TE_MATH_HOT_INLINE constexpr mat<T, C, R> matrix_comp_mult(const mat<T, C, R>& a, const mat<T, C, R>& b) {
        return detail::map_columns<T, C, R>([&](auto i){return a[i] * b[i];});
    }
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator*(std::type_identity_t<T> s, const mat<T, C, R>& a) {
        return a * s;
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator-(const mat<T, C, R>& a) {
        if constexpr (C == 3 && R == 4) return {-a[0], -a[1], -a[2]};
        else return detail::map_columns<T, C, R>([&](auto i){return -a[i];});
    }
    template <std::floating_point T, std::size_t N>
    TE_MATH_HOT_INLINE constexpr mat<T, N> operator/(const mat<T, N>& a, const mat<T, N>& b) {
        return a * inverse_unchecked(b);
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr T trace(const mat<T, N>& a) {
        T r = 0;
        for (std::size_t i = 0; i < N; ++i)
            r += a[i][i];
        return r;
    }
    template <std::floating_point T>
    constexpr quat_t<T> quat_cast_unit(const mat<T, 3>& m) {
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
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr mat<T, 4> orthographic_rh_zo(T l, T r, T b, T t, T n, T f) {
        return mat<T,4>{vec<T,4>{T(2)/(r-l),0,0,0},vec<T,4>{0,T(2)/(t-b),0,0},
                        vec<T,4>{0,0,T(1)/(n-f),0},vec<T,4>{-(r+l)/(r-l),-(t+b)/(t-b),n/(n-f),1}};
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
        TE_MATH_HOT_INLINE constexpr rigid_transform operator*(const rigid_transform& b) const {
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
}

namespace te::math {
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr mat<T, N> inverse(const mat<T, N>& a) {
        return inverse_unchecked(a);
    }
    template <std::floating_point T, std::size_t N>
        requires(N >= 2)
    constexpr mat<T, N> affine_inverse(const mat<T, N>& a) {
        assert(a[N - 1][N - 1] == T(1));
        for (std::size_t i = 0; i + 1 < N; ++i)
            assert(a[i][N - 1] == T(0));
        if constexpr (N == 2) {
            const T r = T(1) / a[0].x;
            return {vec<T, 2>{r, T(0)}, vec<T, 2>{-(r * a[1].x), T(1)}};
        } else if constexpr (N == 3) {
            using V = vec<T, 2>;
            using W = vec<T, 3>;
            const auto r = inverse(mat<T, 2>{V{a[0].x, a[0].y}, V{a[1].x, a[1].y}});
            const auto t = -(r * V{a[2].x, a[2].y});
            return {W{r[0], T(0)}, W{r[1], T(0)}, W{t, T(1)}};
        } else if constexpr (N == 4) {
            using V = vec<T, 3>;
            using W = vec<T, 4>;
            const auto r = inverse(mat<T, 3>{V{a[0].x, a[0].y, a[0].z},
                                             V{a[1].x, a[1].y, a[1].z},
                                             V{a[2].x, a[2].y, a[2].z}});
            const auto t = -(r * V{a[3].x, a[3].y, a[3].z});
            return {W{r[0], T(0)}, W{r[1], T(0)}, W{r[2], T(0)}, W{t, T(1)}};
        } else {
            mat<T, N - 1> linear{};
            vec<T, N - 1> translation{};
            for (std::size_t c = 0; c + 1 < N; ++c) {
                for (std::size_t r = 0; r + 1 < N; ++r)
                    linear[c][r] = a[c][r];
                translation[c] = a[N - 1][c];
            }
            const auto inv = inverse(linear);
            const auto t = -(inv * translation);
            mat<T, N> out{};
            for (std::size_t c = 0; c + 1 < N; ++c) {
                for (std::size_t r = 0; r + 1 < N; ++r)
                    out[c][r] = inv[c][r];
                out[N - 1][c] = t[c];
            }
            out[N - 1][N - 1] = T(1);
            return out;
        }
    }
    template <std::floating_point T> constexpr quat_t<T> inverse(quat_t<T> q) {
        return inverse_unchecked(q);
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr T length(quat_t<T> q) {
        return std::sqrt(dot(q, q));
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> normalize(quat_t<T> q) {
        const T inv = T(1) / std::sqrt((q.w*q.w + q.x*q.x) + (q.y*q.y + q.z*q.z));
        return {q.w*inv, q.x*inv, q.y*inv, q.z*inv};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> slerp(quat_t<T> a, quat_t<T> b, T t) {
        return slerp_unit(a, b, t);
    }
    template <std::floating_point T> constexpr bool operator==(quat_t<T> a, quat_t<T> b) {
        return a.w == b.w && a.x == b.x && a.y == b.y && a.z == b.z;
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T> operator-(quat_t<T> a) {
        return {-a.w, -a.x, -a.y, -a.z};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr vec<T, 4> operator*(const quat_t<T>& q, const vec<T, 4>& v) {
        auto r = rotate_unit(q, vec<T, 3>{v.x, v.y, v.z});
        return {r.x, r.y, r.z, v.w};
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr mat<T, 4> mat4_cast_unit(quat_t<T> q) {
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
    }
    struct alignas(16) gpu_vec3_f32 {
        float x, y, z, pad;
    };
    constexpr gpu_vec3_f32 to_gpu_vec3(vec3<> v) {
        return {v.x, v.y, v.z, 0};
    }
    struct alignas(16) gpu_mat3_f32 {
        std::array<gpu_vec3_f32, 3> columns;
    };
    constexpr gpu_mat3_f32 to_gpu_mat3(mat3<> m) {
        return {{to_gpu_vec3(m[0]), to_gpu_vec3(m[1]), to_gpu_vec3(m[2])}};
    }
    static_assert(sizeof(gpu_vec3_f32) == 16 && sizeof(gpu_mat3_f32) == 48);
}

namespace te::math {
    using mat2f = mat<float, 2>;
    using mat2d = mat<double, 2>;
    using mat2b = mat<std::int8_t, 2>;
    using mat2ub = mat<std::uint8_t, 2>;
    using mat2s = mat<std::int16_t, 2>;
    using mat2us = mat<std::uint16_t, 2>;
    using mat2i = mat<std::int32_t, 2>;
    using mat2ui = mat<std::uint32_t, 2>;
    using mat2l = mat<std::int64_t, 2>;
    using mat2ul = mat<std::uint64_t, 2>;
    using mat2ld = mat<long double, 2>;
    using mat3f = mat<float, 3>;
    using mat3d = mat<double, 3>;
    using mat3b = mat<std::int8_t, 3>;
    using mat3ub = mat<std::uint8_t, 3>;
    using mat3s = mat<std::int16_t, 3>;
    using mat3us = mat<std::uint16_t, 3>;
    using mat3i = mat<std::int32_t, 3>;
    using mat3ui = mat<std::uint32_t, 3>;
    using mat3l = mat<std::int64_t, 3>;
    using mat3ul = mat<std::uint64_t, 3>;
    using mat3ld = mat<long double, 3>;
    using mat4f = mat<float, 4>;
    using mat4d = mat<double, 4>;
    using mat4b = mat<std::int8_t, 4>;
    using mat4ub = mat<std::uint8_t, 4>;
    using mat4s = mat<std::int16_t, 4>;
    using mat4us = mat<std::uint16_t, 4>;
    using mat4i = mat<std::int32_t, 4>;
    using mat4ui = mat<std::uint32_t, 4>;
    using mat4l = mat<std::int64_t, 4>;
    using mat4ul = mat<std::uint64_t, 4>;
    using mat4ld = mat<long double, 4>;
    using mat2x2f = mat<float, 2, 2>;
    using mat2x2d = mat<double, 2, 2>;
    using mat2x2b = mat<std::int8_t, 2, 2>;
    using mat2x2ub = mat<std::uint8_t, 2, 2>;
    using mat2x2s = mat<std::int16_t, 2, 2>;
    using mat2x2us = mat<std::uint16_t, 2, 2>;
    using mat2x2i = mat<std::int32_t, 2, 2>;
    using mat2x2ui = mat<std::uint32_t, 2, 2>;
    using mat2x2l = mat<std::int64_t, 2, 2>;
    using mat2x2ul = mat<std::uint64_t, 2, 2>;
    using mat2x2ld = mat<long double, 2, 2>;
    using mat2x3f = mat<float, 2, 3>;
    using mat2x3d = mat<double, 2, 3>;
    using mat2x3b = mat<std::int8_t, 2, 3>;
    using mat2x3ub = mat<std::uint8_t, 2, 3>;
    using mat2x3s = mat<std::int16_t, 2, 3>;
    using mat2x3us = mat<std::uint16_t, 2, 3>;
    using mat2x3i = mat<std::int32_t, 2, 3>;
    using mat2x3ui = mat<std::uint32_t, 2, 3>;
    using mat2x3l = mat<std::int64_t, 2, 3>;
    using mat2x3ul = mat<std::uint64_t, 2, 3>;
    using mat2x3ld = mat<long double, 2, 3>;
    using mat2x4f = mat<float, 2, 4>;
    using mat2x4d = mat<double, 2, 4>;
    using mat2x4b = mat<std::int8_t, 2, 4>;
    using mat2x4ub = mat<std::uint8_t, 2, 4>;
    using mat2x4s = mat<std::int16_t, 2, 4>;
    using mat2x4us = mat<std::uint16_t, 2, 4>;
    using mat2x4i = mat<std::int32_t, 2, 4>;
    using mat2x4ui = mat<std::uint32_t, 2, 4>;
    using mat2x4l = mat<std::int64_t, 2, 4>;
    using mat2x4ul = mat<std::uint64_t, 2, 4>;
    using mat2x4ld = mat<long double, 2, 4>;
    using mat3x2f = mat<float, 3, 2>;
    using mat3x2d = mat<double, 3, 2>;
    using mat3x2b = mat<std::int8_t, 3, 2>;
    using mat3x2ub = mat<std::uint8_t, 3, 2>;
    using mat3x2s = mat<std::int16_t, 3, 2>;
    using mat3x2us = mat<std::uint16_t, 3, 2>;
    using mat3x2i = mat<std::int32_t, 3, 2>;
    using mat3x2ui = mat<std::uint32_t, 3, 2>;
    using mat3x2l = mat<std::int64_t, 3, 2>;
    using mat3x2ul = mat<std::uint64_t, 3, 2>;
    using mat3x2ld = mat<long double, 3, 2>;
    using mat3x3f = mat<float, 3, 3>;
    using mat3x3d = mat<double, 3, 3>;
    using mat3x3b = mat<std::int8_t, 3, 3>;
    using mat3x3ub = mat<std::uint8_t, 3, 3>;
    using mat3x3s = mat<std::int16_t, 3, 3>;
    using mat3x3us = mat<std::uint16_t, 3, 3>;
    using mat3x3i = mat<std::int32_t, 3, 3>;
    using mat3x3ui = mat<std::uint32_t, 3, 3>;
    using mat3x3l = mat<std::int64_t, 3, 3>;
    using mat3x3ul = mat<std::uint64_t, 3, 3>;
    using mat3x3ld = mat<long double, 3, 3>;
    using mat3x4f = mat<float, 3, 4>;
    using mat3x4d = mat<double, 3, 4>;
    using mat3x4b = mat<std::int8_t, 3, 4>;
    using mat3x4ub = mat<std::uint8_t, 3, 4>;
    using mat3x4s = mat<std::int16_t, 3, 4>;
    using mat3x4us = mat<std::uint16_t, 3, 4>;
    using mat3x4i = mat<std::int32_t, 3, 4>;
    using mat3x4ui = mat<std::uint32_t, 3, 4>;
    using mat3x4l = mat<std::int64_t, 3, 4>;
    using mat3x4ul = mat<std::uint64_t, 3, 4>;
    using mat3x4ld = mat<long double, 3, 4>;
    using mat4x2f = mat<float, 4, 2>;
    using mat4x2d = mat<double, 4, 2>;
    using mat4x2b = mat<std::int8_t, 4, 2>;
    using mat4x2ub = mat<std::uint8_t, 4, 2>;
    using mat4x2s = mat<std::int16_t, 4, 2>;
    using mat4x2us = mat<std::uint16_t, 4, 2>;
    using mat4x2i = mat<std::int32_t, 4, 2>;
    using mat4x2ui = mat<std::uint32_t, 4, 2>;
    using mat4x2l = mat<std::int64_t, 4, 2>;
    using mat4x2ul = mat<std::uint64_t, 4, 2>;
    using mat4x2ld = mat<long double, 4, 2>;
    using mat4x3f = mat<float, 4, 3>;
    using mat4x3d = mat<double, 4, 3>;
    using mat4x3b = mat<std::int8_t, 4, 3>;
    using mat4x3ub = mat<std::uint8_t, 4, 3>;
    using mat4x3s = mat<std::int16_t, 4, 3>;
    using mat4x3us = mat<std::uint16_t, 4, 3>;
    using mat4x3i = mat<std::int32_t, 4, 3>;
    using mat4x3ui = mat<std::uint32_t, 4, 3>;
    using mat4x3l = mat<std::int64_t, 4, 3>;
    using mat4x3ul = mat<std::uint64_t, 4, 3>;
    using mat4x3ld = mat<long double, 4, 3>;
    using mat4x4f = mat<float, 4, 4>;
    using mat4x4d = mat<double, 4, 4>;
    using mat4x4b = mat<std::int8_t, 4, 4>;
    using mat4x4ub = mat<std::uint8_t, 4, 4>;
    using mat4x4s = mat<std::int16_t, 4, 4>;
    using mat4x4us = mat<std::uint16_t, 4, 4>;
    using mat4x4i = mat<std::int32_t, 4, 4>;
    using mat4x4ui = mat<std::uint32_t, 4, 4>;
    using mat4x4l = mat<std::int64_t, 4, 4>;
    using mat4x4ul = mat<std::uint64_t, 4, 4>;
    using mat4x4ld = mat<long double, 4, 4>;
    template <std::floating_point T> constexpr T radians(T d) {
        return d * (std::numbers::pi_v<T> / T(180));
    }
    template <std::floating_point T> constexpr T degrees(T r) {
        return r * (T(180) / std::numbers::pi_v<T>);
    }
    template <scalar T> TE_MATH_HOT_INLINE constexpr T saturate(T x) {
        return std::clamp(x, T(0), T(1));
    }
    template <std::floating_point T> constexpr T fract(T x) {
        return x - std::floor(x);
    }
    template <std::floating_point T> constexpr T mod(T x, T y) {
        return x - y * std::floor(x / y);
    }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr T mix(T a, T b, T t) {
        return a * (T(1) - t) + b * t;
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> normalize_or(const vec<T, N>& v, const vec<T, N>& fallback) {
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
    }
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
}

namespace te::math {
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr std::array<T, N> to_array(const vec<T, N>& v) noexcept {
        std::array<T, N> out{};
        for (std::size_t i = 0; i < N; ++i)
            out[i] = v[i];
        return out;
    }
    template <scalar T, std::size_t N>
        requires(N >= 2)
    TE_MATH_HOT_INLINE constexpr vec<T, N> from_array(const std::array<T, N>& a) noexcept {
        return vec<T, N>(a);
    }
    template <scalar T, std::size_t C, std::size_t R>
    TE_MATH_HOT_INLINE constexpr std::array<T, C * R> to_array(const mat<T, C, R>& m) noexcept {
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

}

namespace te::math {
    template <class T, std::size_t N>
        requires(scalar<std::remove_const_t<T>> && N >= 2)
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
    template <std::floating_point T, std::size_t N>
    constexpr bool normalize_batch(soa_view<const T, N> a, soa_view<T, N> out) {
        if (!a.valid() || !out.valid() || a.size() != out.size())
            return false;
        const auto n = a.size();
        if constexpr (N == 2) {
            const auto x = a.planes[0], y = a.planes[1];
            auto ox = out.planes[0], oy = out.planes[1];
            for (std::size_t i = 0; i < n; ++i) {
                const T vx = x[i], vy = y[i];
                const T r = T(1) / std::sqrt(vx * vx + vy * vy);
                ox[i] = vx * r; oy[i] = vy * r;
            }
        } else if constexpr (N == 3 || N == 4) {
            // Bounded scratch stays in L1 and separates reciprocal-length
            // calculation from contiguous output streams.
            constexpr std::size_t block_size = 128;
            std::array<T, block_size> scale;
            for (std::size_t base = 0; base < n; ) {
                const auto count = std::min(block_size, n - base);
                const auto x = a.planes[0].subspan(base, count);
                const auto y = a.planes[1].subspan(base, count);
                const auto z = a.planes[2].subspan(base, count);
                if constexpr (N == 3) {
                    for (std::size_t i = 0; i < count; ++i)
                        scale[i] = T(1) / std::sqrt((x[i]*x[i]+y[i]*y[i])+z[i]*z[i]);
                } else {
                    const auto w = a.planes[3].subspan(base, count);
                    for (std::size_t i = 0; i < count; ++i)
                        scale[i] = T(1) / std::sqrt((x[i]*x[i]+y[i]*y[i])+(z[i]*z[i]+w[i]*w[i]));
                }
                for (std::size_t k = 0; k < N; ++k) {
                    const auto p = a.planes[k].subspan(base, count);
                    auto o = out.planes[k].subspan(base, count);
                    for (std::size_t i = 0; i < count; ++i)
                        o[i] = p[i] * scale[i];
                }
                base += count;
            }
        } else {
            for (std::size_t i = 0; i < n; ++i) {
                const auto v = generate<T, N>([&](auto k) { return a.planes[k][i]; });
                const auto r = normalize_unchecked(v);
                for (std::size_t k = 0; k < N; ++k)
                    out.planes[k][i] = r[k];
            }
        }
        return true;
    }
}

namespace te::math {
#define TM_COMPONENT(fn)                                                                                               \
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> fn(const vec<T, N>& a) {                              \
        return generate<T, N>([&](auto i) { return std::fn(a[i]); });                                                  \
    }
    TM_COMPONENT(sinh)
    TM_COMPONENT(cosh) TM_COMPONENT(tanh) TM_COMPONENT(asinh) TM_COMPONENT(acosh) TM_COMPONENT(atanh)
        TM_COMPONENT(expm1) TM_COMPONENT(log1p) TM_COMPONENT(cbrt)
#undef TM_COMPONENT
        template <std::floating_point T>
        constexpr T round_even(T x) {
#if defined(__has_builtin) && defined(__SSE4_1__)
#if __has_builtin(__builtin_roundevenf) && __has_builtin(__builtin_roundeven)
        // Compiler math builtins, not handwritten SIMD. SSE4.1 targets can lower
        // these to a rounding instruction independent of the ambient rounding mode.
        if !consteval {
            if constexpr (std::same_as<T, float>) return __builtin_roundevenf(x);
            else if constexpr (std::same_as<T, double>) return __builtin_roundeven(x);
        }
#endif
#endif
        // Binary32/64 software path: inspect the fraction directly. This
        // preserves signed zero and avoids fmod/floor calls on baseline ISAs.
        if constexpr (std::numeric_limits<T>::is_iec559 && std::numeric_limits<T>::radix == 2 &&
                      ((sizeof(T) == 4 && std::numeric_limits<T>::digits == 24) ||
                       (sizeof(T) == 8 && std::numeric_limits<T>::digits == 53))) {
            using U = std::conditional_t<sizeof(T) == 4, std::uint32_t, std::uint64_t>;
            constexpr int fraction_bits = std::numeric_limits<T>::digits - 1;
            constexpr int bias = std::numeric_limits<T>::max_exponent - 1;
            constexpr U sign_mask = U(1) << (sizeof(T)*8-1);
            constexpr U one = U(bias) << fraction_bits;
            const U bits = std::bit_cast<U>(x), sign = bits & sign_mask, mag = bits & ~sign_mask;
            const int exponent = int(mag >> fraction_bits) - bias;
            if (exponent >= fraction_bits) return x;
            if (exponent < 0) return std::bit_cast<T>(sign | (mag > (one - (U(1) << fraction_bits)) ? one : U(0)));
            const U unit = U(1) << (fraction_bits - exponent), mask = unit - 1, half = unit >> 1;
            const U remainder = mag & mask;
            U rounded = mag & ~mask;
            // The implicit leading bit is odd for exponent zero.
            if (remainder > half || (remainder == half && (exponent == 0 || (rounded & unit)))) rounded += unit;
            return std::bit_cast<T>(sign | rounded);
        }
        if (!std::isfinite(x) || x == T(0))
            return x;
        T a = std::abs(x), i = std::floor(a), f = a - i;
        if (f > T(.5) || (f == T(.5) && std::fmod(i, T(2)) != T(0)))
            i += T(1);
        return std::copysign(i, x);
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> round_even(const vec<T, N>& a) {
        return generate<T, N>([&](auto i) { return round_even(a[i]); });
    }
    template <scalar T, std::size_t N> constexpr vec<T, N> sign(const vec<T, N>& a) {
        return generate<T, N>([&](auto i) {
            if constexpr (std::unsigned_integral<T>)
                return T(a[i] > 0);
            else if constexpr (small_dimension<N>)
                return a[i] > T(0) ? T(1) : a[i] < T(0) ? T(-1) : T(0);
            else
                return T((a[i] > 0) - (a[i] < 0));
        });
    }
    template <std::floating_point T, std::size_t N> constexpr mask<N> isnan(const vec<T, N>& a) {
        mask<N> r{};
        for (std::size_t i = 0; i < N; ++i)
            r[i] = std::isnan(a[i]);
        return r;
    }
    template <std::floating_point T, std::size_t N> constexpr mask<N> isinf(const vec<T, N>& a) {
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
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> clamp(const vec<T, N>& a, const vec<T, N>& lo, const vec<T, N>& hi) {
        return generate<T, N>([&](auto i) { return std::clamp(a[i], lo[i], hi[i]); });
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> min(const vec<T, N>& a, std::type_identity_t<T> b) {
        return min(a, vec<T, N>(b));
    }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> max(const vec<T, N>& a, std::type_identity_t<T> b) {
        return max(a, vec<T, N>(b));
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> modf(vec<T, N> a, vec<T, N>& whole) {
        return generate<T, N>([&](auto i) { return std::modf(a[i], &whole[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> frexp(vec<T, N> a, vec<int, N>& exponent) {
        return generate<T, N>([&](auto i) { return std::frexp(a[i], &exponent[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr vec<T, N> ldexp(const vec<T, N>& a, const vec<int, N>& exponent) {
        return generate<T, N>([&](auto i) { return std::ldexp(a[i], exponent[i]); });
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> refract(const vec<T, N>& i, const vec<T, N>& n, std::type_identity_t<T> eta) {
        return refract_unit(i, n, eta);
    }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> mix(const vec<T, N>& a, const vec<T, N>& b, mask<N> m) {
        return select(m, b, a);
    }
    template <std::floating_point T, std::size_t N>
    constexpr vec<T, N> step(std::type_identity_t<T> edge, const vec<T, N>& x) {
        return step(vec<T, N>(edge), x);
    }
    template <std::floating_point T, std::size_t N>
    TE_MATH_HOT_INLINE constexpr vec<T, N> smoothstep(std::type_identity_t<T> a, std::type_identity_t<T> b, const vec<T, N>& x) {
        return generate<T,N>([&](auto i){ return smoothstep(a,b,x[i]); });
    }
    template <std::floating_point T, std::size_t N> constexpr T hypot(const vec<T, N>& a) {
        return length_robust(a);
    }
    template <scalar T, std::size_t N> constexpr void fill(vec<T, N>& v, std::type_identity_t<T> x) noexcept {
        v = vec<T, N>(x);
    }
    template <scalar T, std::size_t C, std::size_t R>
    constexpr void fill(mat<T, C, R>& m, std::type_identity_t<T> x) noexcept {
        m.col.fill(vec<T, R>(x));
    }
}

namespace te::math {
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator+=(vec<T, N>& a, std::type_identity_t<T> b) { return a = a + b; }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator-=(vec<T, N>& a, std::type_identity_t<T> b) { return a = a - b; }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator++(vec<T, N>& a) { return a += T(1); }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator++(vec<T, N>& a, int) { auto old = a; ++a; return old; }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator--(vec<T, N>& a) { return a -= T(1); }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator--(vec<T, N>& a, int) { auto old = a; --a; return old; }

    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator+(const mat<T, C, R>& a, std::type_identity_t<T> b) {
        return detail::map_columns<T, C, R>([&](auto i){return a[i] + b;});
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator+(std::type_identity_t<T> b, const mat<T, C, R>& a) { return a + b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator-(const mat<T, C, R>& a, std::type_identity_t<T> b) {
        return detail::map_columns<T, C, R>([&](auto i){return a[i] - b;});
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator-(std::type_identity_t<T> b, const mat<T, C, R>& a) {
        return detail::map_columns<T, C, R>([&](auto i){return b - a[i];});
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R> operator/(std::type_identity_t<T> b, const mat<T, C, R>& a) {
        return detail::map_columns<T, C, R>([&](auto i){return b / a[i];});
    }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator+=(mat<T, C, R>& a, const mat<T, C, R>& b) { return a = a + b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator-=(mat<T, C, R>& a, const mat<T, C, R>& b) { return a = a - b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator+=(mat<T, C, R>& a, std::type_identity_t<T> b) { return a = a + b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator-=(mat<T, C, R>& a, std::type_identity_t<T> b) { return a = a - b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator*=(mat<T, C, R>& a, std::type_identity_t<T> b) { return a = a * b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator/=(mat<T, C, R>& a, std::type_identity_t<T> b) { return a = a / b; }
    template <scalar T, std::size_t C, std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T, C, R>& operator*=(mat<T, C, R>& a, const mat<T, C>& b) { return a = a * b; }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr mat<T, N>& operator/=(mat<T, N>& a, const mat<T, N>& b) { return a = a / b; }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator/(const mat<T, N>& a, vec<T, N> b) { return inverse_unchecked(a) * b; }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N> operator/(vec<T, N> a, const mat<T, N>& b) { return a * inverse_unchecked(b); }
    template <scalar T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator*=(vec<T, N>& a, const mat<T, N>& b) { return a = a * b; }
    template <std::floating_point T, std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T, N>& operator/=(vec<T, N>& a, const mat<T, N>& b) { return a = a / b; }

    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T>& operator+=(quat_t<T>& a, quat_t<T> b) { return a = a + b; }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T>& operator-=(quat_t<T>& a, quat_t<T> b) { return a = a - b; }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T>& operator*=(quat_t<T>& a, quat_t<T> b) { return a = a * b; }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T>& operator*=(quat_t<T>& a, std::type_identity_t<T> b) { return a = a * b; }
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr quat_t<T>& operator/=(quat_t<T>& a, std::type_identity_t<T> b) { return a = a / b; }

#define TE_MATH_INTEGER_SCALAR_OP(op) \
    template <std::integral T, std::size_t N> requires scalar<T> \
    TE_MATH_HOT_INLINE constexpr vec<T, N> operator op(const vec<T, N>& a, std::type_identity_t<T> b) { return generate<T, N>([&](auto i){return a[i] op b;}); } \
    template <std::integral T, std::size_t N> requires scalar<T> \
    TE_MATH_HOT_INLINE constexpr vec<T, N> operator op(std::type_identity_t<T> a, const vec<T, N>& b) { return generate<T, N>([&](auto i){return a op b[i];}); }
    TE_MATH_INTEGER_SCALAR_OP(%)
    TE_MATH_INTEGER_SCALAR_OP(&)
    TE_MATH_INTEGER_SCALAR_OP(|)
    TE_MATH_INTEGER_SCALAR_OP(^)
    TE_MATH_INTEGER_SCALAR_OP(<<)
    TE_MATH_INTEGER_SCALAR_OP(>>)
#undef TE_MATH_INTEGER_SCALAR_OP
    template <std::integral T, std::size_t N> requires scalar<T>
    constexpr vec<T, N> operator~(const vec<T, N>& a) { return generate<T, N>([&](auto i){return ~a[i];}); }
    template <std::integral T, std::size_t N> requires scalar<T>
    constexpr vec<T, N> operator<<(const vec<T, N>& a, const vec<T, N>& b) { return generate<T, N>([&](auto i){return a[i] << b[i];}); }
    template <std::integral T, std::size_t N> requires scalar<T>
    constexpr vec<T, N> operator>>(const vec<T, N>& a, const vec<T, N>& b) { return generate<T, N>([&](auto i){return a[i] >> b[i];}); }
#define TE_MATH_INTEGER_ASSIGN(op, base) \
    template <std::integral T, std::size_t N> requires scalar<T> \
    TE_MATH_HOT_INLINE constexpr vec<T, N>& operator op(vec<T, N>& a, const vec<T, N>& b) { return a = a base b; } \
    template <std::integral T, std::size_t N> requires scalar<T> \
    TE_MATH_HOT_INLINE constexpr vec<T, N>& operator op(vec<T, N>& a, std::type_identity_t<T> b) { return a = a base b; }
    TE_MATH_INTEGER_ASSIGN(%=, %)
    TE_MATH_INTEGER_ASSIGN(&=, &)
    TE_MATH_INTEGER_ASSIGN(|=, |)
    TE_MATH_INTEGER_ASSIGN(^=, ^)
    TE_MATH_INTEGER_ASSIGN(<<=, <<)
    TE_MATH_INTEGER_ASSIGN(>>=, >>)
#undef TE_MATH_INTEGER_ASSIGN
}

namespace te::math::colors {
    namespace detail_palette {
        constexpr color rgb8(unsigned r, unsigned g, unsigned b) noexcept {
            return {float(r) / 255.f, float(g) / 255.f, float(b) / 255.f, 1.f};
        }
    }
    struct named_color { std::string_view name; color value; };
    inline constexpr color ALICEBLUE = detail_palette::rgb8(240, 248, 255);
    inline constexpr color ANTIQUEWHITE = detail_palette::rgb8(250, 235, 215);
    inline constexpr color ANTIQUEWHITE1 = detail_palette::rgb8(255, 239, 219);
    inline constexpr color ANTIQUEWHITE2 = detail_palette::rgb8(238, 223, 204);
    inline constexpr color ANTIQUEWHITE3 = detail_palette::rgb8(205, 192, 176);
    inline constexpr color ANTIQUEWHITE4 = detail_palette::rgb8(139, 131, 120);
    inline constexpr color AQUA = detail_palette::rgb8(0, 255, 255);
    inline constexpr color AQUAMARINE = detail_palette::rgb8(127, 255, 212);
    inline constexpr color AQUAMARINE1 = detail_palette::rgb8(127, 255, 212);
    inline constexpr color AQUAMARINE2 = detail_palette::rgb8(118, 238, 198);
    inline constexpr color AQUAMARINE3 = detail_palette::rgb8(102, 205, 170);
    inline constexpr color AQUAMARINE4 = detail_palette::rgb8(69, 139, 116);
    inline constexpr color AZURE = detail_palette::rgb8(240, 255, 255);
    inline constexpr color AZURE1 = detail_palette::rgb8(240, 255, 255);
    inline constexpr color AZURE2 = detail_palette::rgb8(224, 238, 238);
    inline constexpr color AZURE3 = detail_palette::rgb8(193, 205, 205);
    inline constexpr color AZURE4 = detail_palette::rgb8(131, 139, 139);
    inline constexpr color BEIGE = detail_palette::rgb8(245, 245, 220);
    inline constexpr color BISQUE = detail_palette::rgb8(255, 228, 196);
    inline constexpr color BISQUE1 = detail_palette::rgb8(255, 228, 196);
    inline constexpr color BISQUE2 = detail_palette::rgb8(238, 213, 183);
    inline constexpr color BISQUE3 = detail_palette::rgb8(205, 183, 158);
    inline constexpr color BISQUE4 = detail_palette::rgb8(139, 125, 107);
    inline constexpr color BLACK = detail_palette::rgb8(0, 0, 0);
    inline constexpr color BLANCHEDALMOND = detail_palette::rgb8(255, 235, 205);
    inline constexpr color BLUE = detail_palette::rgb8(0, 0, 255);
    inline constexpr color BLUE1 = detail_palette::rgb8(0, 0, 255);
    inline constexpr color BLUE2 = detail_palette::rgb8(0, 0, 238);
    inline constexpr color BLUE3 = detail_palette::rgb8(0, 0, 205);
    inline constexpr color BLUE4 = detail_palette::rgb8(0, 0, 139);
    inline constexpr color BLUEVIOLET = detail_palette::rgb8(138, 43, 226);
    inline constexpr color BROWN = detail_palette::rgb8(165, 42, 42);
    inline constexpr color BROWN1 = detail_palette::rgb8(255, 64, 64);
    inline constexpr color BROWN2 = detail_palette::rgb8(238, 59, 59);
    inline constexpr color BROWN3 = detail_palette::rgb8(205, 51, 51);
    inline constexpr color BROWN4 = detail_palette::rgb8(139, 35, 35);
    inline constexpr color BURLYWOOD = detail_palette::rgb8(222, 184, 135);
    inline constexpr color BURLYWOOD1 = detail_palette::rgb8(255, 211, 155);
    inline constexpr color BURLYWOOD2 = detail_palette::rgb8(238, 197, 145);
    inline constexpr color BURLYWOOD3 = detail_palette::rgb8(205, 170, 125);
    inline constexpr color BURLYWOOD4 = detail_palette::rgb8(139, 115, 85);
    inline constexpr color CADETBLUE = detail_palette::rgb8(95, 158, 160);
    inline constexpr color CADETBLUE1 = detail_palette::rgb8(152, 245, 255);
    inline constexpr color CADETBLUE2 = detail_palette::rgb8(142, 229, 238);
    inline constexpr color CADETBLUE3 = detail_palette::rgb8(122, 197, 205);
    inline constexpr color CADETBLUE4 = detail_palette::rgb8(83, 134, 139);
    inline constexpr color CHARTREUSE = detail_palette::rgb8(127, 255, 0);
    inline constexpr color CHARTREUSE1 = detail_palette::rgb8(127, 255, 0);
    inline constexpr color CHARTREUSE2 = detail_palette::rgb8(118, 238, 0);
    inline constexpr color CHARTREUSE3 = detail_palette::rgb8(102, 205, 0);
    inline constexpr color CHARTREUSE4 = detail_palette::rgb8(69, 139, 0);
    inline constexpr color CHOCOLATE = detail_palette::rgb8(210, 105, 30);
    inline constexpr color CHOCOLATE1 = detail_palette::rgb8(255, 127, 36);
    inline constexpr color CHOCOLATE2 = detail_palette::rgb8(238, 118, 33);
    inline constexpr color CHOCOLATE3 = detail_palette::rgb8(205, 102, 29);
    inline constexpr color CHOCOLATE4 = detail_palette::rgb8(139, 69, 19);
    inline constexpr color CORAL = detail_palette::rgb8(255, 127, 80);
    inline constexpr color CORAL1 = detail_palette::rgb8(255, 114, 86);
    inline constexpr color CORAL2 = detail_palette::rgb8(238, 106, 80);
    inline constexpr color CORAL3 = detail_palette::rgb8(205, 91, 69);
    inline constexpr color CORAL4 = detail_palette::rgb8(139, 62, 47);
    inline constexpr color CORNFLOWERBLUE = detail_palette::rgb8(100, 149, 237);
    inline constexpr color CORNSILK = detail_palette::rgb8(255, 248, 220);
    inline constexpr color CORNSILK1 = detail_palette::rgb8(255, 248, 220);
    inline constexpr color CORNSILK2 = detail_palette::rgb8(238, 232, 205);
    inline constexpr color CORNSILK3 = detail_palette::rgb8(205, 200, 177);
    inline constexpr color CORNSILK4 = detail_palette::rgb8(139, 136, 120);
    inline constexpr color CRIMSON = detail_palette::rgb8(220, 20, 60);
    inline constexpr color CYAN = detail_palette::rgb8(0, 255, 255);
    inline constexpr color CYAN1 = detail_palette::rgb8(0, 255, 255);
    inline constexpr color CYAN2 = detail_palette::rgb8(0, 238, 238);
    inline constexpr color CYAN3 = detail_palette::rgb8(0, 205, 205);
    inline constexpr color CYAN4 = detail_palette::rgb8(0, 139, 139);
    inline constexpr color DARKBLUE = detail_palette::rgb8(0, 0, 139);
    inline constexpr color DARKCYAN = detail_palette::rgb8(0, 139, 139);
    inline constexpr color DARKGOLDENROD = detail_palette::rgb8(184, 134, 11);
    inline constexpr color DARKGOLDENROD1 = detail_palette::rgb8(255, 185, 15);
    inline constexpr color DARKGOLDENROD2 = detail_palette::rgb8(238, 173, 14);
    inline constexpr color DARKGOLDENROD3 = detail_palette::rgb8(205, 149, 12);
    inline constexpr color DARKGOLDENROD4 = detail_palette::rgb8(139, 101, 8);
    inline constexpr color DARKGRAY = detail_palette::rgb8(169, 169, 169);
    inline constexpr color DARKGREEN = detail_palette::rgb8(0, 100, 0);
    inline constexpr color DARKGREY = detail_palette::rgb8(169, 169, 169);
    inline constexpr color DARKKHAKI = detail_palette::rgb8(189, 183, 107);
    inline constexpr color DARKMAGENTA = detail_palette::rgb8(139, 0, 139);
    inline constexpr color DARKOLIVEGREEN = detail_palette::rgb8(85, 107, 47);
    inline constexpr color DARKOLIVEGREEN1 = detail_palette::rgb8(202, 255, 112);
    inline constexpr color DARKOLIVEGREEN2 = detail_palette::rgb8(188, 238, 104);
    inline constexpr color DARKOLIVEGREEN3 = detail_palette::rgb8(162, 205, 90);
    inline constexpr color DARKOLIVEGREEN4 = detail_palette::rgb8(110, 139, 61);
    inline constexpr color DARKORANGE = detail_palette::rgb8(255, 140, 0);
    inline constexpr color DARKORANGE1 = detail_palette::rgb8(255, 127, 0);
    inline constexpr color DARKORANGE2 = detail_palette::rgb8(238, 118, 0);
    inline constexpr color DARKORANGE3 = detail_palette::rgb8(205, 102, 0);
    inline constexpr color DARKORANGE4 = detail_palette::rgb8(139, 69, 0);
    inline constexpr color DARKORCHID = detail_palette::rgb8(153, 50, 204);
    inline constexpr color DARKORCHID1 = detail_palette::rgb8(191, 62, 255);
    inline constexpr color DARKORCHID2 = detail_palette::rgb8(178, 58, 238);
    inline constexpr color DARKORCHID3 = detail_palette::rgb8(154, 50, 205);
    inline constexpr color DARKORCHID4 = detail_palette::rgb8(104, 34, 139);
    inline constexpr color DARKRED = detail_palette::rgb8(139, 0, 0);
    inline constexpr color DARKSALMON = detail_palette::rgb8(233, 150, 122);
    inline constexpr color DARKSEAGREEN = detail_palette::rgb8(143, 188, 143);
    inline constexpr color DARKSEAGREEN1 = detail_palette::rgb8(193, 255, 193);
    inline constexpr color DARKSEAGREEN2 = detail_palette::rgb8(180, 238, 180);
    inline constexpr color DARKSEAGREEN3 = detail_palette::rgb8(155, 205, 155);
    inline constexpr color DARKSEAGREEN4 = detail_palette::rgb8(105, 139, 105);
    inline constexpr color DARKSLATEBLUE = detail_palette::rgb8(72, 61, 139);
    inline constexpr color DARKSLATEGRAY = detail_palette::rgb8(47, 79, 79);
    inline constexpr color DARKSLATEGRAY1 = detail_palette::rgb8(151, 255, 255);
    inline constexpr color DARKSLATEGRAY2 = detail_palette::rgb8(141, 238, 238);
    inline constexpr color DARKSLATEGRAY3 = detail_palette::rgb8(121, 205, 205);
    inline constexpr color DARKSLATEGRAY4 = detail_palette::rgb8(82, 139, 139);
    inline constexpr color DARKSLATEGREY = detail_palette::rgb8(47, 79, 79);
    inline constexpr color DARKTURQUOISE = detail_palette::rgb8(0, 206, 209);
    inline constexpr color DARKVIOLET = detail_palette::rgb8(148, 0, 211);
    inline constexpr color DEBIANRED = detail_palette::rgb8(215, 7, 81);
    inline constexpr color DEEPPINK = detail_palette::rgb8(255, 20, 147);
    inline constexpr color DEEPPINK1 = detail_palette::rgb8(255, 20, 147);
    inline constexpr color DEEPPINK2 = detail_palette::rgb8(238, 18, 137);
    inline constexpr color DEEPPINK3 = detail_palette::rgb8(205, 16, 118);
    inline constexpr color DEEPPINK4 = detail_palette::rgb8(139, 10, 80);
    inline constexpr color DEEPSKYBLUE = detail_palette::rgb8(0, 191, 255);
    inline constexpr color DEEPSKYBLUE1 = detail_palette::rgb8(0, 191, 255);
    inline constexpr color DEEPSKYBLUE2 = detail_palette::rgb8(0, 178, 238);
    inline constexpr color DEEPSKYBLUE3 = detail_palette::rgb8(0, 154, 205);
    inline constexpr color DEEPSKYBLUE4 = detail_palette::rgb8(0, 104, 139);
    inline constexpr color DIMGRAY = detail_palette::rgb8(105, 105, 105);
    inline constexpr color DIMGREY = detail_palette::rgb8(105, 105, 105);
    inline constexpr color DODGERBLUE = detail_palette::rgb8(30, 144, 255);
    inline constexpr color DODGERBLUE1 = detail_palette::rgb8(30, 144, 255);
    inline constexpr color DODGERBLUE2 = detail_palette::rgb8(28, 134, 238);
    inline constexpr color DODGERBLUE3 = detail_palette::rgb8(24, 116, 205);
    inline constexpr color DODGERBLUE4 = detail_palette::rgb8(16, 78, 139);
    inline constexpr color FIREBRICK = detail_palette::rgb8(178, 34, 34);
    inline constexpr color FIREBRICK1 = detail_palette::rgb8(255, 48, 48);
    inline constexpr color FIREBRICK2 = detail_palette::rgb8(238, 44, 44);
    inline constexpr color FIREBRICK3 = detail_palette::rgb8(205, 38, 38);
    inline constexpr color FIREBRICK4 = detail_palette::rgb8(139, 26, 26);
    inline constexpr color FLORALWHITE = detail_palette::rgb8(255, 250, 240);
    inline constexpr color FORESTGREEN = detail_palette::rgb8(34, 139, 34);
    inline constexpr color FUCHSIA = detail_palette::rgb8(255, 0, 255);
    inline constexpr color GAINSBORO = detail_palette::rgb8(220, 220, 220);
    inline constexpr color GHOSTWHITE = detail_palette::rgb8(248, 248, 255);
    inline constexpr color GOLD = detail_palette::rgb8(255, 215, 0);
    inline constexpr color GOLD1 = detail_palette::rgb8(255, 215, 0);
    inline constexpr color GOLD2 = detail_palette::rgb8(238, 201, 0);
    inline constexpr color GOLD3 = detail_palette::rgb8(205, 173, 0);
    inline constexpr color GOLD4 = detail_palette::rgb8(139, 117, 0);
    inline constexpr color GOLDENROD = detail_palette::rgb8(218, 165, 32);
    inline constexpr color GOLDENROD1 = detail_palette::rgb8(255, 193, 37);
    inline constexpr color GOLDENROD2 = detail_palette::rgb8(238, 180, 34);
    inline constexpr color GOLDENROD3 = detail_palette::rgb8(205, 155, 29);
    inline constexpr color GOLDENROD4 = detail_palette::rgb8(139, 105, 20);
    inline constexpr color GRAY = detail_palette::rgb8(128, 128, 128);
    inline constexpr color GRAY0 = detail_palette::rgb8(0, 0, 0);
    inline constexpr color GRAY1 = detail_palette::rgb8(3, 3, 3);
    inline constexpr color GRAY10 = detail_palette::rgb8(26, 26, 26);
    inline constexpr color GRAY100 = detail_palette::rgb8(255, 255, 255);
    inline constexpr color GRAY11 = detail_palette::rgb8(28, 28, 28);
    inline constexpr color GRAY12 = detail_palette::rgb8(31, 31, 31);
    inline constexpr color GRAY13 = detail_palette::rgb8(33, 33, 33);
    inline constexpr color GRAY14 = detail_palette::rgb8(36, 36, 36);
    inline constexpr color GRAY15 = detail_palette::rgb8(38, 38, 38);
    inline constexpr color GRAY16 = detail_palette::rgb8(41, 41, 41);
    inline constexpr color GRAY17 = detail_palette::rgb8(43, 43, 43);
    inline constexpr color GRAY18 = detail_palette::rgb8(46, 46, 46);
    inline constexpr color GRAY19 = detail_palette::rgb8(48, 48, 48);
    inline constexpr color GRAY2 = detail_palette::rgb8(5, 5, 5);
    inline constexpr color GRAY20 = detail_palette::rgb8(51, 51, 51);
    inline constexpr color GRAY21 = detail_palette::rgb8(54, 54, 54);
    inline constexpr color GRAY22 = detail_palette::rgb8(56, 56, 56);
    inline constexpr color GRAY23 = detail_palette::rgb8(59, 59, 59);
    inline constexpr color GRAY24 = detail_palette::rgb8(61, 61, 61);
    inline constexpr color GRAY25 = detail_palette::rgb8(64, 64, 64);
    inline constexpr color GRAY26 = detail_palette::rgb8(66, 66, 66);
    inline constexpr color GRAY27 = detail_palette::rgb8(69, 69, 69);
    inline constexpr color GRAY28 = detail_palette::rgb8(71, 71, 71);
    inline constexpr color GRAY29 = detail_palette::rgb8(74, 74, 74);
    inline constexpr color GRAY3 = detail_palette::rgb8(8, 8, 8);
    inline constexpr color GRAY30 = detail_palette::rgb8(77, 77, 77);
    inline constexpr color GRAY31 = detail_palette::rgb8(79, 79, 79);
    inline constexpr color GRAY32 = detail_palette::rgb8(82, 82, 82);
    inline constexpr color GRAY33 = detail_palette::rgb8(84, 84, 84);
    inline constexpr color GRAY34 = detail_palette::rgb8(87, 87, 87);
    inline constexpr color GRAY35 = detail_palette::rgb8(89, 89, 89);
    inline constexpr color GRAY36 = detail_palette::rgb8(92, 92, 92);
    inline constexpr color GRAY37 = detail_palette::rgb8(94, 94, 94);
    inline constexpr color GRAY38 = detail_palette::rgb8(97, 97, 97);
    inline constexpr color GRAY39 = detail_palette::rgb8(99, 99, 99);
    inline constexpr color GRAY4 = detail_palette::rgb8(10, 10, 10);
    inline constexpr color GRAY40 = detail_palette::rgb8(102, 102, 102);
    inline constexpr color GRAY41 = detail_palette::rgb8(105, 105, 105);
    inline constexpr color GRAY42 = detail_palette::rgb8(107, 107, 107);
    inline constexpr color GRAY43 = detail_palette::rgb8(110, 110, 110);
    inline constexpr color GRAY44 = detail_palette::rgb8(112, 112, 112);
    inline constexpr color GRAY45 = detail_palette::rgb8(115, 115, 115);
    inline constexpr color GRAY46 = detail_palette::rgb8(117, 117, 117);
    inline constexpr color GRAY47 = detail_palette::rgb8(120, 120, 120);
    inline constexpr color GRAY48 = detail_palette::rgb8(122, 122, 122);
    inline constexpr color GRAY49 = detail_palette::rgb8(125, 125, 125);
    inline constexpr color GRAY5 = detail_palette::rgb8(13, 13, 13);
    inline constexpr color GRAY50 = detail_palette::rgb8(127, 127, 127);
    inline constexpr color GRAY51 = detail_palette::rgb8(130, 130, 130);
    inline constexpr color GRAY52 = detail_palette::rgb8(133, 133, 133);
    inline constexpr color GRAY53 = detail_palette::rgb8(135, 135, 135);
    inline constexpr color GRAY54 = detail_palette::rgb8(138, 138, 138);
    inline constexpr color GRAY55 = detail_palette::rgb8(140, 140, 140);
    inline constexpr color GRAY56 = detail_palette::rgb8(143, 143, 143);
    inline constexpr color GRAY57 = detail_palette::rgb8(145, 145, 145);
    inline constexpr color GRAY58 = detail_palette::rgb8(148, 148, 148);
    inline constexpr color GRAY59 = detail_palette::rgb8(150, 150, 150);
    inline constexpr color GRAY6 = detail_palette::rgb8(15, 15, 15);
    inline constexpr color GRAY60 = detail_palette::rgb8(153, 153, 153);
    inline constexpr color GRAY61 = detail_palette::rgb8(156, 156, 156);
    inline constexpr color GRAY62 = detail_palette::rgb8(158, 158, 158);
    inline constexpr color GRAY63 = detail_palette::rgb8(161, 161, 161);
    inline constexpr color GRAY64 = detail_palette::rgb8(163, 163, 163);
    inline constexpr color GRAY65 = detail_palette::rgb8(166, 166, 166);
    inline constexpr color GRAY66 = detail_palette::rgb8(168, 168, 168);
    inline constexpr color GRAY67 = detail_palette::rgb8(171, 171, 171);
    inline constexpr color GRAY68 = detail_palette::rgb8(173, 173, 173);
    inline constexpr color GRAY69 = detail_palette::rgb8(176, 176, 176);
    inline constexpr color GRAY7 = detail_palette::rgb8(18, 18, 18);
    inline constexpr color GRAY70 = detail_palette::rgb8(179, 179, 179);
    inline constexpr color GRAY71 = detail_palette::rgb8(181, 181, 181);
    inline constexpr color GRAY72 = detail_palette::rgb8(184, 184, 184);
    inline constexpr color GRAY73 = detail_palette::rgb8(186, 186, 186);
    inline constexpr color GRAY74 = detail_palette::rgb8(189, 189, 189);
    inline constexpr color GRAY75 = detail_palette::rgb8(191, 191, 191);
    inline constexpr color GRAY76 = detail_palette::rgb8(194, 194, 194);
    inline constexpr color GRAY77 = detail_palette::rgb8(196, 196, 196);
    inline constexpr color GRAY78 = detail_palette::rgb8(199, 199, 199);
    inline constexpr color GRAY79 = detail_palette::rgb8(201, 201, 201);
    inline constexpr color GRAY8 = detail_palette::rgb8(20, 20, 20);
    inline constexpr color GRAY80 = detail_palette::rgb8(204, 204, 204);
    inline constexpr color GRAY81 = detail_palette::rgb8(207, 207, 207);
    inline constexpr color GRAY82 = detail_palette::rgb8(209, 209, 209);
    inline constexpr color GRAY83 = detail_palette::rgb8(212, 212, 212);
    inline constexpr color GRAY84 = detail_palette::rgb8(214, 214, 214);
    inline constexpr color GRAY85 = detail_palette::rgb8(217, 217, 217);
    inline constexpr color GRAY86 = detail_palette::rgb8(219, 219, 219);
    inline constexpr color GRAY87 = detail_palette::rgb8(222, 222, 222);
    inline constexpr color GRAY88 = detail_palette::rgb8(224, 224, 224);
    inline constexpr color GRAY89 = detail_palette::rgb8(227, 227, 227);
    inline constexpr color GRAY9 = detail_palette::rgb8(23, 23, 23);
    inline constexpr color GRAY90 = detail_palette::rgb8(229, 229, 229);
    inline constexpr color GRAY91 = detail_palette::rgb8(232, 232, 232);
    inline constexpr color GRAY92 = detail_palette::rgb8(235, 235, 235);
    inline constexpr color GRAY93 = detail_palette::rgb8(237, 237, 237);
    inline constexpr color GRAY94 = detail_palette::rgb8(240, 240, 240);
    inline constexpr color GRAY95 = detail_palette::rgb8(242, 242, 242);
    inline constexpr color GRAY96 = detail_palette::rgb8(245, 245, 245);
    inline constexpr color GRAY97 = detail_palette::rgb8(247, 247, 247);
    inline constexpr color GRAY98 = detail_palette::rgb8(250, 250, 250);
    inline constexpr color GRAY99 = detail_palette::rgb8(252, 252, 252);
    inline constexpr color GREEN = detail_palette::rgb8(0, 128, 0);
    inline constexpr color GREEN1 = detail_palette::rgb8(0, 255, 0);
    inline constexpr color GREEN2 = detail_palette::rgb8(0, 238, 0);
    inline constexpr color GREEN3 = detail_palette::rgb8(0, 205, 0);
    inline constexpr color GREEN4 = detail_palette::rgb8(0, 139, 0);
    inline constexpr color GREENYELLOW = detail_palette::rgb8(173, 255, 47);
    inline constexpr color GREY = detail_palette::rgb8(128, 128, 128);
    inline constexpr color GREY0 = detail_palette::rgb8(0, 0, 0);
    inline constexpr color GREY1 = detail_palette::rgb8(3, 3, 3);
    inline constexpr color GREY10 = detail_palette::rgb8(26, 26, 26);
    inline constexpr color GREY100 = detail_palette::rgb8(255, 255, 255);
    inline constexpr color GREY11 = detail_palette::rgb8(28, 28, 28);
    inline constexpr color GREY12 = detail_palette::rgb8(31, 31, 31);
    inline constexpr color GREY13 = detail_palette::rgb8(33, 33, 33);
    inline constexpr color GREY14 = detail_palette::rgb8(36, 36, 36);
    inline constexpr color GREY15 = detail_palette::rgb8(38, 38, 38);
    inline constexpr color GREY16 = detail_palette::rgb8(41, 41, 41);
    inline constexpr color GREY17 = detail_palette::rgb8(43, 43, 43);
    inline constexpr color GREY18 = detail_palette::rgb8(46, 46, 46);
    inline constexpr color GREY19 = detail_palette::rgb8(48, 48, 48);
    inline constexpr color GREY2 = detail_palette::rgb8(5, 5, 5);
    inline constexpr color GREY20 = detail_palette::rgb8(51, 51, 51);
    inline constexpr color GREY21 = detail_palette::rgb8(54, 54, 54);
    inline constexpr color GREY22 = detail_palette::rgb8(56, 56, 56);
    inline constexpr color GREY23 = detail_palette::rgb8(59, 59, 59);
    inline constexpr color GREY24 = detail_palette::rgb8(61, 61, 61);
    inline constexpr color GREY25 = detail_palette::rgb8(64, 64, 64);
    inline constexpr color GREY26 = detail_palette::rgb8(66, 66, 66);
    inline constexpr color GREY27 = detail_palette::rgb8(69, 69, 69);
    inline constexpr color GREY28 = detail_palette::rgb8(71, 71, 71);
    inline constexpr color GREY29 = detail_palette::rgb8(74, 74, 74);
    inline constexpr color GREY3 = detail_palette::rgb8(8, 8, 8);
    inline constexpr color GREY30 = detail_palette::rgb8(77, 77, 77);
    inline constexpr color GREY31 = detail_palette::rgb8(79, 79, 79);
    inline constexpr color GREY32 = detail_palette::rgb8(82, 82, 82);
    inline constexpr color GREY33 = detail_palette::rgb8(84, 84, 84);
    inline constexpr color GREY34 = detail_palette::rgb8(87, 87, 87);
    inline constexpr color GREY35 = detail_palette::rgb8(89, 89, 89);
    inline constexpr color GREY36 = detail_palette::rgb8(92, 92, 92);
    inline constexpr color GREY37 = detail_palette::rgb8(94, 94, 94);
    inline constexpr color GREY38 = detail_palette::rgb8(97, 97, 97);
    inline constexpr color GREY39 = detail_palette::rgb8(99, 99, 99);
    inline constexpr color GREY4 = detail_palette::rgb8(10, 10, 10);
    inline constexpr color GREY40 = detail_palette::rgb8(102, 102, 102);
    inline constexpr color GREY41 = detail_palette::rgb8(105, 105, 105);
    inline constexpr color GREY42 = detail_palette::rgb8(107, 107, 107);
    inline constexpr color GREY43 = detail_palette::rgb8(110, 110, 110);
    inline constexpr color GREY44 = detail_palette::rgb8(112, 112, 112);
    inline constexpr color GREY45 = detail_palette::rgb8(115, 115, 115);
    inline constexpr color GREY46 = detail_palette::rgb8(117, 117, 117);
    inline constexpr color GREY47 = detail_palette::rgb8(120, 120, 120);
    inline constexpr color GREY48 = detail_palette::rgb8(122, 122, 122);
    inline constexpr color GREY49 = detail_palette::rgb8(125, 125, 125);
    inline constexpr color GREY5 = detail_palette::rgb8(13, 13, 13);
    inline constexpr color GREY50 = detail_palette::rgb8(127, 127, 127);
    inline constexpr color GREY51 = detail_palette::rgb8(130, 130, 130);
    inline constexpr color GREY52 = detail_palette::rgb8(133, 133, 133);
    inline constexpr color GREY53 = detail_palette::rgb8(135, 135, 135);
    inline constexpr color GREY54 = detail_palette::rgb8(138, 138, 138);
    inline constexpr color GREY55 = detail_palette::rgb8(140, 140, 140);
    inline constexpr color GREY56 = detail_palette::rgb8(143, 143, 143);
    inline constexpr color GREY57 = detail_palette::rgb8(145, 145, 145);
    inline constexpr color GREY58 = detail_palette::rgb8(148, 148, 148);
    inline constexpr color GREY59 = detail_palette::rgb8(150, 150, 150);
    inline constexpr color GREY6 = detail_palette::rgb8(15, 15, 15);
    inline constexpr color GREY60 = detail_palette::rgb8(153, 153, 153);
    inline constexpr color GREY61 = detail_palette::rgb8(156, 156, 156);
    inline constexpr color GREY62 = detail_palette::rgb8(158, 158, 158);
    inline constexpr color GREY63 = detail_palette::rgb8(161, 161, 161);
    inline constexpr color GREY64 = detail_palette::rgb8(163, 163, 163);
    inline constexpr color GREY65 = detail_palette::rgb8(166, 166, 166);
    inline constexpr color GREY66 = detail_palette::rgb8(168, 168, 168);
    inline constexpr color GREY67 = detail_palette::rgb8(171, 171, 171);
    inline constexpr color GREY68 = detail_palette::rgb8(173, 173, 173);
    inline constexpr color GREY69 = detail_palette::rgb8(176, 176, 176);
    inline constexpr color GREY7 = detail_palette::rgb8(18, 18, 18);
    inline constexpr color GREY70 = detail_palette::rgb8(179, 179, 179);
    inline constexpr color GREY71 = detail_palette::rgb8(181, 181, 181);
    inline constexpr color GREY72 = detail_palette::rgb8(184, 184, 184);
    inline constexpr color GREY73 = detail_palette::rgb8(186, 186, 186);
    inline constexpr color GREY74 = detail_palette::rgb8(189, 189, 189);
    inline constexpr color GREY75 = detail_palette::rgb8(191, 191, 191);
    inline constexpr color GREY76 = detail_palette::rgb8(194, 194, 194);
    inline constexpr color GREY77 = detail_palette::rgb8(196, 196, 196);
    inline constexpr color GREY78 = detail_palette::rgb8(199, 199, 199);
    inline constexpr color GREY79 = detail_palette::rgb8(201, 201, 201);
    inline constexpr color GREY8 = detail_palette::rgb8(20, 20, 20);
    inline constexpr color GREY80 = detail_palette::rgb8(204, 204, 204);
    inline constexpr color GREY81 = detail_palette::rgb8(207, 207, 207);
    inline constexpr color GREY82 = detail_palette::rgb8(209, 209, 209);
    inline constexpr color GREY83 = detail_palette::rgb8(212, 212, 212);
    inline constexpr color GREY84 = detail_palette::rgb8(214, 214, 214);
    inline constexpr color GREY85 = detail_palette::rgb8(217, 217, 217);
    inline constexpr color GREY86 = detail_palette::rgb8(219, 219, 219);
    inline constexpr color GREY87 = detail_palette::rgb8(222, 222, 222);
    inline constexpr color GREY88 = detail_palette::rgb8(224, 224, 224);
    inline constexpr color GREY89 = detail_palette::rgb8(227, 227, 227);
    inline constexpr color GREY9 = detail_palette::rgb8(23, 23, 23);
    inline constexpr color GREY90 = detail_palette::rgb8(229, 229, 229);
    inline constexpr color GREY91 = detail_palette::rgb8(232, 232, 232);
    inline constexpr color GREY92 = detail_palette::rgb8(235, 235, 235);
    inline constexpr color GREY93 = detail_palette::rgb8(237, 237, 237);
    inline constexpr color GREY94 = detail_palette::rgb8(240, 240, 240);
    inline constexpr color GREY95 = detail_palette::rgb8(242, 242, 242);
    inline constexpr color GREY96 = detail_palette::rgb8(245, 245, 245);
    inline constexpr color GREY97 = detail_palette::rgb8(247, 247, 247);
    inline constexpr color GREY98 = detail_palette::rgb8(250, 250, 250);
    inline constexpr color GREY99 = detail_palette::rgb8(252, 252, 252);
    inline constexpr color HONEYDEW = detail_palette::rgb8(240, 255, 240);
    inline constexpr color HONEYDEW1 = detail_palette::rgb8(240, 255, 240);
    inline constexpr color HONEYDEW2 = detail_palette::rgb8(224, 238, 224);
    inline constexpr color HONEYDEW3 = detail_palette::rgb8(193, 205, 193);
    inline constexpr color HONEYDEW4 = detail_palette::rgb8(131, 139, 131);
    inline constexpr color HOTPINK = detail_palette::rgb8(255, 105, 180);
    inline constexpr color HOTPINK1 = detail_palette::rgb8(255, 110, 180);
    inline constexpr color HOTPINK2 = detail_palette::rgb8(238, 106, 167);
    inline constexpr color HOTPINK3 = detail_palette::rgb8(205, 96, 144);
    inline constexpr color HOTPINK4 = detail_palette::rgb8(139, 58, 98);
    inline constexpr color INDIANRED = detail_palette::rgb8(205, 92, 92);
    inline constexpr color INDIANRED1 = detail_palette::rgb8(255, 106, 106);
    inline constexpr color INDIANRED2 = detail_palette::rgb8(238, 99, 99);
    inline constexpr color INDIANRED3 = detail_palette::rgb8(205, 85, 85);
    inline constexpr color INDIANRED4 = detail_palette::rgb8(139, 58, 58);
    inline constexpr color INDIGO = detail_palette::rgb8(75, 0, 130);
    inline constexpr color IVORY = detail_palette::rgb8(255, 255, 240);
    inline constexpr color IVORY1 = detail_palette::rgb8(255, 255, 240);
    inline constexpr color IVORY2 = detail_palette::rgb8(238, 238, 224);
    inline constexpr color IVORY3 = detail_palette::rgb8(205, 205, 193);
    inline constexpr color IVORY4 = detail_palette::rgb8(139, 139, 131);
    inline constexpr color KHAKI = detail_palette::rgb8(240, 230, 140);
    inline constexpr color KHAKI1 = detail_palette::rgb8(255, 246, 143);
    inline constexpr color KHAKI2 = detail_palette::rgb8(238, 230, 133);
    inline constexpr color KHAKI3 = detail_palette::rgb8(205, 198, 115);
    inline constexpr color KHAKI4 = detail_palette::rgb8(139, 134, 78);
    inline constexpr color LAVENDER = detail_palette::rgb8(230, 230, 250);
    inline constexpr color LAVENDERBLUSH = detail_palette::rgb8(255, 240, 245);
    inline constexpr color LAVENDERBLUSH1 = detail_palette::rgb8(255, 240, 245);
    inline constexpr color LAVENDERBLUSH2 = detail_palette::rgb8(238, 224, 229);
    inline constexpr color LAVENDERBLUSH3 = detail_palette::rgb8(205, 193, 197);
    inline constexpr color LAVENDERBLUSH4 = detail_palette::rgb8(139, 131, 134);
    inline constexpr color LAWNGREEN = detail_palette::rgb8(124, 252, 0);
    inline constexpr color LEMONCHIFFON = detail_palette::rgb8(255, 250, 205);
    inline constexpr color LEMONCHIFFON1 = detail_palette::rgb8(255, 250, 205);
    inline constexpr color LEMONCHIFFON2 = detail_palette::rgb8(238, 233, 191);
    inline constexpr color LEMONCHIFFON3 = detail_palette::rgb8(205, 201, 165);
    inline constexpr color LEMONCHIFFON4 = detail_palette::rgb8(139, 137, 112);
    inline constexpr color LIGHTBLUE = detail_palette::rgb8(173, 216, 230);
    inline constexpr color LIGHTBLUE1 = detail_palette::rgb8(191, 239, 255);
    inline constexpr color LIGHTBLUE2 = detail_palette::rgb8(178, 223, 238);
    inline constexpr color LIGHTBLUE3 = detail_palette::rgb8(154, 192, 205);
    inline constexpr color LIGHTBLUE4 = detail_palette::rgb8(104, 131, 139);
    inline constexpr color LIGHTCORAL = detail_palette::rgb8(240, 128, 128);
    inline constexpr color LIGHTCYAN = detail_palette::rgb8(224, 255, 255);
    inline constexpr color LIGHTCYAN1 = detail_palette::rgb8(224, 255, 255);
    inline constexpr color LIGHTCYAN2 = detail_palette::rgb8(209, 238, 238);
    inline constexpr color LIGHTCYAN3 = detail_palette::rgb8(180, 205, 205);
    inline constexpr color LIGHTCYAN4 = detail_palette::rgb8(122, 139, 139);
    inline constexpr color LIGHTGOLDENROD = detail_palette::rgb8(238, 221, 130);
    inline constexpr color LIGHTGOLDENROD1 = detail_palette::rgb8(255, 236, 139);
    inline constexpr color LIGHTGOLDENROD2 = detail_palette::rgb8(238, 220, 130);
    inline constexpr color LIGHTGOLDENROD3 = detail_palette::rgb8(205, 190, 112);
    inline constexpr color LIGHTGOLDENROD4 = detail_palette::rgb8(139, 129, 76);
    inline constexpr color LIGHTGOLDENRODYELLOW = detail_palette::rgb8(250, 250, 210);
    inline constexpr color LIGHTGRAY = detail_palette::rgb8(211, 211, 211);
    inline constexpr color LIGHTGREEN = detail_palette::rgb8(144, 238, 144);
    inline constexpr color LIGHTGREY = detail_palette::rgb8(211, 211, 211);
    inline constexpr color LIGHTPINK = detail_palette::rgb8(255, 182, 193);
    inline constexpr color LIGHTPINK1 = detail_palette::rgb8(255, 174, 185);
    inline constexpr color LIGHTPINK2 = detail_palette::rgb8(238, 162, 173);
    inline constexpr color LIGHTPINK3 = detail_palette::rgb8(205, 140, 149);
    inline constexpr color LIGHTPINK4 = detail_palette::rgb8(139, 95, 101);
    inline constexpr color LIGHTSALMON = detail_palette::rgb8(255, 160, 122);
    inline constexpr color LIGHTSALMON1 = detail_palette::rgb8(255, 160, 122);
    inline constexpr color LIGHTSALMON2 = detail_palette::rgb8(238, 149, 114);
    inline constexpr color LIGHTSALMON3 = detail_palette::rgb8(205, 129, 98);
    inline constexpr color LIGHTSALMON4 = detail_palette::rgb8(139, 87, 66);
    inline constexpr color LIGHTSEAGREEN = detail_palette::rgb8(32, 178, 170);
    inline constexpr color LIGHTSKYBLUE = detail_palette::rgb8(135, 206, 250);
    inline constexpr color LIGHTSKYBLUE1 = detail_palette::rgb8(176, 226, 255);
    inline constexpr color LIGHTSKYBLUE2 = detail_palette::rgb8(164, 211, 238);
    inline constexpr color LIGHTSKYBLUE3 = detail_palette::rgb8(141, 182, 205);
    inline constexpr color LIGHTSKYBLUE4 = detail_palette::rgb8(96, 123, 139);
    inline constexpr color LIGHTSLATEBLUE = detail_palette::rgb8(132, 112, 255);
    inline constexpr color LIGHTSLATEGRAY = detail_palette::rgb8(119, 136, 153);
    inline constexpr color LIGHTSLATEGREY = detail_palette::rgb8(119, 136, 153);
    inline constexpr color LIGHTSTEELBLUE = detail_palette::rgb8(176, 196, 222);
    inline constexpr color LIGHTSTEELBLUE1 = detail_palette::rgb8(202, 225, 255);
    inline constexpr color LIGHTSTEELBLUE2 = detail_palette::rgb8(188, 210, 238);
    inline constexpr color LIGHTSTEELBLUE3 = detail_palette::rgb8(162, 181, 205);
    inline constexpr color LIGHTSTEELBLUE4 = detail_palette::rgb8(110, 123, 139);
    inline constexpr color LIGHTYELLOW = detail_palette::rgb8(255, 255, 224);
    inline constexpr color LIGHTYELLOW1 = detail_palette::rgb8(255, 255, 224);
    inline constexpr color LIGHTYELLOW2 = detail_palette::rgb8(238, 238, 209);
    inline constexpr color LIGHTYELLOW3 = detail_palette::rgb8(205, 205, 180);
    inline constexpr color LIGHTYELLOW4 = detail_palette::rgb8(139, 139, 122);
    inline constexpr color LIME = detail_palette::rgb8(0, 255, 0);
    inline constexpr color LIMEGREEN = detail_palette::rgb8(50, 205, 50);
    inline constexpr color LINEN = detail_palette::rgb8(250, 240, 230);
    inline constexpr color MAGENTA = detail_palette::rgb8(255, 0, 255);
    inline constexpr color MAGENTA1 = detail_palette::rgb8(255, 0, 255);
    inline constexpr color MAGENTA2 = detail_palette::rgb8(238, 0, 238);
    inline constexpr color MAGENTA3 = detail_palette::rgb8(205, 0, 205);
    inline constexpr color MAGENTA4 = detail_palette::rgb8(139, 0, 139);
    inline constexpr color MAROON = detail_palette::rgb8(128, 0, 0);
    inline constexpr color MAROON1 = detail_palette::rgb8(255, 52, 179);
    inline constexpr color MAROON2 = detail_palette::rgb8(238, 48, 167);
    inline constexpr color MAROON3 = detail_palette::rgb8(205, 41, 144);
    inline constexpr color MAROON4 = detail_palette::rgb8(139, 28, 98);
    inline constexpr color MEDIUMAQUAMARINE = detail_palette::rgb8(102, 205, 170);
    inline constexpr color MEDIUMBLUE = detail_palette::rgb8(0, 0, 205);
    inline constexpr color MEDIUMORCHID = detail_palette::rgb8(186, 85, 211);
    inline constexpr color MEDIUMORCHID1 = detail_palette::rgb8(224, 102, 255);
    inline constexpr color MEDIUMORCHID2 = detail_palette::rgb8(209, 95, 238);
    inline constexpr color MEDIUMORCHID3 = detail_palette::rgb8(180, 82, 205);
    inline constexpr color MEDIUMORCHID4 = detail_palette::rgb8(122, 55, 139);
    inline constexpr color MEDIUMPURPLE = detail_palette::rgb8(147, 112, 219);
    inline constexpr color MEDIUMPURPLE1 = detail_palette::rgb8(171, 130, 255);
    inline constexpr color MEDIUMPURPLE2 = detail_palette::rgb8(159, 121, 238);
    inline constexpr color MEDIUMPURPLE3 = detail_palette::rgb8(137, 104, 205);
    inline constexpr color MEDIUMPURPLE4 = detail_palette::rgb8(93, 71, 139);
    inline constexpr color MEDIUMSEAGREEN = detail_palette::rgb8(60, 179, 113);
    inline constexpr color MEDIUMSLATEBLUE = detail_palette::rgb8(123, 104, 238);
    inline constexpr color MEDIUMSPRINGGREEN = detail_palette::rgb8(0, 250, 154);
    inline constexpr color MEDIUMTURQUOISE = detail_palette::rgb8(72, 209, 204);
    inline constexpr color MEDIUMVIOLETRED = detail_palette::rgb8(199, 21, 133);
    inline constexpr color MIDNIGHTBLUE = detail_palette::rgb8(25, 25, 112);
    inline constexpr color MINTCREAM = detail_palette::rgb8(245, 255, 250);
    inline constexpr color MISTYROSE = detail_palette::rgb8(255, 228, 225);
    inline constexpr color MISTYROSE1 = detail_palette::rgb8(255, 228, 225);
    inline constexpr color MISTYROSE2 = detail_palette::rgb8(238, 213, 210);
    inline constexpr color MISTYROSE3 = detail_palette::rgb8(205, 183, 181);
    inline constexpr color MISTYROSE4 = detail_palette::rgb8(139, 125, 123);
    inline constexpr color MOCCASIN = detail_palette::rgb8(255, 228, 181);
    inline constexpr color NAVAJOWHITE = detail_palette::rgb8(255, 222, 173);
    inline constexpr color NAVAJOWHITE1 = detail_palette::rgb8(255, 222, 173);
    inline constexpr color NAVAJOWHITE2 = detail_palette::rgb8(238, 207, 161);
    inline constexpr color NAVAJOWHITE3 = detail_palette::rgb8(205, 179, 139);
    inline constexpr color NAVAJOWHITE4 = detail_palette::rgb8(139, 121, 94);
    inline constexpr color NAVY = detail_palette::rgb8(0, 0, 128);
    inline constexpr color NAVYBLUE = detail_palette::rgb8(0, 0, 128);
    inline constexpr color OLDLACE = detail_palette::rgb8(253, 245, 230);
    inline constexpr color OLIVE = detail_palette::rgb8(128, 128, 0);
    inline constexpr color OLIVEDRAB = detail_palette::rgb8(107, 142, 35);
    inline constexpr color OLIVEDRAB1 = detail_palette::rgb8(192, 255, 62);
    inline constexpr color OLIVEDRAB2 = detail_palette::rgb8(179, 238, 58);
    inline constexpr color OLIVEDRAB3 = detail_palette::rgb8(154, 205, 50);
    inline constexpr color OLIVEDRAB4 = detail_palette::rgb8(105, 139, 34);
    inline constexpr color ORANGE = detail_palette::rgb8(255, 165, 0);
    inline constexpr color ORANGE1 = detail_palette::rgb8(255, 165, 0);
    inline constexpr color ORANGE2 = detail_palette::rgb8(238, 154, 0);
    inline constexpr color ORANGE3 = detail_palette::rgb8(205, 133, 0);
    inline constexpr color ORANGE4 = detail_palette::rgb8(139, 90, 0);
    inline constexpr color ORANGERED = detail_palette::rgb8(255, 69, 0);
    inline constexpr color ORANGERED1 = detail_palette::rgb8(255, 69, 0);
    inline constexpr color ORANGERED2 = detail_palette::rgb8(238, 64, 0);
    inline constexpr color ORANGERED3 = detail_palette::rgb8(205, 55, 0);
    inline constexpr color ORANGERED4 = detail_palette::rgb8(139, 37, 0);
    inline constexpr color ORCHID = detail_palette::rgb8(218, 112, 214);
    inline constexpr color ORCHID1 = detail_palette::rgb8(255, 131, 250);
    inline constexpr color ORCHID2 = detail_palette::rgb8(238, 122, 233);
    inline constexpr color ORCHID3 = detail_palette::rgb8(205, 105, 201);
    inline constexpr color ORCHID4 = detail_palette::rgb8(139, 71, 137);
    inline constexpr color PALEGOLDENROD = detail_palette::rgb8(238, 232, 170);
    inline constexpr color PALEGREEN = detail_palette::rgb8(152, 251, 152);
    inline constexpr color PALEGREEN1 = detail_palette::rgb8(154, 255, 154);
    inline constexpr color PALEGREEN2 = detail_palette::rgb8(144, 238, 144);
    inline constexpr color PALEGREEN3 = detail_palette::rgb8(124, 205, 124);
    inline constexpr color PALEGREEN4 = detail_palette::rgb8(84, 139, 84);
    inline constexpr color PALETURQUOISE = detail_palette::rgb8(175, 238, 238);
    inline constexpr color PALETURQUOISE1 = detail_palette::rgb8(187, 255, 255);
    inline constexpr color PALETURQUOISE2 = detail_palette::rgb8(174, 238, 238);
    inline constexpr color PALETURQUOISE3 = detail_palette::rgb8(150, 205, 205);
    inline constexpr color PALETURQUOISE4 = detail_palette::rgb8(102, 139, 139);
    inline constexpr color PALEVIOLETRED = detail_palette::rgb8(219, 112, 147);
    inline constexpr color PALEVIOLETRED1 = detail_palette::rgb8(255, 130, 171);
    inline constexpr color PALEVIOLETRED2 = detail_palette::rgb8(238, 121, 159);
    inline constexpr color PALEVIOLETRED3 = detail_palette::rgb8(205, 104, 137);
    inline constexpr color PALEVIOLETRED4 = detail_palette::rgb8(139, 71, 93);
    inline constexpr color PAPAYAWHIP = detail_palette::rgb8(255, 239, 213);
    inline constexpr color PEACHPUFF = detail_palette::rgb8(255, 218, 185);
    inline constexpr color PEACHPUFF1 = detail_palette::rgb8(255, 218, 185);
    inline constexpr color PEACHPUFF2 = detail_palette::rgb8(238, 203, 173);
    inline constexpr color PEACHPUFF3 = detail_palette::rgb8(205, 175, 149);
    inline constexpr color PEACHPUFF4 = detail_palette::rgb8(139, 119, 101);
    inline constexpr color PERU = detail_palette::rgb8(205, 133, 63);
    inline constexpr color PINK = detail_palette::rgb8(255, 192, 203);
    inline constexpr color PINK1 = detail_palette::rgb8(255, 181, 197);
    inline constexpr color PINK2 = detail_palette::rgb8(238, 169, 184);
    inline constexpr color PINK3 = detail_palette::rgb8(205, 145, 158);
    inline constexpr color PINK4 = detail_palette::rgb8(139, 99, 108);
    inline constexpr color PLUM = detail_palette::rgb8(221, 160, 221);
    inline constexpr color PLUM1 = detail_palette::rgb8(255, 187, 255);
    inline constexpr color PLUM2 = detail_palette::rgb8(238, 174, 238);
    inline constexpr color PLUM3 = detail_palette::rgb8(205, 150, 205);
    inline constexpr color PLUM4 = detail_palette::rgb8(139, 102, 139);
    inline constexpr color POWDERBLUE = detail_palette::rgb8(176, 224, 230);
    inline constexpr color PURPLE = detail_palette::rgb8(128, 0, 128);
    inline constexpr color PURPLE1 = detail_palette::rgb8(155, 48, 255);
    inline constexpr color PURPLE2 = detail_palette::rgb8(145, 44, 238);
    inline constexpr color PURPLE3 = detail_palette::rgb8(125, 38, 205);
    inline constexpr color PURPLE4 = detail_palette::rgb8(85, 26, 139);
    inline constexpr color REBECCAPURPLE = detail_palette::rgb8(102, 51, 153);
    inline constexpr color RED = detail_palette::rgb8(255, 0, 0);
    inline constexpr color RED1 = detail_palette::rgb8(255, 0, 0);
    inline constexpr color RED2 = detail_palette::rgb8(238, 0, 0);
    inline constexpr color RED3 = detail_palette::rgb8(205, 0, 0);
    inline constexpr color RED4 = detail_palette::rgb8(139, 0, 0);
    inline constexpr color ROSYBROWN = detail_palette::rgb8(188, 143, 143);
    inline constexpr color ROSYBROWN1 = detail_palette::rgb8(255, 193, 193);
    inline constexpr color ROSYBROWN2 = detail_palette::rgb8(238, 180, 180);
    inline constexpr color ROSYBROWN3 = detail_palette::rgb8(205, 155, 155);
    inline constexpr color ROSYBROWN4 = detail_palette::rgb8(139, 105, 105);
    inline constexpr color ROYALBLUE = detail_palette::rgb8(65, 105, 225);
    inline constexpr color ROYALBLUE1 = detail_palette::rgb8(72, 118, 255);
    inline constexpr color ROYALBLUE2 = detail_palette::rgb8(67, 110, 238);
    inline constexpr color ROYALBLUE3 = detail_palette::rgb8(58, 95, 205);
    inline constexpr color ROYALBLUE4 = detail_palette::rgb8(39, 64, 139);
    inline constexpr color SADDLEBROWN = detail_palette::rgb8(139, 69, 19);
    inline constexpr color SALMON = detail_palette::rgb8(250, 128, 114);
    inline constexpr color SALMON1 = detail_palette::rgb8(255, 140, 105);
    inline constexpr color SALMON2 = detail_palette::rgb8(238, 130, 98);
    inline constexpr color SALMON3 = detail_palette::rgb8(205, 112, 84);
    inline constexpr color SALMON4 = detail_palette::rgb8(139, 76, 57);
    inline constexpr color SANDYBROWN = detail_palette::rgb8(244, 164, 96);
    inline constexpr color SEAGREEN = detail_palette::rgb8(46, 139, 87);
    inline constexpr color SEAGREEN1 = detail_palette::rgb8(84, 255, 159);
    inline constexpr color SEAGREEN2 = detail_palette::rgb8(78, 238, 148);
    inline constexpr color SEAGREEN3 = detail_palette::rgb8(67, 205, 128);
    inline constexpr color SEAGREEN4 = detail_palette::rgb8(46, 139, 87);
    inline constexpr color SEASHELL = detail_palette::rgb8(255, 245, 238);
    inline constexpr color SEASHELL1 = detail_palette::rgb8(255, 245, 238);
    inline constexpr color SEASHELL2 = detail_palette::rgb8(238, 229, 222);
    inline constexpr color SEASHELL3 = detail_palette::rgb8(205, 197, 191);
    inline constexpr color SEASHELL4 = detail_palette::rgb8(139, 134, 130);
    inline constexpr color SIENNA = detail_palette::rgb8(160, 82, 45);
    inline constexpr color SIENNA1 = detail_palette::rgb8(255, 130, 71);
    inline constexpr color SIENNA2 = detail_palette::rgb8(238, 121, 66);
    inline constexpr color SIENNA3 = detail_palette::rgb8(205, 104, 57);
    inline constexpr color SIENNA4 = detail_palette::rgb8(139, 71, 38);
    inline constexpr color SILVER = detail_palette::rgb8(192, 192, 192);
    inline constexpr color SKYBLUE = detail_palette::rgb8(135, 206, 235);
    inline constexpr color SKYBLUE1 = detail_palette::rgb8(135, 206, 255);
    inline constexpr color SKYBLUE2 = detail_palette::rgb8(126, 192, 238);
    inline constexpr color SKYBLUE3 = detail_palette::rgb8(108, 166, 205);
    inline constexpr color SKYBLUE4 = detail_palette::rgb8(74, 112, 139);
    inline constexpr color SLATEBLUE = detail_palette::rgb8(106, 90, 205);
    inline constexpr color SLATEBLUE1 = detail_palette::rgb8(131, 111, 255);
    inline constexpr color SLATEBLUE2 = detail_palette::rgb8(122, 103, 238);
    inline constexpr color SLATEBLUE3 = detail_palette::rgb8(105, 89, 205);
    inline constexpr color SLATEBLUE4 = detail_palette::rgb8(71, 60, 139);
    inline constexpr color SLATEGRAY = detail_palette::rgb8(112, 128, 144);
    inline constexpr color SLATEGRAY1 = detail_palette::rgb8(198, 226, 255);
    inline constexpr color SLATEGRAY2 = detail_palette::rgb8(185, 211, 238);
    inline constexpr color SLATEGRAY3 = detail_palette::rgb8(159, 182, 205);
    inline constexpr color SLATEGRAY4 = detail_palette::rgb8(108, 123, 139);
    inline constexpr color SLATEGREY = detail_palette::rgb8(112, 128, 144);
    inline constexpr color SNOW = detail_palette::rgb8(255, 250, 250);
    inline constexpr color SNOW1 = detail_palette::rgb8(255, 250, 250);
    inline constexpr color SNOW2 = detail_palette::rgb8(238, 233, 233);
    inline constexpr color SNOW3 = detail_palette::rgb8(205, 201, 201);
    inline constexpr color SNOW4 = detail_palette::rgb8(139, 137, 137);
    inline constexpr color SPRINGGREEN = detail_palette::rgb8(0, 255, 127);
    inline constexpr color SPRINGGREEN1 = detail_palette::rgb8(0, 255, 127);
    inline constexpr color SPRINGGREEN2 = detail_palette::rgb8(0, 238, 118);
    inline constexpr color SPRINGGREEN3 = detail_palette::rgb8(0, 205, 102);
    inline constexpr color SPRINGGREEN4 = detail_palette::rgb8(0, 139, 69);
    inline constexpr color STEELBLUE = detail_palette::rgb8(70, 130, 180);
    inline constexpr color STEELBLUE1 = detail_palette::rgb8(99, 184, 255);
    inline constexpr color STEELBLUE2 = detail_palette::rgb8(92, 172, 238);
    inline constexpr color STEELBLUE3 = detail_palette::rgb8(79, 148, 205);
    inline constexpr color STEELBLUE4 = detail_palette::rgb8(54, 100, 139);
    inline constexpr color TAN = detail_palette::rgb8(210, 180, 140);
    inline constexpr color TAN1 = detail_palette::rgb8(255, 165, 79);
    inline constexpr color TAN2 = detail_palette::rgb8(238, 154, 73);
    inline constexpr color TAN3 = detail_palette::rgb8(205, 133, 63);
    inline constexpr color TAN4 = detail_palette::rgb8(139, 90, 43);
    inline constexpr color TEAL = detail_palette::rgb8(0, 128, 128);
    inline constexpr color THISTLE = detail_palette::rgb8(216, 191, 216);
    inline constexpr color THISTLE1 = detail_palette::rgb8(255, 225, 255);
    inline constexpr color THISTLE2 = detail_palette::rgb8(238, 210, 238);
    inline constexpr color THISTLE3 = detail_palette::rgb8(205, 181, 205);
    inline constexpr color THISTLE4 = detail_palette::rgb8(139, 123, 139);
    inline constexpr color TOMATO = detail_palette::rgb8(255, 99, 71);
    inline constexpr color TOMATO1 = detail_palette::rgb8(255, 99, 71);
    inline constexpr color TOMATO2 = detail_palette::rgb8(238, 92, 66);
    inline constexpr color TOMATO3 = detail_palette::rgb8(205, 79, 57);
    inline constexpr color TOMATO4 = detail_palette::rgb8(139, 54, 38);
    inline constexpr color TURQUOISE = detail_palette::rgb8(64, 224, 208);
    inline constexpr color TURQUOISE1 = detail_palette::rgb8(0, 245, 255);
    inline constexpr color TURQUOISE2 = detail_palette::rgb8(0, 229, 238);
    inline constexpr color TURQUOISE3 = detail_palette::rgb8(0, 197, 205);
    inline constexpr color TURQUOISE4 = detail_palette::rgb8(0, 134, 139);
    inline constexpr color VIOLET = detail_palette::rgb8(238, 130, 238);
    inline constexpr color VIOLETRED = detail_palette::rgb8(208, 32, 144);
    inline constexpr color VIOLETRED1 = detail_palette::rgb8(255, 62, 150);
    inline constexpr color VIOLETRED2 = detail_palette::rgb8(238, 58, 140);
    inline constexpr color VIOLETRED3 = detail_palette::rgb8(205, 50, 120);
    inline constexpr color VIOLETRED4 = detail_palette::rgb8(139, 34, 82);
    inline constexpr color WHEAT = detail_palette::rgb8(245, 222, 179);
    inline constexpr color WHEAT1 = detail_palette::rgb8(255, 231, 186);
    inline constexpr color WHEAT2 = detail_palette::rgb8(238, 216, 174);
    inline constexpr color WHEAT3 = detail_palette::rgb8(205, 186, 150);
    inline constexpr color WHEAT4 = detail_palette::rgb8(139, 126, 102);
    inline constexpr color WHITE = detail_palette::rgb8(255, 255, 255);
    inline constexpr color WHITESMOKE = detail_palette::rgb8(245, 245, 245);
    inline constexpr color YELLOW = detail_palette::rgb8(255, 255, 0);
    inline constexpr color YELLOW1 = detail_palette::rgb8(255, 255, 0);
    inline constexpr color YELLOW2 = detail_palette::rgb8(238, 238, 0);
    inline constexpr color YELLOW3 = detail_palette::rgb8(205, 205, 0);
    inline constexpr color YELLOW4 = detail_palette::rgb8(139, 139, 0);
    inline constexpr color YELLOWGREEN = detail_palette::rgb8(154, 205, 50);
    inline constexpr color TRANSPARENT_BLACK{0,0,0,0};
    inline constexpr std::array<named_color, 668> palette{{
        {"ALICEBLUE", ALICEBLUE},
        {"ANTIQUEWHITE", ANTIQUEWHITE},
        {"ANTIQUEWHITE1", ANTIQUEWHITE1},
        {"ANTIQUEWHITE2", ANTIQUEWHITE2},
        {"ANTIQUEWHITE3", ANTIQUEWHITE3},
        {"ANTIQUEWHITE4", ANTIQUEWHITE4},
        {"AQUA", AQUA},
        {"AQUAMARINE", AQUAMARINE},
        {"AQUAMARINE1", AQUAMARINE1},
        {"AQUAMARINE2", AQUAMARINE2},
        {"AQUAMARINE3", AQUAMARINE3},
        {"AQUAMARINE4", AQUAMARINE4},
        {"AZURE", AZURE},
        {"AZURE1", AZURE1},
        {"AZURE2", AZURE2},
        {"AZURE3", AZURE3},
        {"AZURE4", AZURE4},
        {"BEIGE", BEIGE},
        {"BISQUE", BISQUE},
        {"BISQUE1", BISQUE1},
        {"BISQUE2", BISQUE2},
        {"BISQUE3", BISQUE3},
        {"BISQUE4", BISQUE4},
        {"BLACK", BLACK},
        {"BLANCHEDALMOND", BLANCHEDALMOND},
        {"BLUE", BLUE},
        {"BLUE1", BLUE1},
        {"BLUE2", BLUE2},
        {"BLUE3", BLUE3},
        {"BLUE4", BLUE4},
        {"BLUEVIOLET", BLUEVIOLET},
        {"BROWN", BROWN},
        {"BROWN1", BROWN1},
        {"BROWN2", BROWN2},
        {"BROWN3", BROWN3},
        {"BROWN4", BROWN4},
        {"BURLYWOOD", BURLYWOOD},
        {"BURLYWOOD1", BURLYWOOD1},
        {"BURLYWOOD2", BURLYWOOD2},
        {"BURLYWOOD3", BURLYWOOD3},
        {"BURLYWOOD4", BURLYWOOD4},
        {"CADETBLUE", CADETBLUE},
        {"CADETBLUE1", CADETBLUE1},
        {"CADETBLUE2", CADETBLUE2},
        {"CADETBLUE3", CADETBLUE3},
        {"CADETBLUE4", CADETBLUE4},
        {"CHARTREUSE", CHARTREUSE},
        {"CHARTREUSE1", CHARTREUSE1},
        {"CHARTREUSE2", CHARTREUSE2},
        {"CHARTREUSE3", CHARTREUSE3},
        {"CHARTREUSE4", CHARTREUSE4},
        {"CHOCOLATE", CHOCOLATE},
        {"CHOCOLATE1", CHOCOLATE1},
        {"CHOCOLATE2", CHOCOLATE2},
        {"CHOCOLATE3", CHOCOLATE3},
        {"CHOCOLATE4", CHOCOLATE4},
        {"CORAL", CORAL},
        {"CORAL1", CORAL1},
        {"CORAL2", CORAL2},
        {"CORAL3", CORAL3},
        {"CORAL4", CORAL4},
        {"CORNFLOWERBLUE", CORNFLOWERBLUE},
        {"CORNSILK", CORNSILK},
        {"CORNSILK1", CORNSILK1},
        {"CORNSILK2", CORNSILK2},
        {"CORNSILK3", CORNSILK3},
        {"CORNSILK4", CORNSILK4},
        {"CRIMSON", CRIMSON},
        {"CYAN", CYAN},
        {"CYAN1", CYAN1},
        {"CYAN2", CYAN2},
        {"CYAN3", CYAN3},
        {"CYAN4", CYAN4},
        {"DARKBLUE", DARKBLUE},
        {"DARKCYAN", DARKCYAN},
        {"DARKGOLDENROD", DARKGOLDENROD},
        {"DARKGOLDENROD1", DARKGOLDENROD1},
        {"DARKGOLDENROD2", DARKGOLDENROD2},
        {"DARKGOLDENROD3", DARKGOLDENROD3},
        {"DARKGOLDENROD4", DARKGOLDENROD4},
        {"DARKGRAY", DARKGRAY},
        {"DARKGREEN", DARKGREEN},
        {"DARKGREY", DARKGREY},
        {"DARKKHAKI", DARKKHAKI},
        {"DARKMAGENTA", DARKMAGENTA},
        {"DARKOLIVEGREEN", DARKOLIVEGREEN},
        {"DARKOLIVEGREEN1", DARKOLIVEGREEN1},
        {"DARKOLIVEGREEN2", DARKOLIVEGREEN2},
        {"DARKOLIVEGREEN3", DARKOLIVEGREEN3},
        {"DARKOLIVEGREEN4", DARKOLIVEGREEN4},
        {"DARKORANGE", DARKORANGE},
        {"DARKORANGE1", DARKORANGE1},
        {"DARKORANGE2", DARKORANGE2},
        {"DARKORANGE3", DARKORANGE3},
        {"DARKORANGE4", DARKORANGE4},
        {"DARKORCHID", DARKORCHID},
        {"DARKORCHID1", DARKORCHID1},
        {"DARKORCHID2", DARKORCHID2},
        {"DARKORCHID3", DARKORCHID3},
        {"DARKORCHID4", DARKORCHID4},
        {"DARKRED", DARKRED},
        {"DARKSALMON", DARKSALMON},
        {"DARKSEAGREEN", DARKSEAGREEN},
        {"DARKSEAGREEN1", DARKSEAGREEN1},
        {"DARKSEAGREEN2", DARKSEAGREEN2},
        {"DARKSEAGREEN3", DARKSEAGREEN3},
        {"DARKSEAGREEN4", DARKSEAGREEN4},
        {"DARKSLATEBLUE", DARKSLATEBLUE},
        {"DARKSLATEGRAY", DARKSLATEGRAY},
        {"DARKSLATEGRAY1", DARKSLATEGRAY1},
        {"DARKSLATEGRAY2", DARKSLATEGRAY2},
        {"DARKSLATEGRAY3", DARKSLATEGRAY3},
        {"DARKSLATEGRAY4", DARKSLATEGRAY4},
        {"DARKSLATEGREY", DARKSLATEGREY},
        {"DARKTURQUOISE", DARKTURQUOISE},
        {"DARKVIOLET", DARKVIOLET},
        {"DEBIANRED", DEBIANRED},
        {"DEEPPINK", DEEPPINK},
        {"DEEPPINK1", DEEPPINK1},
        {"DEEPPINK2", DEEPPINK2},
        {"DEEPPINK3", DEEPPINK3},
        {"DEEPPINK4", DEEPPINK4},
        {"DEEPSKYBLUE", DEEPSKYBLUE},
        {"DEEPSKYBLUE1", DEEPSKYBLUE1},
        {"DEEPSKYBLUE2", DEEPSKYBLUE2},
        {"DEEPSKYBLUE3", DEEPSKYBLUE3},
        {"DEEPSKYBLUE4", DEEPSKYBLUE4},
        {"DIMGRAY", DIMGRAY},
        {"DIMGREY", DIMGREY},
        {"DODGERBLUE", DODGERBLUE},
        {"DODGERBLUE1", DODGERBLUE1},
        {"DODGERBLUE2", DODGERBLUE2},
        {"DODGERBLUE3", DODGERBLUE3},
        {"DODGERBLUE4", DODGERBLUE4},
        {"FIREBRICK", FIREBRICK},
        {"FIREBRICK1", FIREBRICK1},
        {"FIREBRICK2", FIREBRICK2},
        {"FIREBRICK3", FIREBRICK3},
        {"FIREBRICK4", FIREBRICK4},
        {"FLORALWHITE", FLORALWHITE},
        {"FORESTGREEN", FORESTGREEN},
        {"FUCHSIA", FUCHSIA},
        {"GAINSBORO", GAINSBORO},
        {"GHOSTWHITE", GHOSTWHITE},
        {"GOLD", GOLD},
        {"GOLD1", GOLD1},
        {"GOLD2", GOLD2},
        {"GOLD3", GOLD3},
        {"GOLD4", GOLD4},
        {"GOLDENROD", GOLDENROD},
        {"GOLDENROD1", GOLDENROD1},
        {"GOLDENROD2", GOLDENROD2},
        {"GOLDENROD3", GOLDENROD3},
        {"GOLDENROD4", GOLDENROD4},
        {"GRAY", GRAY},
        {"GRAY0", GRAY0},
        {"GRAY1", GRAY1},
        {"GRAY10", GRAY10},
        {"GRAY100", GRAY100},
        {"GRAY11", GRAY11},
        {"GRAY12", GRAY12},
        {"GRAY13", GRAY13},
        {"GRAY14", GRAY14},
        {"GRAY15", GRAY15},
        {"GRAY16", GRAY16},
        {"GRAY17", GRAY17},
        {"GRAY18", GRAY18},
        {"GRAY19", GRAY19},
        {"GRAY2", GRAY2},
        {"GRAY20", GRAY20},
        {"GRAY21", GRAY21},
        {"GRAY22", GRAY22},
        {"GRAY23", GRAY23},
        {"GRAY24", GRAY24},
        {"GRAY25", GRAY25},
        {"GRAY26", GRAY26},
        {"GRAY27", GRAY27},
        {"GRAY28", GRAY28},
        {"GRAY29", GRAY29},
        {"GRAY3", GRAY3},
        {"GRAY30", GRAY30},
        {"GRAY31", GRAY31},
        {"GRAY32", GRAY32},
        {"GRAY33", GRAY33},
        {"GRAY34", GRAY34},
        {"GRAY35", GRAY35},
        {"GRAY36", GRAY36},
        {"GRAY37", GRAY37},
        {"GRAY38", GRAY38},
        {"GRAY39", GRAY39},
        {"GRAY4", GRAY4},
        {"GRAY40", GRAY40},
        {"GRAY41", GRAY41},
        {"GRAY42", GRAY42},
        {"GRAY43", GRAY43},
        {"GRAY44", GRAY44},
        {"GRAY45", GRAY45},
        {"GRAY46", GRAY46},
        {"GRAY47", GRAY47},
        {"GRAY48", GRAY48},
        {"GRAY49", GRAY49},
        {"GRAY5", GRAY5},
        {"GRAY50", GRAY50},
        {"GRAY51", GRAY51},
        {"GRAY52", GRAY52},
        {"GRAY53", GRAY53},
        {"GRAY54", GRAY54},
        {"GRAY55", GRAY55},
        {"GRAY56", GRAY56},
        {"GRAY57", GRAY57},
        {"GRAY58", GRAY58},
        {"GRAY59", GRAY59},
        {"GRAY6", GRAY6},
        {"GRAY60", GRAY60},
        {"GRAY61", GRAY61},
        {"GRAY62", GRAY62},
        {"GRAY63", GRAY63},
        {"GRAY64", GRAY64},
        {"GRAY65", GRAY65},
        {"GRAY66", GRAY66},
        {"GRAY67", GRAY67},
        {"GRAY68", GRAY68},
        {"GRAY69", GRAY69},
        {"GRAY7", GRAY7},
        {"GRAY70", GRAY70},
        {"GRAY71", GRAY71},
        {"GRAY72", GRAY72},
        {"GRAY73", GRAY73},
        {"GRAY74", GRAY74},
        {"GRAY75", GRAY75},
        {"GRAY76", GRAY76},
        {"GRAY77", GRAY77},
        {"GRAY78", GRAY78},
        {"GRAY79", GRAY79},
        {"GRAY8", GRAY8},
        {"GRAY80", GRAY80},
        {"GRAY81", GRAY81},
        {"GRAY82", GRAY82},
        {"GRAY83", GRAY83},
        {"GRAY84", GRAY84},
        {"GRAY85", GRAY85},
        {"GRAY86", GRAY86},
        {"GRAY87", GRAY87},
        {"GRAY88", GRAY88},
        {"GRAY89", GRAY89},
        {"GRAY9", GRAY9},
        {"GRAY90", GRAY90},
        {"GRAY91", GRAY91},
        {"GRAY92", GRAY92},
        {"GRAY93", GRAY93},
        {"GRAY94", GRAY94},
        {"GRAY95", GRAY95},
        {"GRAY96", GRAY96},
        {"GRAY97", GRAY97},
        {"GRAY98", GRAY98},
        {"GRAY99", GRAY99},
        {"GREEN", GREEN},
        {"GREEN1", GREEN1},
        {"GREEN2", GREEN2},
        {"GREEN3", GREEN3},
        {"GREEN4", GREEN4},
        {"GREENYELLOW", GREENYELLOW},
        {"GREY", GREY},
        {"GREY0", GREY0},
        {"GREY1", GREY1},
        {"GREY10", GREY10},
        {"GREY100", GREY100},
        {"GREY11", GREY11},
        {"GREY12", GREY12},
        {"GREY13", GREY13},
        {"GREY14", GREY14},
        {"GREY15", GREY15},
        {"GREY16", GREY16},
        {"GREY17", GREY17},
        {"GREY18", GREY18},
        {"GREY19", GREY19},
        {"GREY2", GREY2},
        {"GREY20", GREY20},
        {"GREY21", GREY21},
        {"GREY22", GREY22},
        {"GREY23", GREY23},
        {"GREY24", GREY24},
        {"GREY25", GREY25},
        {"GREY26", GREY26},
        {"GREY27", GREY27},
        {"GREY28", GREY28},
        {"GREY29", GREY29},
        {"GREY3", GREY3},
        {"GREY30", GREY30},
        {"GREY31", GREY31},
        {"GREY32", GREY32},
        {"GREY33", GREY33},
        {"GREY34", GREY34},
        {"GREY35", GREY35},
        {"GREY36", GREY36},
        {"GREY37", GREY37},
        {"GREY38", GREY38},
        {"GREY39", GREY39},
        {"GREY4", GREY4},
        {"GREY40", GREY40},
        {"GREY41", GREY41},
        {"GREY42", GREY42},
        {"GREY43", GREY43},
        {"GREY44", GREY44},
        {"GREY45", GREY45},
        {"GREY46", GREY46},
        {"GREY47", GREY47},
        {"GREY48", GREY48},
        {"GREY49", GREY49},
        {"GREY5", GREY5},
        {"GREY50", GREY50},
        {"GREY51", GREY51},
        {"GREY52", GREY52},
        {"GREY53", GREY53},
        {"GREY54", GREY54},
        {"GREY55", GREY55},
        {"GREY56", GREY56},
        {"GREY57", GREY57},
        {"GREY58", GREY58},
        {"GREY59", GREY59},
        {"GREY6", GREY6},
        {"GREY60", GREY60},
        {"GREY61", GREY61},
        {"GREY62", GREY62},
        {"GREY63", GREY63},
        {"GREY64", GREY64},
        {"GREY65", GREY65},
        {"GREY66", GREY66},
        {"GREY67", GREY67},
        {"GREY68", GREY68},
        {"GREY69", GREY69},
        {"GREY7", GREY7},
        {"GREY70", GREY70},
        {"GREY71", GREY71},
        {"GREY72", GREY72},
        {"GREY73", GREY73},
        {"GREY74", GREY74},
        {"GREY75", GREY75},
        {"GREY76", GREY76},
        {"GREY77", GREY77},
        {"GREY78", GREY78},
        {"GREY79", GREY79},
        {"GREY8", GREY8},
        {"GREY80", GREY80},
        {"GREY81", GREY81},
        {"GREY82", GREY82},
        {"GREY83", GREY83},
        {"GREY84", GREY84},
        {"GREY85", GREY85},
        {"GREY86", GREY86},
        {"GREY87", GREY87},
        {"GREY88", GREY88},
        {"GREY89", GREY89},
        {"GREY9", GREY9},
        {"GREY90", GREY90},
        {"GREY91", GREY91},
        {"GREY92", GREY92},
        {"GREY93", GREY93},
        {"GREY94", GREY94},
        {"GREY95", GREY95},
        {"GREY96", GREY96},
        {"GREY97", GREY97},
        {"GREY98", GREY98},
        {"GREY99", GREY99},
        {"HONEYDEW", HONEYDEW},
        {"HONEYDEW1", HONEYDEW1},
        {"HONEYDEW2", HONEYDEW2},
        {"HONEYDEW3", HONEYDEW3},
        {"HONEYDEW4", HONEYDEW4},
        {"HOTPINK", HOTPINK},
        {"HOTPINK1", HOTPINK1},
        {"HOTPINK2", HOTPINK2},
        {"HOTPINK3", HOTPINK3},
        {"HOTPINK4", HOTPINK4},
        {"INDIANRED", INDIANRED},
        {"INDIANRED1", INDIANRED1},
        {"INDIANRED2", INDIANRED2},
        {"INDIANRED3", INDIANRED3},
        {"INDIANRED4", INDIANRED4},
        {"INDIGO", INDIGO},
        {"IVORY", IVORY},
        {"IVORY1", IVORY1},
        {"IVORY2", IVORY2},
        {"IVORY3", IVORY3},
        {"IVORY4", IVORY4},
        {"KHAKI", KHAKI},
        {"KHAKI1", KHAKI1},
        {"KHAKI2", KHAKI2},
        {"KHAKI3", KHAKI3},
        {"KHAKI4", KHAKI4},
        {"LAVENDER", LAVENDER},
        {"LAVENDERBLUSH", LAVENDERBLUSH},
        {"LAVENDERBLUSH1", LAVENDERBLUSH1},
        {"LAVENDERBLUSH2", LAVENDERBLUSH2},
        {"LAVENDERBLUSH3", LAVENDERBLUSH3},
        {"LAVENDERBLUSH4", LAVENDERBLUSH4},
        {"LAWNGREEN", LAWNGREEN},
        {"LEMONCHIFFON", LEMONCHIFFON},
        {"LEMONCHIFFON1", LEMONCHIFFON1},
        {"LEMONCHIFFON2", LEMONCHIFFON2},
        {"LEMONCHIFFON3", LEMONCHIFFON3},
        {"LEMONCHIFFON4", LEMONCHIFFON4},
        {"LIGHTBLUE", LIGHTBLUE},
        {"LIGHTBLUE1", LIGHTBLUE1},
        {"LIGHTBLUE2", LIGHTBLUE2},
        {"LIGHTBLUE3", LIGHTBLUE3},
        {"LIGHTBLUE4", LIGHTBLUE4},
        {"LIGHTCORAL", LIGHTCORAL},
        {"LIGHTCYAN", LIGHTCYAN},
        {"LIGHTCYAN1", LIGHTCYAN1},
        {"LIGHTCYAN2", LIGHTCYAN2},
        {"LIGHTCYAN3", LIGHTCYAN3},
        {"LIGHTCYAN4", LIGHTCYAN4},
        {"LIGHTGOLDENROD", LIGHTGOLDENROD},
        {"LIGHTGOLDENROD1", LIGHTGOLDENROD1},
        {"LIGHTGOLDENROD2", LIGHTGOLDENROD2},
        {"LIGHTGOLDENROD3", LIGHTGOLDENROD3},
        {"LIGHTGOLDENROD4", LIGHTGOLDENROD4},
        {"LIGHTGOLDENRODYELLOW", LIGHTGOLDENRODYELLOW},
        {"LIGHTGRAY", LIGHTGRAY},
        {"LIGHTGREEN", LIGHTGREEN},
        {"LIGHTGREY", LIGHTGREY},
        {"LIGHTPINK", LIGHTPINK},
        {"LIGHTPINK1", LIGHTPINK1},
        {"LIGHTPINK2", LIGHTPINK2},
        {"LIGHTPINK3", LIGHTPINK3},
        {"LIGHTPINK4", LIGHTPINK4},
        {"LIGHTSALMON", LIGHTSALMON},
        {"LIGHTSALMON1", LIGHTSALMON1},
        {"LIGHTSALMON2", LIGHTSALMON2},
        {"LIGHTSALMON3", LIGHTSALMON3},
        {"LIGHTSALMON4", LIGHTSALMON4},
        {"LIGHTSEAGREEN", LIGHTSEAGREEN},
        {"LIGHTSKYBLUE", LIGHTSKYBLUE},
        {"LIGHTSKYBLUE1", LIGHTSKYBLUE1},
        {"LIGHTSKYBLUE2", LIGHTSKYBLUE2},
        {"LIGHTSKYBLUE3", LIGHTSKYBLUE3},
        {"LIGHTSKYBLUE4", LIGHTSKYBLUE4},
        {"LIGHTSLATEBLUE", LIGHTSLATEBLUE},
        {"LIGHTSLATEGRAY", LIGHTSLATEGRAY},
        {"LIGHTSLATEGREY", LIGHTSLATEGREY},
        {"LIGHTSTEELBLUE", LIGHTSTEELBLUE},
        {"LIGHTSTEELBLUE1", LIGHTSTEELBLUE1},
        {"LIGHTSTEELBLUE2", LIGHTSTEELBLUE2},
        {"LIGHTSTEELBLUE3", LIGHTSTEELBLUE3},
        {"LIGHTSTEELBLUE4", LIGHTSTEELBLUE4},
        {"LIGHTYELLOW", LIGHTYELLOW},
        {"LIGHTYELLOW1", LIGHTYELLOW1},
        {"LIGHTYELLOW2", LIGHTYELLOW2},
        {"LIGHTYELLOW3", LIGHTYELLOW3},
        {"LIGHTYELLOW4", LIGHTYELLOW4},
        {"LIME", LIME},
        {"LIMEGREEN", LIMEGREEN},
        {"LINEN", LINEN},
        {"MAGENTA", MAGENTA},
        {"MAGENTA1", MAGENTA1},
        {"MAGENTA2", MAGENTA2},
        {"MAGENTA3", MAGENTA3},
        {"MAGENTA4", MAGENTA4},
        {"MAROON", MAROON},
        {"MAROON1", MAROON1},
        {"MAROON2", MAROON2},
        {"MAROON3", MAROON3},
        {"MAROON4", MAROON4},
        {"MEDIUMAQUAMARINE", MEDIUMAQUAMARINE},
        {"MEDIUMBLUE", MEDIUMBLUE},
        {"MEDIUMORCHID", MEDIUMORCHID},
        {"MEDIUMORCHID1", MEDIUMORCHID1},
        {"MEDIUMORCHID2", MEDIUMORCHID2},
        {"MEDIUMORCHID3", MEDIUMORCHID3},
        {"MEDIUMORCHID4", MEDIUMORCHID4},
        {"MEDIUMPURPLE", MEDIUMPURPLE},
        {"MEDIUMPURPLE1", MEDIUMPURPLE1},
        {"MEDIUMPURPLE2", MEDIUMPURPLE2},
        {"MEDIUMPURPLE3", MEDIUMPURPLE3},
        {"MEDIUMPURPLE4", MEDIUMPURPLE4},
        {"MEDIUMSEAGREEN", MEDIUMSEAGREEN},
        {"MEDIUMSLATEBLUE", MEDIUMSLATEBLUE},
        {"MEDIUMSPRINGGREEN", MEDIUMSPRINGGREEN},
        {"MEDIUMTURQUOISE", MEDIUMTURQUOISE},
        {"MEDIUMVIOLETRED", MEDIUMVIOLETRED},
        {"MIDNIGHTBLUE", MIDNIGHTBLUE},
        {"MINTCREAM", MINTCREAM},
        {"MISTYROSE", MISTYROSE},
        {"MISTYROSE1", MISTYROSE1},
        {"MISTYROSE2", MISTYROSE2},
        {"MISTYROSE3", MISTYROSE3},
        {"MISTYROSE4", MISTYROSE4},
        {"MOCCASIN", MOCCASIN},
        {"NAVAJOWHITE", NAVAJOWHITE},
        {"NAVAJOWHITE1", NAVAJOWHITE1},
        {"NAVAJOWHITE2", NAVAJOWHITE2},
        {"NAVAJOWHITE3", NAVAJOWHITE3},
        {"NAVAJOWHITE4", NAVAJOWHITE4},
        {"NAVY", NAVY},
        {"NAVYBLUE", NAVYBLUE},
        {"OLDLACE", OLDLACE},
        {"OLIVE", OLIVE},
        {"OLIVEDRAB", OLIVEDRAB},
        {"OLIVEDRAB1", OLIVEDRAB1},
        {"OLIVEDRAB2", OLIVEDRAB2},
        {"OLIVEDRAB3", OLIVEDRAB3},
        {"OLIVEDRAB4", OLIVEDRAB4},
        {"ORANGE", ORANGE},
        {"ORANGE1", ORANGE1},
        {"ORANGE2", ORANGE2},
        {"ORANGE3", ORANGE3},
        {"ORANGE4", ORANGE4},
        {"ORANGERED", ORANGERED},
        {"ORANGERED1", ORANGERED1},
        {"ORANGERED2", ORANGERED2},
        {"ORANGERED3", ORANGERED3},
        {"ORANGERED4", ORANGERED4},
        {"ORCHID", ORCHID},
        {"ORCHID1", ORCHID1},
        {"ORCHID2", ORCHID2},
        {"ORCHID3", ORCHID3},
        {"ORCHID4", ORCHID4},
        {"PALEGOLDENROD", PALEGOLDENROD},
        {"PALEGREEN", PALEGREEN},
        {"PALEGREEN1", PALEGREEN1},
        {"PALEGREEN2", PALEGREEN2},
        {"PALEGREEN3", PALEGREEN3},
        {"PALEGREEN4", PALEGREEN4},
        {"PALETURQUOISE", PALETURQUOISE},
        {"PALETURQUOISE1", PALETURQUOISE1},
        {"PALETURQUOISE2", PALETURQUOISE2},
        {"PALETURQUOISE3", PALETURQUOISE3},
        {"PALETURQUOISE4", PALETURQUOISE4},
        {"PALEVIOLETRED", PALEVIOLETRED},
        {"PALEVIOLETRED1", PALEVIOLETRED1},
        {"PALEVIOLETRED2", PALEVIOLETRED2},
        {"PALEVIOLETRED3", PALEVIOLETRED3},
        {"PALEVIOLETRED4", PALEVIOLETRED4},
        {"PAPAYAWHIP", PAPAYAWHIP},
        {"PEACHPUFF", PEACHPUFF},
        {"PEACHPUFF1", PEACHPUFF1},
        {"PEACHPUFF2", PEACHPUFF2},
        {"PEACHPUFF3", PEACHPUFF3},
        {"PEACHPUFF4", PEACHPUFF4},
        {"PERU", PERU},
        {"PINK", PINK},
        {"PINK1", PINK1},
        {"PINK2", PINK2},
        {"PINK3", PINK3},
        {"PINK4", PINK4},
        {"PLUM", PLUM},
        {"PLUM1", PLUM1},
        {"PLUM2", PLUM2},
        {"PLUM3", PLUM3},
        {"PLUM4", PLUM4},
        {"POWDERBLUE", POWDERBLUE},
        {"PURPLE", PURPLE},
        {"PURPLE1", PURPLE1},
        {"PURPLE2", PURPLE2},
        {"PURPLE3", PURPLE3},
        {"PURPLE4", PURPLE4},
        {"REBECCAPURPLE", REBECCAPURPLE},
        {"RED", RED},
        {"RED1", RED1},
        {"RED2", RED2},
        {"RED3", RED3},
        {"RED4", RED4},
        {"ROSYBROWN", ROSYBROWN},
        {"ROSYBROWN1", ROSYBROWN1},
        {"ROSYBROWN2", ROSYBROWN2},
        {"ROSYBROWN3", ROSYBROWN3},
        {"ROSYBROWN4", ROSYBROWN4},
        {"ROYALBLUE", ROYALBLUE},
        {"ROYALBLUE1", ROYALBLUE1},
        {"ROYALBLUE2", ROYALBLUE2},
        {"ROYALBLUE3", ROYALBLUE3},
        {"ROYALBLUE4", ROYALBLUE4},
        {"SADDLEBROWN", SADDLEBROWN},
        {"SALMON", SALMON},
        {"SALMON1", SALMON1},
        {"SALMON2", SALMON2},
        {"SALMON3", SALMON3},
        {"SALMON4", SALMON4},
        {"SANDYBROWN", SANDYBROWN},
        {"SEAGREEN", SEAGREEN},
        {"SEAGREEN1", SEAGREEN1},
        {"SEAGREEN2", SEAGREEN2},
        {"SEAGREEN3", SEAGREEN3},
        {"SEAGREEN4", SEAGREEN4},
        {"SEASHELL", SEASHELL},
        {"SEASHELL1", SEASHELL1},
        {"SEASHELL2", SEASHELL2},
        {"SEASHELL3", SEASHELL3},
        {"SEASHELL4", SEASHELL4},
        {"SIENNA", SIENNA},
        {"SIENNA1", SIENNA1},
        {"SIENNA2", SIENNA2},
        {"SIENNA3", SIENNA3},
        {"SIENNA4", SIENNA4},
        {"SILVER", SILVER},
        {"SKYBLUE", SKYBLUE},
        {"SKYBLUE1", SKYBLUE1},
        {"SKYBLUE2", SKYBLUE2},
        {"SKYBLUE3", SKYBLUE3},
        {"SKYBLUE4", SKYBLUE4},
        {"SLATEBLUE", SLATEBLUE},
        {"SLATEBLUE1", SLATEBLUE1},
        {"SLATEBLUE2", SLATEBLUE2},
        {"SLATEBLUE3", SLATEBLUE3},
        {"SLATEBLUE4", SLATEBLUE4},
        {"SLATEGRAY", SLATEGRAY},
        {"SLATEGRAY1", SLATEGRAY1},
        {"SLATEGRAY2", SLATEGRAY2},
        {"SLATEGRAY3", SLATEGRAY3},
        {"SLATEGRAY4", SLATEGRAY4},
        {"SLATEGREY", SLATEGREY},
        {"SNOW", SNOW},
        {"SNOW1", SNOW1},
        {"SNOW2", SNOW2},
        {"SNOW3", SNOW3},
        {"SNOW4", SNOW4},
        {"SPRINGGREEN", SPRINGGREEN},
        {"SPRINGGREEN1", SPRINGGREEN1},
        {"SPRINGGREEN2", SPRINGGREEN2},
        {"SPRINGGREEN3", SPRINGGREEN3},
        {"SPRINGGREEN4", SPRINGGREEN4},
        {"STEELBLUE", STEELBLUE},
        {"STEELBLUE1", STEELBLUE1},
        {"STEELBLUE2", STEELBLUE2},
        {"STEELBLUE3", STEELBLUE3},
        {"STEELBLUE4", STEELBLUE4},
        {"TAN", TAN},
        {"TAN1", TAN1},
        {"TAN2", TAN2},
        {"TAN3", TAN3},
        {"TAN4", TAN4},
        {"TEAL", TEAL},
        {"THISTLE", THISTLE},
        {"THISTLE1", THISTLE1},
        {"THISTLE2", THISTLE2},
        {"THISTLE3", THISTLE3},
        {"THISTLE4", THISTLE4},
        {"TOMATO", TOMATO},
        {"TOMATO1", TOMATO1},
        {"TOMATO2", TOMATO2},
        {"TOMATO3", TOMATO3},
        {"TOMATO4", TOMATO4},
        {"TURQUOISE", TURQUOISE},
        {"TURQUOISE1", TURQUOISE1},
        {"TURQUOISE2", TURQUOISE2},
        {"TURQUOISE3", TURQUOISE3},
        {"TURQUOISE4", TURQUOISE4},
        {"VIOLET", VIOLET},
        {"VIOLETRED", VIOLETRED},
        {"VIOLETRED1", VIOLETRED1},
        {"VIOLETRED2", VIOLETRED2},
        {"VIOLETRED3", VIOLETRED3},
        {"VIOLETRED4", VIOLETRED4},
        {"WHEAT", WHEAT},
        {"WHEAT1", WHEAT1},
        {"WHEAT2", WHEAT2},
        {"WHEAT3", WHEAT3},
        {"WHEAT4", WHEAT4},
        {"WHITE", WHITE},
        {"WHITESMOKE", WHITESMOKE},
        {"YELLOW", YELLOW},
        {"YELLOW1", YELLOW1},
        {"YELLOW2", YELLOW2},
        {"YELLOW3", YELLOW3},
        {"YELLOW4", YELLOW4},
        {"YELLOWGREEN", YELLOWGREEN},
        {"TRANSPARENT_BLACK", TRANSPARENT_BLACK}
    }};
}

namespace te::math {
    template <std::floating_point T = float> inline constexpr T PI = std::numbers::pi_v<T>;
    template <std::floating_point T = float> inline constexpr T TAU = T(2)*PI<T>;
    template <std::floating_point T = float> inline constexpr T HALF_PI = PI<T>/T(2);
    template <std::floating_point T = float> inline constexpr T QUARTER_PI = PI<T>/T(4);
    template <std::floating_point T = float> inline constexpr T E = std::numbers::e_v<T>;
    template <std::floating_point T = float> inline constexpr T SQRT2 = std::numbers::sqrt2_v<T>;
    template <std::floating_point T = float> inline constexpr T SQRT3 = std::numbers::sqrt3_v<T>;
    template <std::floating_point T = float> inline constexpr T PHI = std::numbers::phi_v<T>;
    template <std::floating_point T = float> inline constexpr T LN2 = std::numbers::ln2_v<T>;
    template <std::floating_point T = float> inline constexpr T LN10 = std::numbers::ln10_v<T>;
    template <std::floating_point T = float> inline constexpr T DEG_TO_RAD = PI<T>/T(180);
    template <std::floating_point T = float> inline constexpr T RAD_TO_DEG = T(180)/PI<T>;
    template <std::floating_point T = float> inline constexpr T EPSILON = std::numeric_limits<T>::epsilon();
    template <std::floating_point T = float> inline constexpr T INFINITY_VALUE = std::numeric_limits<T>::infinity();
    template <std::floating_point T = float> inline constexpr T QUIET_NAN = std::numeric_limits<T>::quiet_NaN();
    template <scalar T, std::size_t N, std::size_t I> requires (N >= 2 && I < N)
    inline constexpr vector<T,N> unit_axis = []() consteval { vector<T,N> v{}; v[I]=T(1); return v; }();

    namespace detail {
        template <bool LH, bool ZO, std::floating_point T>
        constexpr mat<T,4> projection_frustum(T l,T r,T b,T t,T n,T f) {
            constexpr T h = LH ? T(1) : T(-1);
            mat<T,4> m{};
            m[0][0]=T(2)*n/(r-l); m[1][1]=T(2)*n/(t-b);
            m[2][0]=-h*(r+l)/(r-l); m[2][1]=-h*(t+b)/(t-b);
            if constexpr (ZO) { m[2][2]=h*f/(f-n); m[3][2]=-n*(f/(f-n)); }
            else { m[2][2]=h*(f+n)/(f-n); m[3][2]=-T(2)*n*(f/(f-n)); }
            m[2][3]=h;
            return m;
        }
        template <bool LH, bool ZO, std::floating_point T>
        constexpr mat<T,4> projection_perspective(T fovy,T aspect,T n,T f) {
            constexpr T h = LH ? T(1) : T(-1);
            const T cot = T(1)/std::tan(fovy/T(2));
            mat<T,4> m{}; m[0][0]=cot/aspect; m[1][1]=cot; m[2][3]=h;
            if constexpr (ZO) { m[2][2]=h*f/(f-n); m[3][2]=-n*(f/(f-n)); }
            else { m[2][2]=h*(f+n)/(f-n); m[3][2]=-T(2)*n*(f/(f-n)); }
            return m;
        }
        template <bool LH, bool ZO, std::floating_point T>
        TE_MATH_HOT_INLINE constexpr mat<T,4> projection_ortho(T l,T r,T b,T t,T n,T f) {
            constexpr T h = LH ? T(1) : T(-1);
            return mat<T,4>{vec<T,4>{T(2)/(r-l),0,0,0},vec<T,4>{0,T(2)/(t-b),0,0},
                            vec<T,4>{0,0,h*(ZO ? T(1):T(2))/(f-n),0},
                            vec<T,4>{-(r+l)/(r-l),-(t+b)/(t-b),ZO ? -n/(f-n) : -(f+n)/(f-n),T(1)}};
        }
        template <bool LH, std::floating_point T>
        constexpr mat<T,4> view_look_at(const vec<T,3>& eye,const vec<T,3>& target,const vec<T,3>& up_dir) {
            const auto f=normalize_unchecked(target-eye);
            const auto s=normalize_unchecked(LH ? cross(up_dir,f):cross(f,up_dir));
            const auto u=LH ? cross(f,s):cross(s,f);
            const auto z=LH ? f:-f;
            return mat<T,4>{{vec<T,4>{s.x,u.x,z.x,0},vec<T,4>{s.y,u.y,z.y,0},
                vec<T,4>{s.z,u.z,z.z,0},vec<T,4>{-dot(s,eye),-dot(u,eye),-dot(z,eye),1}}};
        }
    }
    template <std::floating_point T> constexpr mat<T,4> perspective_rh_no(T y,T a,T n,T f){return detail::projection_perspective<false,false>(y,a,n,f);}
    template <std::floating_point T> constexpr mat<T,4> perspective_lh_no(T y,T a,T n,T f){return detail::projection_perspective<true,false>(y,a,n,f);}
    template <std::floating_point T> constexpr mat<T,4> perspective_lh_zo(T y,T a,T n,T f){return detail::projection_perspective<true,true>(y,a,n,f);}
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr mat<T,4> orthographic_rh_no(T l,T r,T b,T t,T n,T f){return detail::projection_ortho<false,false>(l,r,b,t,n,f);}
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr mat<T,4> orthographic_lh_no(T l,T r,T b,T t,T n,T f){return detail::projection_ortho<true,false>(l,r,b,t,n,f);}
    template <std::floating_point T> TE_MATH_HOT_INLINE constexpr mat<T,4> orthographic_lh_zo(T l,T r,T b,T t,T n,T f){return detail::projection_ortho<true,true>(l,r,b,t,n,f);}
    template <std::floating_point T> constexpr mat<T,4> frustum_rh_zo(T l,T r,T b,T t,T n,T f){return detail::projection_frustum<false,true>(l,r,b,t,n,f);}
    template <std::floating_point T> constexpr mat<T,4> frustum_rh_no(T l,T r,T b,T t,T n,T f){return detail::projection_frustum<false,false>(l,r,b,t,n,f);}
    template <std::floating_point T> constexpr mat<T,4> frustum_lh_zo(T l,T r,T b,T t,T n,T f){return detail::projection_frustum<true,true>(l,r,b,t,n,f);}
    template <std::floating_point T> constexpr mat<T,4> frustum_lh_no(T l,T r,T b,T t,T n,T f){return detail::projection_frustum<true,false>(l,r,b,t,n,f);}
    template <std::floating_point T> constexpr mat<T,4> perspective_reverse_rh_zo(T y,T a,T n,T f){
        const T cot=T(1)/std::tan(y/T(2)); mat<T,4> m{};
        m[0][0]=cot/a; m[1][1]=cot; m[2][2]=n/(f-n); m[2][3]=-1; m[3][2]=n*(f/(f-n)); return m;
    }
    template <std::floating_point T> constexpr mat<T,4> perspective_reverse_lh_zo(T y,T a,T n,T f){
        auto m=perspective_reverse_rh_zo(y,a,n,f); m[2][2]=-m[2][2]; m[2][3]=1; return m;
    }
    template <std::floating_point T> constexpr mat<T,4> perspective_infinite_rh_zo(T y,T a,T n){
        auto m=perspective_infinite_reverse_rh_zo(y,a,n); m[2][2]=-1; m[3][2]=-n; return m;
    }
    template <std::floating_point T> constexpr mat<T,4> perspective_infinite_lh_zo(T y,T a,T n){
        auto m=perspective_infinite_rh_zo(y,a,n); m[2][2]=1; m[2][3]=1; return m;
    }
    template <std::floating_point T> constexpr mat<T,4> perspective_infinite_reverse_lh_zo(T y,T a,T n){
        auto m=perspective_infinite_reverse_rh_zo(y,a,n); m[2][3]=1; return m;
    }
    template <std::floating_point T> constexpr mat<T,4> look_at_rh(const vec<T,3>& e,const vec<T,3>& t,const vec<T,3>& u){return detail::view_look_at<false>(e,t,u);}
    template <std::floating_point T> constexpr mat<T,4> look_at_lh(const vec<T,3>& e,const vec<T,3>& t,const vec<T,3>& u){return detail::view_look_at<true>(e,t,u);}
    template <std::floating_point T> constexpr mat<T,4> rotation_matrix(T angle,const vec<T,3>& unit_axis){return mat4_cast_unit(angle_axis_unit(angle,unit_axis));}
}

namespace te::math {
    template<scalar T> TE_MATH_HOT_INLINE constexpr T min(T a,T b){return std::min(a,b);}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T max(T a,T b){return std::max(a,b);}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T clamp(T x,T a,T b){return std::clamp(x,a,b);}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T abs(T x){if constexpr(std::unsigned_integral<T>)return x;else return T(std::abs(x));}
    template<std::integral T,std::size_t N> requires scalar<T> constexpr vec<T,N> abs(const vec<T,N>& v){return generate<T,N>([&](auto i){return te::math::abs(v[i]);});}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T sign(T x){if constexpr(std::unsigned_integral<T>)return T(x!=0);else return T((x>T(0))-(x<T(0)));}
#define TE_MATH_SCALAR_STD(name) template<std::floating_point T> TE_MATH_HOT_INLINE constexpr T name(T x){return std::name(x);}
    TE_MATH_SCALAR_STD(sin) TE_MATH_SCALAR_STD(cos) TE_MATH_SCALAR_STD(tan)
    TE_MATH_SCALAR_STD(asin) TE_MATH_SCALAR_STD(acos) TE_MATH_SCALAR_STD(atan)
    TE_MATH_SCALAR_STD(sinh) TE_MATH_SCALAR_STD(cosh) TE_MATH_SCALAR_STD(tanh)
    TE_MATH_SCALAR_STD(asinh) TE_MATH_SCALAR_STD(acosh) TE_MATH_SCALAR_STD(atanh)
    TE_MATH_SCALAR_STD(exp) TE_MATH_SCALAR_STD(exp2) TE_MATH_SCALAR_STD(expm1)
    TE_MATH_SCALAR_STD(log) TE_MATH_SCALAR_STD(log2) TE_MATH_SCALAR_STD(log1p)
    TE_MATH_SCALAR_STD(log10) TE_MATH_SCALAR_STD(sqrt) TE_MATH_SCALAR_STD(cbrt)
    TE_MATH_SCALAR_STD(floor) TE_MATH_SCALAR_STD(ceil) TE_MATH_SCALAR_STD(trunc) TE_MATH_SCALAR_STD(round)
#undef TE_MATH_SCALAR_STD
    template<std::floating_point T> TE_MATH_HOT_INLINE constexpr T pow(T x,T y){return std::pow(x,y);}
    template<std::floating_point T> constexpr T atan2(T y,T x){return std::atan2(y,x);}
    template<std::floating_point T> constexpr T atan(T y,T x){return std::atan2(y,x);}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> atan(const vec<T,N>& y,const vec<T,N>& x){return atan2(y,x);}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> log10(const vec<T,N>& a){return generate<T,N>([&](auto i){return std::log10(a[i]);});}
    template<std::floating_point T> constexpr T inversesqrt(T x){return T(1)/std::sqrt(x);}
    template<std::floating_point T> constexpr T step(T edge,T x){return x<edge?T(0):T(1);}
    template<std::floating_point T> constexpr T fma(T x,T y,T z){return std::fma(x,y,z);}
    template<std::floating_point T> constexpr T modf(T x,T& whole){return std::modf(x,&whole);}
    template<std::floating_point T> constexpr T frexp(T x,int& exponent){return std::frexp(x,&exponent);}
    template<std::floating_point T> constexpr T ldexp(T x,int exponent){return std::ldexp(x,exponent);}
    template<std::floating_point T> constexpr bool isnan(T x){return std::isnan(x);}
    template<std::floating_point T> constexpr bool isinf(T x){return std::isinf(x);}
    template<std::floating_point T> constexpr bool finite(T x){return std::isfinite(x);}
    template<std::floating_point T,std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T,N> pow(const vec<T,N>& a,std::type_identity_t<T> b){return generate<T,N>([&](auto i){return std::pow(a[i],b);});}
    template<scalar T,std::same_as<bool> B> TE_MATH_HOT_INLINE constexpr T mix(T a,T b,B select_b){return select_b?b:a;}
    template<scalar T,std::size_t N,std::same_as<bool> B> TE_MATH_HOT_INLINE constexpr vec<T,N> mix(const vec<T,N>& a,const vec<T,N>& b,B select_b){return select_b?b:a;}
    template<std::integral T,std::size_t N> requires scalar<T> TE_MATH_HOT_INLINE constexpr vec<T,N> mix(const vec<T,N>& a,const vec<T,N>& b,mask<N> m){return select(m,b,a);}
    template<std::floating_point T> constexpr T lerp(T a,T b,T x){return std::lerp(a,b,x);}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> lerp(const vec<T,N>& a,const vec<T,N>& b,T x){return mix_robust(a,b,x);}
    template<std::floating_point T> constexpr T inverse_lerp(T a,T b,T x){return (x-a)/(b-a);}
    template<std::floating_point T> constexpr T remap(T x,T a,T b,T c,T d){return std::lerp(c,d,inverse_lerp(a,b,x));}
    template<std::floating_point T> constexpr T smootherstep(T a,T b,T x){T t=saturate((x-a)/(b-a));return t*t*t*(t*(t*T(6)-T(15))+T(10));}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> smootherstep(T a,T b,const vec<T,N>& x){return generate<T,N>([&](auto i){return smootherstep(a,b,x[i]);});}
    template<class V,std::floating_point T> constexpr V hermite(const V& p0,const V& m0,const V& p1,const V& m1,T x){T x2=x*x,x3=x2*x;return p0*(T(2)*x3-T(3)*x2+T(1))+m0*(x3-T(2)*x2+x)+p1*(-T(2)*x3+T(3)*x2)+m1*(x3-x2);}
    template<class V,std::floating_point T> TE_MATH_HOT_INLINE constexpr V catmull_rom(const V& p0,const V& p1,const V& p2,const V& p3,T x){
        // Evaluate the four scalar basis weights once, not once per vector lane.
        const T x2=x*x,x3=x2*x;
        const T a=-x3+T(2)*x2-x,b=T(3)*x3-T(5)*x2+T(2),c=-T(3)*x3+T(4)*x2+x,d=x3-x2;
        return (p0*a+p1*b+p2*c+p3*d)*T(.5);
    }
    template<class V,std::floating_point T> constexpr V cubic(const V& a,const V& b,const V& c,const V& d,T x){return ((a*x+b)*x+c)*x+d;}
    template<class V,std::floating_point T> constexpr V bezier_quadratic(const V& a,const V& b,const V& c,T x){T y=T(1)-x;return a*(y*y)+b*(T(2)*x*y)+c*(x*x);}
    template<class V,std::floating_point T> constexpr V bezier_cubic(const V& a,const V& b,const V& c,const V& d,T x){T y=T(1)-x;return a*(y*y*y)+b*(T(3)*x*y*y)+c*(T(3)*x*x*y)+d*(x*x*x);}
    template<std::floating_point T> constexpr T repeat(T x){return fract(x);}
    template<std::floating_point T> constexpr T mirror_repeat(T x){return T(1)-std::abs(mod(x,T(2))-T(1));}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> repeat(const vec<T,N>& x){return fract(x);}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> mirror_repeat(const vec<T,N>& x){return generate<T,N>([&](auto i){return mirror_repeat(x[i]);});}
    template<scalar T,std::size_t N> constexpr T comp_add(const vec<T,N>& v){T r=v[0];for(std::size_t i=1;i<N;++i)r=detail::sum(r,v[i]);return r;}
    template<scalar T,std::size_t N> constexpr T comp_mul(const vec<T,N>& v){T r=v[0];for(std::size_t i=1;i<N;++i)r=detail::product(r,v[i]);return r;}
    template<scalar T,std::size_t N> constexpr T comp_min(const vec<T,N>& v){T r=v[0];for(std::size_t i=1;i<N;++i)r=std::min(r,v[i]);return r;}
    template<scalar T,std::size_t N> constexpr T comp_max(const vec<T,N>& v){T r=v[0];for(std::size_t i=1;i<N;++i)r=std::max(r,v[i]);return r;}
    template<std::floating_point T> constexpr bool epsilon_equal(T a,T b,T e){return std::abs(a-b)<e;}
    template<std::floating_point T> constexpr bool epsilon_not_equal(T a,T b,T e){return std::abs(a-b)>=e;}
    template<std::floating_point T,std::size_t N> constexpr mask<N> epsilon_equal(const vec<T,N>& a,const vec<T,N>& b,T e){return less_than(abs(a-b),vec<T,N>(e));}
    template<std::floating_point T,std::size_t N> constexpr mask<N> epsilon_not_equal(const vec<T,N>& a,const vec<T,N>& b,T e){return greater_equal(abs(a-b),vec<T,N>(e));}
    template<std::floating_point T,std::size_t N> constexpr bool is_null(const vec<T,N>& a,T e){return all(less_equal(abs(a),vec<T,N>(e)));}
    template<std::floating_point T,std::size_t N> constexpr bool is_normalized(const vec<T,N>& a,T e){return std::abs(length(a)-T(1))<=T(2)*e;}
    template<std::floating_point T,std::size_t N> constexpr bool are_orthogonal(const vec<T,N>& a,const vec<T,N>& b,T e){return std::abs(dot(a,b))<=std::max(T(1),length(a))*std::max(T(1),length(b))*e;}
    template<std::floating_point T> constexpr T length2(T x){return x*x;}
    template<scalar T,std::size_t N> constexpr T length2(const vec<T,N>& v){return dot(v,v);}
    template<std::floating_point T,std::size_t N> constexpr T distance2(const vec<T,N>& a,const vec<T,N>& b){return distance_squared(a,b);}
    template<std::floating_point T,std::size_t N> constexpr T l1_norm(const vec<T,N>& v){return comp_add(abs(v));}
    template<std::floating_point T,std::size_t N> constexpr T l2_norm(const vec<T,N>& v){return length(v);}
    template<std::floating_point T,std::size_t N> constexpr T lx_norm(const vec<T,N>& v,unsigned p){assert(p>0);T s=0;for(std::size_t i=0;i<N;++i)s+=std::pow(std::abs(v[i]),T(p));return std::pow(s,T(1)/T(p));}
    template<std::floating_point T,std::size_t N> constexpr T linf_norm(const vec<T,N>& v){return comp_max(abs(v));}
    template<scalar T,std::size_t C,std::size_t R> constexpr vec<T,C> row(const mat<T,C,R>& m,std::size_t r){assert(r<R);return generate<T,C>([&](auto c){return m[c][r];});}
    template<scalar T,std::size_t C,std::size_t R> constexpr mat<T,C,R> row(mat<T,C,R> m,std::size_t r,const vec<T,C>& v){assert(r<R);for(std::size_t c=0;c<C;++c)m[c][r]=v[c];return m;}
    template<scalar T,std::size_t C,std::size_t R> constexpr vec<T,R> column(const mat<T,C,R>& m,std::size_t c){assert(c<C);return m[c];}
    template<scalar T,std::size_t C,std::size_t R> constexpr mat<T,C,R> column(mat<T,C,R> m,std::size_t c,const vec<T,R>& v){assert(c<C);m[c]=v;return m;}
    template<scalar T,std::size_t N> constexpr mat<T,N> diagonal_matrix(const vec<T,N>& v){mat<T,N> m{};for(std::size_t i=0;i<N;++i)m[i][i]=v[i];return m;}
    template<scalar T,std::size_t C,std::size_t R> TE_MATH_HOT_INLINE constexpr vec<T,std::min(C,R)> diagonal(const mat<T,C,R>& m){return generate<T,std::min(C,R)>([&](auto i){return m[i][i];});}
    template<std::floating_point T,std::size_t N> constexpr mat<T,N> inverse_transpose(const mat<T,N>& m){return transpose(inverse(m));}
    template<std::floating_point T,std::size_t N> constexpr bool is_identity(const mat<T,N>& m,T e){for(std::size_t c=0;c<N;++c)for(std::size_t r=0;r<N;++r)if(!(std::abs(m[c][r]-T(c==r))<=e))return false;return true;}
    template<std::floating_point T,std::size_t N> constexpr bool is_orthonormal(const mat<T,N>& m,T e){return is_identity(transpose(m)*m,e);}
    template<std::floating_point T> constexpr mat<T,4> translate(const mat<T,4>& m,const vec<T,3>& v){return {m[0],m[1],m[2],m[0]*v.x+m[1]*v.y+m[2]*v.z+m[3]};}
    template<std::floating_point T> constexpr mat<T,4> scale(const mat<T,4>& m,const vec<T,3>& v){return {m[0]*v.x,m[1]*v.y,m[2]*v.z,m[3]};}
    template<std::floating_point T> constexpr mat<T,4> rotate(const mat<T,4>& m,T angle,const vec<T,3>& axis){auto r=rotation_matrix(angle,normalize(axis));return {m[0]*r[0].x+m[1]*r[0].y+m[2]*r[0].z,m[0]*r[1].x+m[1]*r[1].y+m[2]*r[1].z,m[0]*r[2].x+m[1]*r[2].y+m[2]*r[2].z,m[3]};}
    template<std::floating_point T> constexpr vec<T,3> rotate(const vec<T,3>& v,T angle,const vec<T,3>& axis){return rotate_unit(angle_axis_unit(angle,normalize(axis)),v);}
    template<std::floating_point T> constexpr mat<T,3> translate(const mat<T,3>& m,const vec<T,2>& v){return {m[0],m[1],m[0]*v.x+m[1]*v.y+m[2]};}
    template<std::floating_point T> constexpr mat<T,3> scale(const mat<T,3>& m,const vec<T,2>& v){return {m[0]*v.x,m[1]*v.y,m[2]};}
    template<std::floating_point T> constexpr mat<T,3> rotate(const mat<T,3>& m,T a){T c=std::cos(a),s=std::sin(a);return {m[0]*c+m[1]*s,m[1]*c-m[0]*s,m[2]};}
    template<std::floating_point T> constexpr quat_t<T> angle_axis(T a,const vec<T,3>& axis){return angle_axis_unit(a,axis);}
    template<std::floating_point T> constexpr T angle(quat_t<T> q){return T(2)*std::atan2(length_robust(q.xyz()),q.w);}
    template<std::floating_point T> constexpr vec<T,3> axis(quat_t<T> q){auto v=q.xyz();auto n=try_normalize(v);return n?*n:vec<T,3>{0,0,1};}
    template<std::floating_point T> constexpr mat<T,3> mat3_cast(quat_t<T> q){return mat3_cast_unit(q);}
    template<std::floating_point T> constexpr mat<T,4> mat4_cast(quat_t<T> q){return mat4_cast_unit(q);}
    template<std::floating_point T> constexpr quat_t<T> quat_cast(const mat<T,3>& m){return quat_cast_unit(m);}
    template<std::floating_point T> constexpr quat_t<T> quat_cast(const mat<T,4>& m){return quat_cast_unit(m.template cast<T,3,3>());}
    template<bool ZeroToOne,std::floating_point T> constexpr vec<T,3> project_window(const vec<T,3>& p,const mat<T,4>& model,const mat<T,4>& projection,const vec<T,4>& viewport){auto q=projection*(model*vec<T,4>{p,T(1)});auto n=vec<T,3>{q.x,q.y,q.z}/q.w;return {viewport.x+(n.x*T(.5)+T(.5))*viewport.z,viewport.y+(n.y*T(.5)+T(.5))*viewport.w,ZeroToOne?n.z:n.z*T(.5)+T(.5)};}
    template<bool ZeroToOne,std::floating_point T> constexpr vec<T,3> unproject_window(const vec<T,3>& p,const mat<T,4>& model,const mat<T,4>& projection,const vec<T,4>& viewport){vec<T,4> n{T(2)*(p.x-viewport.x)/viewport.z-T(1),T(2)*(p.y-viewport.y)/viewport.w-T(1),ZeroToOne?p.z:T(2)*p.z-T(1),T(1)};auto q=inverse(projection*model)*n;return vec<T,3>{q.x,q.y,q.z}/q.w;}
    template<std::floating_point T> constexpr vec<T,3> project_zo(const vec<T,3>& p,const mat<T,4>& m,const mat<T,4>& q,const vec<T,4>& v){return project_window<true>(p,m,q,v);}
    template<std::floating_point T> constexpr vec<T,3> project_no(const vec<T,3>& p,const mat<T,4>& m,const mat<T,4>& q,const vec<T,4>& v){return project_window<false>(p,m,q,v);}
    template<std::floating_point T> constexpr vec<T,3> unproject_zo(const vec<T,3>& p,const mat<T,4>& m,const mat<T,4>& q,const vec<T,4>& v){return unproject_window<true>(p,m,q,v);}
    template<std::floating_point T> constexpr vec<T,3> unproject_no(const vec<T,3>& p,const mat<T,4>& m,const mat<T,4>& q,const vec<T,4>& v){return unproject_window<false>(p,m,q,v);}
}
namespace te::math {
    template<std::integral T> requires scalar<T> constexpr int bit_count(T x){return std::popcount(static_cast<std::make_unsigned_t<T>>(x));}
    template<std::integral T> requires scalar<T> constexpr int find_lsb(T x){using U=std::make_unsigned_t<T>;return x==0?-1:std::countr_zero(U(x));}
    template<std::integral T> requires scalar<T> constexpr int find_msb(T x){using U=std::make_unsigned_t<T>;U u=U(x);if constexpr(std::signed_integral<T>)if(x<0)u=U(~u);return u==0?-1:std::numeric_limits<U>::digits-1-std::countl_zero(u);}
    template<std::integral T> requires scalar<T> TE_MATH_HOT_INLINE constexpr T bitfield_reverse(T x){
        using U=std::make_unsigned_t<T>;
        if constexpr(sizeof(U)<=8){
            U u=static_cast<U>(x);
            constexpr U m1=U(0x5555555555555555ULL),m2=U(0x3333333333333333ULL),m4=U(0x0f0f0f0f0f0f0f0fULL);
            u=U(((u&m1)<<1)|((u&U(~m1))>>1));
            u=U(((u&m2)<<2)|((u&U(~m2))>>2));
            u=U(((u&m4)<<4)|((u&U(~m4))>>4));
            if constexpr(sizeof(U)>=2){constexpr U m=U(0x00ff00ff00ff00ffULL);u=U(((u&m)<<8)|((u&U(~m))>>8));}
            if constexpr(sizeof(U)>=4){constexpr U m=U(0x0000ffff0000ffffULL);u=U(((u&m)<<16)|((u&U(~m))>>16));}
            if constexpr(sizeof(U)>=8){constexpr U m=U(0x00000000ffffffffULL);u=U(((u&m)<<32)|((u&U(~m))>>32));}
            return std::bit_cast<T>(u);
        }else{
            constexpr unsigned n=std::numeric_limits<U>::digits;
            U u=static_cast<U>(x);for(unsigned k=1;k<n;k*=2){constexpr U ones=U(~U(0));U m=U(ones/(U(1)+(U(1)<<k)));u=U((U(u&m)<<k)|U((u>>k)&m));}return std::bit_cast<T>(u);
        }
    }
    template<std::integral T> requires scalar<T> TE_MATH_HOT_INLINE constexpr T bitfield_extract(T value,int offset,int bits){
        using U=std::make_unsigned_t<T>; constexpr int n=std::numeric_limits<U>::digits;
        assert(offset>=0&&bits>=0&&offset<=n&&bits<=n-offset);
        if(bits==0)return T(0);if(bits==n)return value;
        const U m=U((U(1)<<bits)-U(1)),u=U((U(value)>>offset)&m);
        if constexpr(std::signed_integral<T>){const U sign=U(U(1)<<(bits-1));return std::bit_cast<T>(U((u^sign)-sign));}
        else return u;
    }
    template<std::integral T> requires scalar<T> constexpr T bitfield_insert(T base,T insert,int offset,int bits){using U=std::make_unsigned_t<T>;constexpr int n=std::numeric_limits<U>::digits;assert(offset>=0&&bits>=0&&offset<=n&&bits<=n-offset);if(bits==0)return base;if(bits==n)return insert;U m=U((U(1)<<bits)-U(1));U field=U(m<<offset);return std::bit_cast<T>(U((U(base)&U(~field))|U((U(insert)&m)<<offset)));}
#define TE_MATH_BIT_VEC(name,Out) template<std::integral T,std::size_t N> requires scalar<T> constexpr vec<Out,N> name(const vec<T,N>& v){return generate<Out,N>([&](auto i){return name(v[i]);});}
    TE_MATH_BIT_VEC(find_lsb,int) TE_MATH_BIT_VEC(find_msb,int) TE_MATH_BIT_VEC(bitfield_reverse,T)
    template<std::integral T,std::size_t N> requires scalar<T> TE_MATH_HOT_INLINE constexpr vec<int,N> bit_count(const vec<T,N>& v){
        using U=std::make_unsigned_t<T>;
        if constexpr(small_dimension<N> && sizeof(U)<=8){
            // Parallel population counts in unsigned lanes permit compiler SLP.
            auto x=v.template cast<U>();
            x=x-((x>>U(1))&U(0x5555555555555555ULL));
            x=(x&U(0x3333333333333333ULL))+((x>>U(2))&U(0x3333333333333333ULL));
            x=(x+(x>>U(4)))&U(0x0f0f0f0f0f0f0f0fULL);
            if constexpr(sizeof(U)>=2)x=x+(x>>U(8));
            if constexpr(sizeof(U)>=4)x=x+(x>>U(16));
            if constexpr(sizeof(U)>=8)x=x+(x>>U(32));
            return (x&U(0x7f)).template cast<int>();
        }else return generate<int,N>([&](auto i){return bit_count(v[i]);});
    }
#undef TE_MATH_BIT_VEC
    template<std::integral T,std::size_t N> requires scalar<T> constexpr vec<T,N> bitfield_extract(const vec<T,N>& a,int o,int b){return generate<T,N>([&](auto i){return bitfield_extract(a[i],o,b);});}
    template<std::integral T,std::size_t N> requires scalar<T> constexpr vec<T,N> bitfield_insert(const vec<T,N>& a,const vec<T,N>& x,int o,int b){return generate<T,N>([&](auto i){return bitfield_insert(a[i],x[i],o,b);});}
    template<std::unsigned_integral T> requires scalar<T> constexpr T uadd_carry(T a,T b,T& carry){T x=T(a+b);carry=T(x<a);return x;}
    template<std::unsigned_integral T> requires scalar<T> constexpr T usub_borrow(T a,T b,T& borrow){borrow=T(a<b);return T(a-b);}
    template<std::unsigned_integral T,std::size_t N> requires scalar<T> constexpr vec<T,N> uadd_carry(const vec<T,N>& a,const vec<T,N>& b,vec<T,N>& carry){return generate<T,N>([&](auto i){return uadd_carry(a[i],b[i],carry[i]);});}
    template<std::unsigned_integral T,std::size_t N> requires scalar<T> constexpr vec<T,N> usub_borrow(const vec<T,N>& a,const vec<T,N>& b,vec<T,N>& borrow){return generate<T,N>([&](auto i){return usub_borrow(a[i],b[i],borrow[i]);});}
    constexpr void umul_extended(std::uint32_t a,std::uint32_t b,std::uint32_t& msb,std::uint32_t& lsb){auto p=std::uint64_t(a)*b;msb=std::uint32_t(p>>32);lsb=std::uint32_t(p);}
    constexpr void imul_extended(std::int32_t a,std::int32_t b,std::int32_t& msb,std::int32_t& lsb){auto p=std::uint64_t(std::int64_t(a)*b);msb=std::bit_cast<std::int32_t>(std::uint32_t(p>>32));lsb=std::bit_cast<std::int32_t>(std::uint32_t(p));}
    template<std::size_t N> constexpr void umul_extended(const vec<std::uint32_t,N>& a,const vec<std::uint32_t,N>& b,vec<std::uint32_t,N>& hi,vec<std::uint32_t,N>& lo){for(std::size_t i=0;i<N;++i)umul_extended(a[i],b[i],hi[i],lo[i]);}
    template<std::size_t N> constexpr void imul_extended(const vec<std::int32_t,N>& a,const vec<std::int32_t,N>& b,vec<std::int32_t,N>& hi,vec<std::int32_t,N>& lo){for(std::size_t i=0;i<N;++i)imul_extended(a[i],b[i],hi[i],lo[i]);}
    template<std::unsigned_integral T> requires scalar<T> constexpr bool is_power_of_two(T x){return std::has_single_bit(x);}
    template<std::unsigned_integral T> requires scalar<T> constexpr T floor_power_of_two(T x){return std::bit_floor(x);}
    template<std::unsigned_integral T> requires scalar<T> constexpr T ceil_power_of_two(T x){return std::bit_ceil(x);}
    template<std::unsigned_integral T> requires scalar<T> constexpr T rotate_left(T x,int k){return std::rotl(x,k);}
    template<std::unsigned_integral T> requires scalar<T> constexpr T rotate_right(T x,int k){return std::rotr(x,k);}
    constexpr std::int32_t float_bits_to_int(float x){return std::bit_cast<std::int32_t>(x);}
    constexpr std::uint32_t float_bits_to_uint(float x){return std::bit_cast<std::uint32_t>(x);}
    constexpr float int_bits_to_float(std::int32_t x){return std::bit_cast<float>(x);}
    constexpr float uint_bits_to_float(std::uint32_t x){return std::bit_cast<float>(x);}
    template<std::size_t N> constexpr vec<std::int32_t,N> float_bits_to_int(const vec<float,N>& a){return generate<std::int32_t,N>([&](auto i){return float_bits_to_int(a[i]);});}
    template<std::size_t N> constexpr vec<std::uint32_t,N> float_bits_to_uint(const vec<float,N>& a){return generate<std::uint32_t,N>([&](auto i){return float_bits_to_uint(a[i]);});}
    template<std::size_t N> constexpr vec<float,N> int_bits_to_float(const vec<std::int32_t,N>& a){return generate<float,N>([&](auto i){return int_bits_to_float(a[i]);});}
    template<std::size_t N> constexpr vec<float,N> uint_bits_to_float(const vec<std::uint32_t,N>& a){return generate<float,N>([&](auto i){return uint_bits_to_float(a[i]);});}
    namespace detail {
        template<unsigned B,bool Signed,std::floating_point T> constexpr std::uint32_t pack_norm_lane(T x){constexpr std::uint32_t m=(1u<<B)-1;constexpr T k=T(Signed?(1u<<(B-1))-1:m);if(std::isnan(x))return 0;auto q=std::round(std::clamp(x,Signed?T(-1):T(0),T(1))*k);return std::uint32_t(std::int32_t(q))&m;}
        template<unsigned B,bool Signed,std::size_t N,std::floating_point T> constexpr std::uint32_t pack_norm(const vec<T,N>& v){static_assert(B*N==32);std::uint32_t r=0;for(std::size_t i=0;i<N;++i)r|=pack_norm_lane<B,Signed>(v[i])<<(i*B);return r;}
        template<unsigned B,bool Signed,std::size_t N> constexpr vec<float,N> unpack_norm(std::uint32_t p){constexpr std::uint32_t m=(1u<<B)-1;return generate<float,N>([&](auto i){std::uint32_t u=(p>>(i*B))&m;if constexpr(Signed){const auto s=bitfield_extract(std::bit_cast<std::int32_t>(u),0,B);return std::max(-1.f,float(s)*(1.f/float((1u<<(B-1))-1)));}else return float(u)*(1.f/float(m));});}
        // Binary16 conversion, round to nearest ties to even, independent of FP rounding mode.
        constexpr std::uint16_t float_to_half_bits(float x){std::uint32_t u=std::bit_cast<std::uint32_t>(x),s=(u>>16)&0x8000u,m=u&0x7fffffu;int e=int((u>>23)&255u);if(e==255)return std::uint16_t(s|0x7c00u|(m?((m>>13)|0x200u):0u));e-=112;if(e>=31)return std::uint16_t(s|0x7c00u);if(e<-10)return std::uint16_t(s);unsigned shift=13;if(e<=0){m|=0x800000u;shift=unsigned(14-e);e=0;}auto q=m>>shift,rem=m&((1u<<shift)-1),half=1u<<(shift-1);q+=(rem>half||(rem==half&&(q&1u)));return std::uint16_t(s|(std::uint32_t(e)<<10)+q);}
        constexpr float half_bits_to_float(std::uint16_t h){std::uint32_t s=std::uint32_t(h&0x8000u)<<16,m=h&0x3ffu;int e=(h>>10)&31;if(e==31)return std::bit_cast<float>(s|0x7f800000u|(m<<13));if(e==0){if(m==0)return std::bit_cast<float>(s);e=1;while((m&0x400u)==0){m<<=1;--e;}m&=0x3ffu;}return std::bit_cast<float>(s|(std::uint32_t(e+112)<<23)|(m<<13));}
    }
    template<std::floating_point T> constexpr std::uint32_t pack_unorm2x16(const vec<T,2>& v){return detail::pack_norm<16,false>(v);}
    template<std::floating_point T> constexpr std::uint32_t pack_snorm2x16(const vec<T,2>& v){return detail::pack_norm<16,true>(v);}
    template<std::floating_point T> constexpr std::uint32_t pack_unorm4x8(const vec<T,4>& v){return pack_rgba8(v);}
    template<std::floating_point T> constexpr std::uint32_t pack_snorm4x8(const vec<T,4>& v){return detail::pack_norm<8,true>(v);}
    constexpr vec2f unpack_unorm2x16(std::uint32_t p){return detail::unpack_norm<16,false,2>(p);}
    constexpr vec2f unpack_snorm2x16(std::uint32_t p){return detail::unpack_norm<16,true,2>(p);}
    constexpr vec4f unpack_unorm4x8(std::uint32_t p){return unpack_rgba8(p);}
    constexpr vec4f unpack_snorm4x8(std::uint32_t p){return detail::unpack_norm<8,true,4>(p);}
    constexpr std::uint16_t pack_half1x16(float x){return detail::float_to_half_bits(x);}
    constexpr float unpack_half1x16(std::uint16_t x){return detail::half_bits_to_float(x);}
    constexpr std::uint32_t pack_half2x16(const vec2f& v){return std::uint32_t(pack_half1x16(v.x))|(std::uint32_t(pack_half1x16(v.y))<<16);}
    constexpr vec2f unpack_half2x16(std::uint32_t p){return {unpack_half1x16(std::uint16_t(p)),unpack_half1x16(std::uint16_t(p>>16))};}
    constexpr std::uint64_t pack_half4x16(const vec4f& v){return std::uint64_t(pack_half2x16({v.x,v.y}))|(std::uint64_t(pack_half2x16({v.z,v.w}))<<32);}
    constexpr vec4f unpack_half4x16(std::uint64_t p){auto a=unpack_half2x16(std::uint32_t(p));auto b=unpack_half2x16(std::uint32_t(p>>32));return {a.x,a.y,b.x,b.y};}
    constexpr double pack_double2x32(const vec<std::uint32_t,2>& p){return std::bit_cast<double>(std::uint64_t(p.x)|(std::uint64_t(p.y)<<32));}
    constexpr vec<std::uint32_t,2> unpack_double2x32(double v){auto p=std::bit_cast<std::uint64_t>(v);return {std::uint32_t(p),std::uint32_t(p>>32)};}
}
namespace te::math::colors {
    template<std::floating_point T> constexpr vec<T,3> rgb_channels(vec<T,4> c){return {c.x,c.y,c.z};}
    template<std::floating_point T> constexpr vec<T,4> with_alpha(vec<T,3> c,T a){return {c,a};}
    template<std::floating_point T> constexpr vec<T,4> with_alpha(vec<T,4> c,T a){return {c.x,c.y,c.z,a};}
    template<std::floating_point T> constexpr T luminance(vec<T,4> c){return luminance(rgb_channels(c));}
    template<std::floating_point T> constexpr vec<T,3> invert(vec<T,3> c){return T(1)-c;}
    template<std::floating_point T> constexpr vec<T,4> invert(vec<T,4> c){return {invert(rgb_channels(c)),c.w};}
    template<std::floating_point T> constexpr vec<T,4> invert_alpha(vec<T,4> c){return {c.x,c.y,c.z,T(1)-c.w};}
    template<std::floating_point T> constexpr vec<T,3> grayscale_average(vec<T,3> c){T g=(c.x+c.y+c.z)/T(3);return {g,g,g};}
    template<std::floating_point T> constexpr vec<T,3> grayscale_lightness(vec<T,3> c){T g=(std::min({c.x,c.y,c.z})+std::max({c.x,c.y,c.z}))*T(.5);return {g,g,g};}
    template<std::floating_point T> constexpr vec<T,3> grayscale_srgb(vec<T,3> c){return linear_to_srgb(grayscale(srgb_to_linear(c)));}
    template<std::floating_point T> constexpr vec<T,3> sepia(vec<T,3> c){return {c.x*T(.393)+c.y*T(.769)+c.z*T(.189),c.x*T(.349)+c.y*T(.686)+c.z*T(.168),c.x*T(.272)+c.y*T(.534)+c.z*T(.131)};}
    template<std::floating_point T> constexpr vec<T,3> adjust_brightness(vec<T,3> c,T amount){return c+amount;}
    template<std::floating_point T> constexpr vec<T,3> adjust_contrast(vec<T,3> c,T factor,T pivot=T(.5)){return (c-pivot)*factor+pivot;}
    template<std::floating_point T> constexpr vec<T,3> adjust_gamma(vec<T,3> c,T exponent){return te::math::pow(c,exponent);}
    template<std::floating_point T> constexpr vec<T,3> adjust_hue(vec<T,3> c,T turns){auto hsv=rgb_to_hsv(c);hsv.x+=turns;return hsv_to_rgb(hsv);}
    template<std::floating_point T> constexpr vec<T,3> rgb_to_ycocg(vec<T,3> c){T co=c.x-c.z;T tmp=c.z+co*T(.5);T cg=c.y-tmp;return {tmp+cg*T(.5),co*T(.5),cg*T(.5)};}
    template<std::floating_point T> constexpr vec<T,3> ycocg_to_rgb(vec<T,3> c){T tmp=c.x-c.z;return {tmp+c.y,c.x+c.z,tmp-c.y};}
    template<std::floating_point T> constexpr vec<T,3> xyz_to_xyy(vec<T,3> c){T s=c.x+c.y+c.z;return s==T(0)?vec<T,3>{0,0,c.y}:vec<T,3>{c.x/s,c.y/s,c.y};}
    template<std::floating_point T> constexpr vec<T,3> xyy_to_xyz(vec<T,3> c){if(c.y==T(0))return {};T k=c.z/c.y;return {c.x*k,c.z,(T(1)-c.x-c.y)*k};}
    template<std::floating_point T> constexpr vec<T,3> lab_to_lch(vec<T,3> c){return oklab_to_oklch(c);}
    template<std::floating_point T> constexpr vec<T,3> lch_to_lab(vec<T,3> c){return oklch_to_oklab(c);}
    template<std::floating_point T> constexpr vec<T,4> rgb_to_cmyk(vec<T,3> c){T v=std::max({c.x,c.y,c.z});if(v==T(0))return {0,0,0,1};return {T(1)-c.x/v,T(1)-c.y/v,T(1)-c.z/v,T(1)-v};}
    template<std::floating_point T> constexpr vec<T,3> cmyk_to_rgb(vec<T,4> c){return (T(1)-rgb_channels(c))*(T(1)-c.w);}
#define TE_MATH_RGBA_UNARY(name) template<std::floating_point T> constexpr vec<T,4> name(vec<T,4> c){return {name(rgb_channels(c)),c.w};}
    TE_MATH_RGBA_UNARY(grayscale) TE_MATH_RGBA_UNARY(grayscale_average) TE_MATH_RGBA_UNARY(grayscale_lightness) TE_MATH_RGBA_UNARY(grayscale_srgb) TE_MATH_RGBA_UNARY(sepia)
    TE_MATH_RGBA_UNARY(rgb_to_hsv) TE_MATH_RGBA_UNARY(hsv_to_rgb) TE_MATH_RGBA_UNARY(rgb_to_hsl) TE_MATH_RGBA_UNARY(hsl_to_rgb)
    TE_MATH_RGBA_UNARY(linear_to_xyz) TE_MATH_RGBA_UNARY(xyz_to_linear) TE_MATH_RGBA_UNARY(linear_to_oklab) TE_MATH_RGBA_UNARY(oklab_to_linear)
    TE_MATH_RGBA_UNARY(oklab_to_oklch) TE_MATH_RGBA_UNARY(oklch_to_oklab) TE_MATH_RGBA_UNARY(xyz_to_lab) TE_MATH_RGBA_UNARY(lab_to_xyz)
    TE_MATH_RGBA_UNARY(lab_to_lch) TE_MATH_RGBA_UNARY(lch_to_lab) TE_MATH_RGBA_UNARY(rgb_to_ycocg) TE_MATH_RGBA_UNARY(ycocg_to_rgb)
    TE_MATH_RGBA_UNARY(reinhard) TE_MATH_RGBA_UNARY(xyz_to_xyy) TE_MATH_RGBA_UNARY(xyy_to_xyz)
#undef TE_MATH_RGBA_UNARY
#define TE_MATH_RGBA_BINARY(name) template<std::floating_point T> constexpr vec<T,4> name(vec<T,4> c,T x){return {name(rgb_channels(c),x),c.w};}
    TE_MATH_RGBA_BINARY(adjust_brightness) TE_MATH_RGBA_BINARY(adjust_gamma) TE_MATH_RGBA_BINARY(adjust_hue) TE_MATH_RGBA_BINARY(adjust_saturation) TE_MATH_RGBA_BINARY(exposure)
#undef TE_MATH_RGBA_BINARY
    template<std::floating_point T> constexpr vec<T,4> adjust_contrast(vec<T,4> c,T factor,T pivot=T(.5)){return {adjust_contrast(rgb_channels(c),factor,pivot),c.w};}
    template<std::floating_point T> constexpr vec<T,3> srgb_to_oklab(vec<T,3> c){return linear_to_oklab(srgb_to_linear(c));}
    template<std::floating_point T> constexpr vec<T,4> srgb_to_oklab(vec<T,4> c){return {srgb_to_oklab(rgb_channels(c)),c.w};}
    template<std::floating_point T> constexpr vec<T,3> oklab_to_srgb(vec<T,3> c){return linear_to_srgb(oklab_to_linear(c));}
    template<std::floating_point T> constexpr vec<T,4> oklab_to_srgb(vec<T,4> c){return {oklab_to_srgb(rgb_channels(c)),c.w};}
    using te::math::mix;
    using te::math::lerp;
    template<std::floating_point T,std::size_t N> requires(N==3||N==4) constexpr vec<T,N> interpolate(const vec<T,N>& a,const vec<T,N>& b,T t){return te::math::lerp(a,b,t);}
    template<std::floating_point T> constexpr vec<T,4> interpolate_premultiplied(vec<T,4> a,vec<T,4> b,T t){return unpremultiply(te::math::lerp(premultiply(a),premultiply(b),t));}
    template<std::floating_point T,std::size_t N> requires(N==3||N==4) constexpr vec<T,N> interpolate_linear_srgb(const vec<T,N>& a,const vec<T,N>& b,T t){return linear_to_srgb(te::math::lerp(srgb_to_linear(a),srgb_to_linear(b),t));}
    template<std::floating_point T> constexpr vec<T,4> interpolate_linear_srgba(vec<T,4> a,vec<T,4> b,T t){return linear_to_srgb(interpolate_premultiplied(srgb_to_linear(a),srgb_to_linear(b),t));}
    template<std::floating_point T,std::size_t N> requires(N==3||N==4) constexpr vec<T,N> interpolate_oklab(const vec<T,N>& a,const vec<T,N>& b,T t){return oklab_to_srgb(te::math::lerp(srgb_to_oklab(a),srgb_to_oklab(b),t));}
    template<std::floating_point T> constexpr T interpolate_hue(T a,T b,T t){T d=te::math::mod(b-a+T(.5),T(1))-T(.5);return te::math::fract(a+d*t);}
    template<std::floating_point T> constexpr vec<T,3> interpolate_hsv(vec<T,3> a,vec<T,3> b,T t){auto x=rgb_to_hsv(a),y=rgb_to_hsv(b);if(x.y==T(0))x.x=y.x;if(y.y==T(0))y.x=x.x;return hsv_to_rgb(vec<T,3>{interpolate_hue(x.x,y.x,t),std::lerp(x.y,y.y,t),std::lerp(x.z,y.z,t)});}
    template<std::floating_point T> constexpr vec<T,4> interpolate_hsv(vec<T,4> a,vec<T,4> b,T t){return {interpolate_hsv(rgb_channels(a),rgb_channels(b),t),std::lerp(a.w,b.w,t)};}
    template<std::floating_point T> constexpr vec<T,3> interpolate_hsl(vec<T,3> a,vec<T,3> b,T t){auto x=rgb_to_hsl(a),y=rgb_to_hsl(b);if(x.y==T(0))x.x=y.x;if(y.y==T(0))y.x=x.x;return hsl_to_rgb(vec<T,3>{interpolate_hue(x.x,y.x,t),std::lerp(x.y,y.y,t),std::lerp(x.z,y.z,t)});}
    template<std::floating_point T> constexpr vec<T,4> interpolate_hsl(vec<T,4> a,vec<T,4> b,T t){return {interpolate_hsl(rgb_channels(a),rgb_channels(b),t),std::lerp(a.w,b.w,t)};}
    enum class blend_mode {normal,multiply,screen,overlay,darken,lighten,color_dodge,color_burn,hard_light,soft_light,difference,exclusion,hue,saturation,color,luminosity};
    namespace detail {
        template<blend_mode M,std::floating_point T> constexpr T blend_lane(T b,T s){
            if constexpr(M==blend_mode::normal)return s;
            else if constexpr(M==blend_mode::multiply)return b*s;
            else if constexpr(M==blend_mode::screen)return b+s-b*s;
            else if constexpr(M==blend_mode::overlay)return b<=T(.5)?T(2)*b*s:T(1)-T(2)*(T(1)-b)*(T(1)-s);
            else if constexpr(M==blend_mode::darken)return std::min(b,s);
            else if constexpr(M==blend_mode::lighten)return std::max(b,s);
            else if constexpr(M==blend_mode::color_dodge)return b==T(0)?T(0):s==T(1)?T(1):std::min(T(1),b/(T(1)-s));
            else if constexpr(M==blend_mode::color_burn)return b==T(1)?T(1):s==T(0)?T(0):T(1)-std::min(T(1),(T(1)-b)/s);
            else if constexpr(M==blend_mode::hard_light)return blend_lane<blend_mode::overlay>(s,b);
            else if constexpr(M==blend_mode::soft_light){if(s<=T(.5))return b-(T(1)-T(2)*s)*b*(T(1)-b);T d=b<=T(.25)?((T(16)*b-T(12))*b+T(4))*b:std::sqrt(b);return b+(T(2)*s-T(1))*(d-b);}
            else if constexpr(M==blend_mode::difference)return std::abs(b-s);
            else if constexpr(M==blend_mode::exclusion)return b+s-T(2)*b*s;
            else {static_assert(M!=M,"nonseparable blend mode");}
        }
        template<std::floating_point T> constexpr T blend_lum(vec<T,3> c){return c.x*T(.3)+c.y*T(.59)+c.z*T(.11);}
        template<std::floating_point T> constexpr T blend_sat(vec<T,3> c){return std::max({c.x,c.y,c.z})-std::min({c.x,c.y,c.z});}
        template<std::floating_point T> constexpr vec<T,3> clip_color(vec<T,3> c){T l=blend_lum(c),n=std::min({c.x,c.y,c.z}),x=std::max({c.x,c.y,c.z});if(n<T(0))c=vec<T,3>(l)+(c-l)*(l/(l-n));if(x>T(1))c=vec<T,3>(l)+(c-l)*((T(1)-l)/(x-l));return c;}
        template<std::floating_point T> constexpr vec<T,3> set_lum(vec<T,3> c,T l){return clip_color(c+(l-blend_lum(c)));}
        template<std::floating_point T> constexpr vec<T,3> set_sat(vec<T,3> c,T s){std::size_t lo=0,mid=1,hi=2;if(c[lo]>c[mid])std::swap(lo,mid);if(c[mid]>c[hi])std::swap(mid,hi);if(c[lo]>c[mid])std::swap(lo,mid);vec<T,3> r{};if(c[hi]>c[lo]){r[mid]=(c[mid]-c[lo])*s/(c[hi]-c[lo]);r[hi]=s;}return r;}
    }
    template<blend_mode M,std::floating_point T> TE_MATH_HOT_INLINE constexpr vec<T,3> blend(vec<T,3> backdrop,vec<T,3> source){
        if constexpr(M==blend_mode::hue)return detail::set_lum(detail::set_sat(source,detail::blend_sat(backdrop)),detail::blend_lum(backdrop));
        else if constexpr(M==blend_mode::saturation)return detail::set_lum(detail::set_sat(backdrop,detail::blend_sat(source)),detail::blend_lum(backdrop));
        else if constexpr(M==blend_mode::color)return detail::set_lum(source,detail::blend_lum(backdrop));
        else if constexpr(M==blend_mode::luminosity)return detail::set_lum(backdrop,detail::blend_lum(source));
        else return {detail::blend_lane<M>(backdrop.x,source.x),detail::blend_lane<M>(backdrop.y,source.y),detail::blend_lane<M>(backdrop.z,source.z)};
    }
    template<blend_mode M,std::floating_point T> TE_MATH_HOT_INLINE constexpr vec<T,4> blend(vec<T,4> backdrop,vec<T,4> source){
        if constexpr(M==blend_mode::normal)return over(source,backdrop);
        else {const T ab=backdrop.w,as=source.w;const auto cb=rgb_channels(backdrop),cs=rgb_channels(source);T ao=as+ab*(T(1)-as);if(ao==T(0))return {};auto rgb=(cs*(as*(T(1)-ab))+blend<M>(cb,cs)*(as*ab)+cb*(ab*(T(1)-as)))/ao;return {rgb,ao};}
    }
    template<std::floating_point T,std::size_t N> requires(N==3||N==4) constexpr vec<T,N> blend(vec<T,N> backdrop,vec<T,N> source,blend_mode mode=blend_mode::normal){
        switch(mode){
#define TE_MATH_BLEND_CASE(m) case blend_mode::m:return blend<blend_mode::m>(backdrop,source);
        TE_MATH_BLEND_CASE(normal) TE_MATH_BLEND_CASE(multiply) TE_MATH_BLEND_CASE(screen) TE_MATH_BLEND_CASE(overlay) TE_MATH_BLEND_CASE(darken) TE_MATH_BLEND_CASE(lighten) TE_MATH_BLEND_CASE(color_dodge) TE_MATH_BLEND_CASE(color_burn) TE_MATH_BLEND_CASE(hard_light) TE_MATH_BLEND_CASE(soft_light) TE_MATH_BLEND_CASE(difference) TE_MATH_BLEND_CASE(exclusion) TE_MATH_BLEND_CASE(hue) TE_MATH_BLEND_CASE(saturation) TE_MATH_BLEND_CASE(color) TE_MATH_BLEND_CASE(luminosity)
#undef TE_MATH_BLEND_CASE
        } return blend<blend_mode::normal>(backdrop,source);
    }
#define TE_MATH_BLEND_NAME(m) template<std::floating_point T,std::size_t N> requires(N==3||N==4) TE_MATH_HOT_INLINE constexpr vec<T,N> blend_##m(vec<T,N> b,vec<T,N> s){return blend<blend_mode::m>(b,s);}
    TE_MATH_BLEND_NAME(normal) TE_MATH_BLEND_NAME(multiply) TE_MATH_BLEND_NAME(screen) TE_MATH_BLEND_NAME(overlay) TE_MATH_BLEND_NAME(darken) TE_MATH_BLEND_NAME(lighten) TE_MATH_BLEND_NAME(color_dodge) TE_MATH_BLEND_NAME(color_burn) TE_MATH_BLEND_NAME(hard_light) TE_MATH_BLEND_NAME(soft_light) TE_MATH_BLEND_NAME(difference) TE_MATH_BLEND_NAME(exclusion) TE_MATH_BLEND_NAME(hue) TE_MATH_BLEND_NAME(saturation) TE_MATH_BLEND_NAME(color) TE_MATH_BLEND_NAME(luminosity)
#undef TE_MATH_BLEND_NAME
    enum class composite_mode {clear,source,destination,source_over,destination_over,source_in,destination_in,source_out,destination_out,source_atop,destination_atop,xor_,plus};
    template<composite_mode M,std::floating_point T> constexpr vec<T,4> composite_premultiplied(vec<T,4> source,vec<T,4> destination){
        T as=source.w,ad=destination.w;
        if constexpr(M==composite_mode::clear)return {};
        else if constexpr(M==composite_mode::source)return source;
        else if constexpr(M==composite_mode::destination)return destination;
        else if constexpr(M==composite_mode::source_over)return over_premultiplied(source,destination);
        else if constexpr(M==composite_mode::destination_over)return over_premultiplied(destination,source);
        else if constexpr(M==composite_mode::source_in)return source*ad;
        else if constexpr(M==composite_mode::destination_in)return destination*as;
        else if constexpr(M==composite_mode::source_out)return source*(T(1)-ad);
        else if constexpr(M==composite_mode::destination_out)return destination*(T(1)-as);
        else if constexpr(M==composite_mode::source_atop)return source*ad+destination*(T(1)-as);
        else if constexpr(M==composite_mode::destination_atop)return source*(T(1)-ad)+destination*as;
        else if constexpr(M==composite_mode::xor_)return source*(T(1)-ad)+destination*(T(1)-as);
        else return te::math::saturate(source+destination);
    }
    template<composite_mode M,std::floating_point T> constexpr vec<T,4> composite(vec<T,4> source,vec<T,4> destination){return unpremultiply(composite_premultiplied<M>(premultiply(source),premultiply(destination)));}
}
namespace te::math {
    using colors::rgb_channels;using colors::with_alpha;using colors::invert;using colors::invert_alpha;
    using colors::luminance;using colors::grayscale;using colors::grayscale_average;using colors::grayscale_lightness;using colors::grayscale_srgb;using colors::sepia;
    using colors::adjust_brightness;using colors::adjust_contrast;using colors::adjust_gamma;using colors::adjust_hue;using colors::adjust_saturation;using colors::exposure;
    using colors::rgb_to_hsv;using colors::hsv_to_rgb;using colors::rgb_to_hsl;using colors::hsl_to_rgb;
    using colors::linear_to_xyz;using colors::xyz_to_linear;using colors::linear_to_oklab;using colors::oklab_to_linear;using colors::oklab_to_oklch;using colors::oklch_to_oklab;
    using colors::xyz_to_lab;using colors::lab_to_xyz;using colors::lab_to_lch;using colors::lch_to_lab;using colors::rgb_to_ycocg;using colors::ycocg_to_rgb;using colors::xyz_to_xyy;using colors::xyy_to_xyz;
    using colors::rgb_to_cmyk;using colors::cmyk_to_rgb;using colors::srgb_to_oklab;using colors::oklab_to_srgb;using colors::reinhard;
    using colors::interpolate;using colors::interpolate_premultiplied;using colors::interpolate_linear_srgb;using colors::interpolate_linear_srgba;using colors::interpolate_oklab;using colors::interpolate_hue;using colors::interpolate_hsv;using colors::interpolate_hsl;
    using colors::blend_mode;using colors::blend;using colors::blend_normal;using colors::blend_multiply;using colors::blend_screen;using colors::blend_overlay;using colors::blend_darken;using colors::blend_lighten;using colors::blend_color_dodge;using colors::blend_color_burn;using colors::blend_hard_light;using colors::blend_soft_light;using colors::blend_difference;using colors::blend_exclusion;using colors::blend_hue;using colors::blend_saturation;using colors::blend_color;using colors::blend_luminosity;
    using colors::composite_mode;using colors::composite;using colors::composite_premultiplied;
}

namespace te::math {
    template<unsigned... B,std::floating_point T> requires(sizeof...(B)>=2 && ((B>0&&B<=16)&&...) && ((B+...)<=64))
    constexpr std::uint64_t pack_unorm_bits(const vec<T,sizeof...(B)>& v){constexpr std::array<unsigned,sizeof...(B)> widths{B...};std::uint64_t out=0;unsigned offset=0;for(std::size_t i=0;i<widths.size();++i){auto n=widths[i];auto m=(1u<<n)-1;T x=v[i];auto q=std::isnan(x)?0u:std::uint32_t(std::round(std::clamp(x,T(0),T(1))*T(m)));out|=std::uint64_t(q)<<offset;offset+=n;}return out;}
    template<unsigned... B> requires(sizeof...(B)>=2 && ((B>0&&B<=16)&&...) && ((B+...)<=64))
    constexpr vec<float,sizeof...(B)> unpack_unorm_bits(std::uint64_t p){constexpr std::array<unsigned,sizeof...(B)> widths{B...};vec<float,sizeof...(B)> out{};unsigned offset=0;for(std::size_t i=0;i<widths.size();++i){auto m=(1u<<widths[i])-1;out[i]=float((p>>offset)&m)*(1.f/float(m));offset+=widths[i];}return out;}
    template<unsigned... B,std::floating_point T> requires(sizeof...(B)>=2 && ((B>=2&&B<=16)&&...) && ((B+...)<=64))
    constexpr std::uint64_t pack_snorm_bits(const vec<T,sizeof...(B)>& v){constexpr std::array<unsigned,sizeof...(B)> widths{B...};std::uint64_t out=0;unsigned offset=0;for(std::size_t i=0;i<widths.size();++i){auto n=widths[i];auto m=(1u<<n)-1,k=(1u<<(n-1))-1;T x=v[i];auto q=std::isnan(x)?0:std::int32_t(std::round(std::clamp(x,T(-1),T(1))*T(k)));out|=std::uint64_t(std::uint32_t(q)&m)<<offset;offset+=n;}return out;}
    template<unsigned... B> requires(sizeof...(B)>=2 && ((B>=2&&B<=16)&&...) && ((B+...)<=64))
    constexpr vec<float,sizeof...(B)> unpack_snorm_bits(std::uint64_t p){constexpr std::array<unsigned,sizeof...(B)> widths{B...};vec<float,sizeof...(B)> out{};unsigned offset=0;for(std::size_t i=0;i<widths.size();++i){auto n=widths[i];auto m=(1u<<n)-1,k=(1u<<(n-1))-1;auto q=bitfield_extract(std::bit_cast<std::int32_t>(std::uint32_t((p>>offset)&m)),0,n);out[i]=std::max(-1.f,float(q)*(1.f/float(k)));offset+=n;}return out;}
    template<std::floating_point T> constexpr std::uint8_t pack_unorm1x8(T x){return std::uint8_t(detail::pack_norm_lane<8,false>(x));}
    template<std::floating_point T> constexpr std::uint16_t pack_unorm1x16(T x){return std::uint16_t(detail::pack_norm_lane<16,false>(x));}
    template<std::floating_point T> constexpr std::uint8_t pack_snorm1x8(T x){return std::uint8_t(detail::pack_norm_lane<8,true>(x));}
    template<std::floating_point T> constexpr std::uint16_t pack_snorm1x16(T x){return std::uint16_t(detail::pack_norm_lane<16,true>(x));}
    constexpr float unpack_unorm1x8(std::uint8_t x){return float(x)*(1.f/255.f);}
    constexpr float unpack_unorm1x16(std::uint16_t x){return float(x)*(1.f/65535.f);}
    constexpr float unpack_snorm1x8(std::uint8_t x){return std::max(-1.f,float(std::bit_cast<std::int8_t>(x))*(1.f/127.f));}
    constexpr float unpack_snorm1x16(std::uint16_t x){return std::max(-1.f,float(std::bit_cast<std::int16_t>(x))*(1.f/32767.f));}
#define TE_MATH_NORM_FORMAT(name,ret,N,kind,...) \
    template<std::floating_point T> constexpr ret pack_##name(const vec<T,N>& v){return ret(pack_##kind##_bits<__VA_ARGS__>(v));}\
    constexpr vec<float,N> unpack_##name(ret p){return unpack_##kind##_bits<__VA_ARGS__>(p);}
    TE_MATH_NORM_FORMAT(unorm2x8,std::uint16_t,2,unorm,8,8)
    TE_MATH_NORM_FORMAT(snorm2x8,std::uint16_t,2,snorm,8,8)
    TE_MATH_NORM_FORMAT(unorm4x16,std::uint64_t,4,unorm,16,16,16,16)
    TE_MATH_NORM_FORMAT(snorm4x16,std::uint64_t,4,snorm,16,16,16,16)
    TE_MATH_NORM_FORMAT(unorm3x10_1x2,std::uint32_t,4,unorm,10,10,10,2)
    TE_MATH_NORM_FORMAT(snorm3x10_1x2,std::uint32_t,4,snorm,10,10,10,2)
    TE_MATH_NORM_FORMAT(unorm2x4,std::uint8_t,2,unorm,4,4)
    TE_MATH_NORM_FORMAT(unorm4x4,std::uint16_t,4,unorm,4,4,4,4)
    TE_MATH_NORM_FORMAT(unorm1x5_1x6_1x5,std::uint16_t,3,unorm,5,6,5)
    TE_MATH_NORM_FORMAT(unorm3x5_1x1,std::uint16_t,4,unorm,5,5,5,1)
    TE_MATH_NORM_FORMAT(unorm2x3_1x2,std::uint8_t,3,unorm,3,3,2)
#undef TE_MATH_NORM_FORMAT
    template<std::integral Out,std::integral T,std::size_t N> requires(scalar<Out>&&scalar<T>&&sizeof(Out)==sizeof(T)*N) constexpr Out pack_integer(const vec<T,N>& v){using U=std::make_unsigned_t<Out>;using L=std::make_unsigned_t<T>;U p=0;for(std::size_t i=0;i<N;++i)p|=U(U(L(v[i]))<<(sizeof(T)*8*i));return std::bit_cast<Out>(p);}
    template<std::integral T,std::size_t N,std::integral In> requires(scalar<T>&&scalar<In>&&sizeof(In)==sizeof(T)*N) constexpr vec<T,N> unpack_integer(In p){using U=std::make_unsigned_t<In>;using L=std::make_unsigned_t<T>;return generate<T,N>([&](auto i){return std::bit_cast<T>(L(U(p)>>(sizeof(T)*8*i)));});}
#define TE_MATH_INT_FORMAT(name,ret,T,N) constexpr ret pack_##name(const vec<T,N>& v){return pack_integer<ret>(v);}\
    constexpr vec<T,N> unpack_##name(ret p){return unpack_integer<T,N>(p);}
    TE_MATH_INT_FORMAT(int2x8,std::int16_t,std::int8_t,2) TE_MATH_INT_FORMAT(uint2x8,std::uint16_t,std::uint8_t,2)
    TE_MATH_INT_FORMAT(int4x8,std::int32_t,std::int8_t,4) TE_MATH_INT_FORMAT(uint4x8,std::uint32_t,std::uint8_t,4)
    TE_MATH_INT_FORMAT(int2x16,std::int32_t,std::int16_t,2) TE_MATH_INT_FORMAT(uint2x16,std::uint32_t,std::uint16_t,2)
    TE_MATH_INT_FORMAT(int4x16,std::int64_t,std::int16_t,4) TE_MATH_INT_FORMAT(uint4x16,std::uint64_t,std::uint16_t,4)
    TE_MATH_INT_FORMAT(int2x32,std::int64_t,std::int32_t,2) TE_MATH_INT_FORMAT(uint2x32,std::uint64_t,std::uint32_t,2)
#undef TE_MATH_INT_FORMAT
    constexpr std::uint32_t pack_u3x10_1x2(vec4ui v){return (v.x&1023u)|((v.y&1023u)<<10)|((v.z&1023u)<<20)|((v.w&3u)<<30);}
    constexpr vec4ui unpack_u3x10_1x2(std::uint32_t p){return {p&1023u,(p>>10)&1023u,(p>>20)&1023u,p>>30};}
    constexpr std::uint32_t pack_i3x10_1x2(vec4i v){return pack_u3x10_1x2(v.template cast<std::uint32_t>());}
    constexpr vec4i unpack_i3x10_1x2(std::uint32_t p){auto i=std::bit_cast<std::int32_t>(p);return {bitfield_extract(i,0,10),bitfield_extract(i,10,10),bitfield_extract(i,20,10),bitfield_extract(i,30,2)};}
    template<std::size_t N> constexpr vec<std::uint16_t,N> pack_half(const vec<float,N>& a){return generate<std::uint16_t,N>([&](auto i){return pack_half1x16(a[i]);});}
    template<std::size_t N> constexpr vec<float,N> unpack_half(const vec<std::uint16_t,N>& a){return generate<float,N>([&](auto i){return unpack_half1x16(a[i]);});}
    template<std::unsigned_integral U,std::floating_point T,std::size_t N> requires scalar<U> constexpr vec<U,N> pack_unorm(const vec<T,N>& a){return generate<U,N>([&](auto i){if constexpr(sizeof(U)<=2)return U(detail::pack_norm_lane<sizeof(U)*8,false>(a[i]));else {if(std::isnan(a[i])||a[i]<=T(0))return U(0);if(a[i]>=T(1))return std::numeric_limits<U>::max();long double k=static_cast<long double>(std::numeric_limits<U>::max());auto q=std::round(static_cast<long double>(a[i])*k);return q>=k?std::numeric_limits<U>::max():U(q);}});}
    template<std::signed_integral I,std::floating_point T,std::size_t N> constexpr vec<I,N> pack_snorm(const vec<T,N>& a){return generate<I,N>([&](auto i){if constexpr(sizeof(I)<=2)return std::bit_cast<I>(std::make_unsigned_t<I>(detail::pack_norm_lane<sizeof(I)*8,true>(a[i])));else {if(std::isnan(a[i]))return I(0);if(a[i]>=T(1))return std::numeric_limits<I>::max();if(a[i]<=T(-1))return I(-std::numeric_limits<I>::max());long double k=static_cast<long double>(std::numeric_limits<I>::max());auto q=std::round(static_cast<long double>(a[i])*k);return q>=k?std::numeric_limits<I>::max():q<=-k?I(-std::numeric_limits<I>::max()):I(q);}});}
    template<std::floating_point T=float,std::unsigned_integral U,std::size_t N> requires scalar<U> constexpr vec<T,N> unpack_unorm(const vec<U,N>& a){return generate<T,N>([&](auto i){return T(a[i])*(T(1)/T(std::numeric_limits<U>::max()));});}
    template<std::floating_point T=float,std::signed_integral I,std::size_t N> constexpr vec<T,N> unpack_snorm(const vec<I,N>& a){return generate<T,N>([&](auto i){return std::max(T(-1),T(a[i])*(T(1)/T(std::numeric_limits<I>::max())));});}
    namespace detail {
        template<unsigned M> constexpr std::uint32_t pack_ufloat(float x){auto u=std::bit_cast<std::uint32_t>(x);auto m=u&0x7fffffu;int e=int((u>>23)&255u);if(e==255&&m)return (31u<<M)|(1u<<(M-1));if(u>>31)return 0;if(e==255)return 31u<<M;e-=112;if(e>=31)return 31u<<M;if(e<-int(M))return 0;unsigned shift=23-M;if(e<=0){m|=0x800000u;shift+=unsigned(1-e);e=0;}auto q=m>>shift,rem=m&((1u<<shift)-1),h=1u<<(shift-1);q+=(rem>h||(rem==h&&(q&1u)));return (std::uint32_t(e)<<M)+q;}
        template<unsigned M> constexpr float unpack_ufloat(std::uint32_t u){auto m=u&((1u<<M)-1);int e=int(u>>M);if(e==31)return std::bit_cast<float>(0x7f800000u|(m<<(23-M)));if(e==0){if(!m)return 0;e=1;while((m&(1u<<M))==0){m<<=1;--e;}m&=(1u<<M)-1;}return std::bit_cast<float>((std::uint32_t(e+112)<<23)|(m<<(23-M)));}
    }
    constexpr std::uint32_t pack_f2x11_1x10(vec3f v){return detail::pack_ufloat<6>(v.x)|(detail::pack_ufloat<6>(v.y)<<11)|(detail::pack_ufloat<5>(v.z)<<22);}
    constexpr vec3f unpack_f2x11_1x10(std::uint32_t p){return {detail::unpack_ufloat<6>(p&2047u),detail::unpack_ufloat<6>((p>>11)&2047u),detail::unpack_ufloat<5>(p>>22)};}
    constexpr std::uint32_t pack_f3x9_e1x5(vec3f v){v=generate<float,3>([&](auto i){return std::isnan(v[i])?0.f:std::clamp(v[i],0.f,65408.f);});float m=comp_max(v);if(m==0)return 0;int e=0;std::frexp(m,&e);e=std::clamp(e+15,0,31);float scale=std::ldexp(1.f,24-e);if(std::round(m*scale)>=512.f&&e<31){++e;scale*=.5f;}auto q=[&](float x){return std::uint32_t(std::round(x*scale));};return q(v.x)|(q(v.y)<<9)|(q(v.z)<<18)|(std::uint32_t(e)<<27);}
    constexpr vec3f unpack_f3x9_e1x5(std::uint32_t p){return vec3f{float(p&511u),float((p>>9)&511u),float((p>>18)&511u)}*std::ldexp(1.f,int(p>>27)-24);}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> mod(const vec<T,N>& a,std::type_identity_t<T> b){return generate<T,N>([&](auto i){return te::math::mod(a[i],b);});}
    template<std::floating_point T,std::size_t N> constexpr mask<N> isfinite(const vec<T,N>& a){mask<N> r{};for(std::size_t i=0;i<N;++i)r[i]=std::isfinite(a[i]);return r;}
    template<std::floating_point T> constexpr bool isfinite(T x){return std::isfinite(x);}
    template<std::floating_point T> constexpr bool isdenormal(T x){return std::fpclassify(x)==FP_SUBNORMAL;}
    template<std::floating_point T,std::size_t N> constexpr mask<N> isdenormal(const vec<T,N>& a){mask<N> r{};for(std::size_t i=0;i<N;++i)r[i]=isdenormal(a[i]);return r;}
    template<class V> constexpr V pow2(V x){return x*x;}
    template<class V> constexpr V pow3(V x){return x*x*x;}
    template<class V> constexpr V pow4(V x){auto y=x*x;return y*y;}
    template<std::floating_point T> constexpr T fmin(T a,T b){return std::fmin(a,b);}
    template<std::floating_point T> constexpr T fmax(T a,T b){return std::fmax(a,b);}
    template<std::floating_point T> constexpr T fmod(T a,T b){return std::fmod(a,b);}
    template<std::floating_point T> constexpr T fclamp(T a,T l,T h){return std::fmin(std::fmax(a,l),h);}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> fmin(const vec<T,N>& a,const vec<T,N>& b){return generate<T,N>([&](auto i){return std::fmin(a[i],b[i]);});}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> fmax(const vec<T,N>& a,const vec<T,N>& b){return generate<T,N>([&](auto i){return std::fmax(a[i],b[i]);});}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> fmod(const vec<T,N>& a,const vec<T,N>& b){return generate<T,N>([&](auto i){return std::fmod(a[i],b[i]);});}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> fclamp(const vec<T,N>& a,const vec<T,N>& l,const vec<T,N>& h){return fmin(fmax(a,l),h);}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T min(T a,T b,T c){return std::min(std::min(a,b),c);}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T max(T a,T b,T c){return std::max(std::max(a,b),c);}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T min(T a,T b,T c,T d){return std::min(std::min(a,b),std::min(c,d));}
    template<scalar T> TE_MATH_HOT_INLINE constexpr T max(T a,T b,T c,T d){return std::max(std::max(a,b),std::max(c,d));}
    template<scalar T,std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T,N> min(const vec<T,N>& a,const vec<T,N>& b,const vec<T,N>& c){return min(min(a,b),c);}
    template<scalar T,std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T,N> max(const vec<T,N>& a,const vec<T,N>& b,const vec<T,N>& c){return max(max(a,b),c);}
    template<scalar T,std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T,N> min(const vec<T,N>& a,const vec<T,N>& b,const vec<T,N>& c,const vec<T,N>& d){return min(min(a,b),min(c,d));}
    template<scalar T,std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T,N> max(const vec<T,N>& a,const vec<T,N>& b,const vec<T,N>& c,const vec<T,N>& d){return max(max(a,b),max(c,d));}
    template<std::floating_point T> TE_MATH_HOT_INLINE constexpr T log(T x,T base){return std::log(x)/std::log(base);}
    template<std::floating_point T,std::size_t N> TE_MATH_HOT_INLINE constexpr vec<T,N> log(const vec<T,N>& x,T base){return generate<T,N>([&](auto i){return log(x[i],base);});}
    template<std::floating_point T> constexpr T wrap_angle(T a){return mod(a,TAU<T>);}
    template<std::floating_point T> constexpr T mirror_clamp(T a){return std::min(std::abs(a),T(1));}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> mirror_clamp(const vec<T,N>& a){return min(abs(a),T(1));}
    template<std::floating_point T> constexpr T next_float(T x){return std::nextafter(x,std::numeric_limits<T>::infinity());}
    template<std::floating_point T> constexpr T prev_float(T x){return std::nextafter(x,-std::numeric_limits<T>::infinity());}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> next_float(const vec<T,N>& a){return generate<T,N>([&](auto i){return next_float(a[i]);});}
    template<std::floating_point T,std::size_t N> constexpr vec<T,N> prev_float(const vec<T,N>& a){return generate<T,N>([&](auto i){return prev_float(a[i]);});}
    template<std::floating_point T> constexpr T cot(T x){return T(1)/std::tan(x);}
    template<std::floating_point T> constexpr T sec(T x){return T(1)/std::cos(x);}
    template<std::floating_point T> constexpr T csc(T x){return T(1)/std::sin(x);}
    template<std::floating_point T> constexpr T acot(T x){return std::atan2(T(1),x);}
    template<std::floating_point T> constexpr T asec(T x){return std::acos(T(1)/x);}
    template<std::floating_point T> constexpr T acsc(T x){return std::asin(T(1)/x);}
    template<std::floating_point T> constexpr T coth(T x){return T(1)/std::tanh(x);}
    template<std::floating_point T> constexpr T sech(T x){return T(1)/std::cosh(x);}
    template<std::floating_point T> constexpr T csch(T x){return T(1)/std::sinh(x);}
    template<std::floating_point T> constexpr T acoth(T x){return std::atanh(T(1)/x);}
    template<std::floating_point T> constexpr T asech(T x){return std::acosh(T(1)/x);}
    template<std::floating_point T> constexpr T acsch(T x){return std::asinh(T(1)/x);}
#define TE_MATH_RECIP_VEC(fn) template<std::floating_point T,std::size_t N> constexpr vec<T,N> fn(const vec<T,N>& x){return generate<T,N>([&](auto i){return fn(x[i]);});}
    TE_MATH_RECIP_VEC(cot) TE_MATH_RECIP_VEC(sec) TE_MATH_RECIP_VEC(csc) TE_MATH_RECIP_VEC(acot) TE_MATH_RECIP_VEC(asec) TE_MATH_RECIP_VEC(acsc)
    TE_MATH_RECIP_VEC(coth) TE_MATH_RECIP_VEC(sech) TE_MATH_RECIP_VEC(csch) TE_MATH_RECIP_VEC(acoth) TE_MATH_RECIP_VEC(asech) TE_MATH_RECIP_VEC(acsch)
#undef TE_MATH_RECIP_VEC
    template<unsigned Power,std::floating_point T> constexpr T polynomial_ease_in(T t){static_assert(Power>0);T r=t;for(unsigned i=1;i<Power;++i)r*=t;return r;}
    template<unsigned Power,std::floating_point T> constexpr T polynomial_ease_out(T t){return T(1)-polynomial_ease_in<Power>(T(1)-t);}
    template<unsigned Power,std::floating_point T> constexpr T polynomial_ease_in_out(T t){return t<T(.5)?polynomial_ease_in<Power>(T(2)*t)*T(.5):T(1)-polynomial_ease_in<Power>(T(2)*(T(1)-t))*T(.5);}
#define TE_MATH_EASE(name,p) template<std::floating_point T> constexpr T name##_ease_in(T x){return polynomial_ease_in<p>(x);} template<std::floating_point T> constexpr T name##_ease_out(T x){return polynomial_ease_out<p>(x);} template<std::floating_point T> constexpr T name##_ease_in_out(T x){return polynomial_ease_in_out<p>(x);}
    TE_MATH_EASE(quadratic,2) TE_MATH_EASE(cubic,3) TE_MATH_EASE(quartic,4) TE_MATH_EASE(quintic,5)
#undef TE_MATH_EASE
    template<std::floating_point T> constexpr T sine_ease_in(T x){return T(1)-std::cos(x*HALF_PI<T>);}
    template<std::floating_point T> constexpr T sine_ease_out(T x){return std::sin(x*HALF_PI<T>);}
    template<std::floating_point T> constexpr T sine_ease_in_out(T x){return (T(1)-std::cos(x*PI<T>))*T(.5);}
    template<std::floating_point T> constexpr T circular_ease_in(T x){return T(1)-std::sqrt(T(1)-x*x);}
    template<std::floating_point T> constexpr T circular_ease_out(T x){T y=x-T(1);return std::sqrt(T(1)-y*y);}
    template<std::floating_point T> constexpr T circular_ease_in_out(T x){return x<T(.5)?circular_ease_in(T(2)*x)*T(.5):T(.5)+circular_ease_out(T(2)*x-T(1))*T(.5);}
    template<std::floating_point T> constexpr T exponential_ease_in(T x){return x==T(0)?T(0):std::exp2(T(10)*(x-T(1)));}
    template<std::floating_point T> constexpr T exponential_ease_out(T x){return x==T(1)?T(1):T(1)-std::exp2(-T(10)*x);}
    template<std::floating_point T> constexpr T exponential_ease_in_out(T x){return x<T(.5)?exponential_ease_in(T(2)*x)*T(.5):T(.5)+exponential_ease_out(T(2)*x-T(1))*T(.5);}
    template<std::floating_point T> constexpr T back_ease_in(T x,T overshoot=T(1.70158)){return x*x*((overshoot+T(1))*x-overshoot);}
    template<std::floating_point T> constexpr T back_ease_out(T x,T overshoot=T(1.70158)){return T(1)-back_ease_in(T(1)-x,overshoot);}
    template<std::floating_point T> constexpr T back_ease_in_out(T x,T overshoot=T(1.70158)){overshoot*=T(1.525);return x<T(.5)?back_ease_in(T(2)*x,overshoot)*T(.5):T(.5)+back_ease_out(T(2)*x-T(1),overshoot)*T(.5);}
    template<std::floating_point T> constexpr T bounce_ease_out(T x){constexpr T n=T(7.5625),d=T(2.75);if(x<T(1)/d)return n*x*x;if(x<T(2)/d){x-=T(1.5)/d;return n*x*x+T(.75);}if(x<T(2.5)/d){x-=T(2.25)/d;return n*x*x+T(.9375);}x-=T(2.625)/d;return n*x*x+T(.984375);}
    template<std::floating_point T> constexpr T bounce_ease_in(T x){return T(1)-bounce_ease_out(T(1)-x);}
    template<std::floating_point T> constexpr T bounce_ease_in_out(T x){return x<T(.5)?bounce_ease_in(T(2)*x)*T(.5):T(.5)+bounce_ease_out(T(2)*x-T(1))*T(.5);}
    template<std::floating_point T> constexpr T elastic_ease_in(T x){if(x==T(0)||x==T(1))return x;return std::sin(T(13)*HALF_PI<T>*x)*std::exp2(T(10)*(x-T(1)));}
    template<std::floating_point T> constexpr T elastic_ease_out(T x){if(x==T(0)||x==T(1))return x;return T(1)-elastic_ease_in(T(1)-x);}
    template<std::floating_point T> constexpr T elastic_ease_in_out(T x){return x<T(.5)?elastic_ease_in(T(2)*x)*T(.5):T(.5)+elastic_ease_out(T(2)*x-T(1))*T(.5);}
    enum class rotation_axis {x,y,z};
    template<rotation_axis A,std::floating_point T> constexpr mat<T,3> euler_axis_matrix(T a){T c=std::cos(a),s=std::sin(a);if constexpr(A==rotation_axis::x)return {1,0,0,0,c,s,0,-s,c};else if constexpr(A==rotation_axis::y)return {c,0,-s,0,1,0,s,0,c};else return {c,s,0,-s,c,0,0,0,1};}
    template<rotation_axis... A,std::floating_point T> requires(sizeof...(A)>=1) constexpr mat<T,4> euler_matrix(const std::array<T,sizeof...(A)>& angles){std::size_t i=0;mat<T,3> m(T(1));((m=m*euler_axis_matrix<A>(angles[i++])),...);return m.template cast<T,4,4>();}
    template<std::floating_point T> constexpr mat<T,4> euler_angle_x(T a){return euler_axis_matrix<rotation_axis::x>(a).template cast<T,4,4>();}
    template<std::floating_point T> constexpr mat<T,4> euler_angle_y(T a){return euler_axis_matrix<rotation_axis::y>(a).template cast<T,4,4>();}
    template<std::floating_point T> constexpr mat<T,4> euler_angle_z(T a){return euler_axis_matrix<rotation_axis::z>(a).template cast<T,4,4>();}
#define TE_MATH_EULER2(name,a,b) template<std::floating_point T> constexpr mat<T,4> euler_angle_##name(T x,T y){return (euler_axis_matrix<rotation_axis::a>(x)*euler_axis_matrix<rotation_axis::b>(y)).template cast<T,4,4>();}
    TE_MATH_EULER2(xy,x,y) TE_MATH_EULER2(xz,x,z) TE_MATH_EULER2(yx,y,x) TE_MATH_EULER2(yz,y,z) TE_MATH_EULER2(zx,z,x) TE_MATH_EULER2(zy,z,y)
#undef TE_MATH_EULER2
#define TE_MATH_EULER3(name,a,b,c) template<std::floating_point T> constexpr mat<T,4> euler_angle_##name(T x,T y,T z){return (euler_axis_matrix<rotation_axis::a>(x)*euler_axis_matrix<rotation_axis::b>(y)*euler_axis_matrix<rotation_axis::c>(z)).template cast<T,4,4>();}
    TE_MATH_EULER3(xyz,x,y,z) TE_MATH_EULER3(xzy,x,z,y) TE_MATH_EULER3(yxz,y,x,z) TE_MATH_EULER3(yzx,y,z,x) TE_MATH_EULER3(zxy,z,x,y) TE_MATH_EULER3(zyx,z,y,x)
    TE_MATH_EULER3(xyx,x,y,x) TE_MATH_EULER3(xzx,x,z,x) TE_MATH_EULER3(yxy,y,x,y) TE_MATH_EULER3(yzy,y,z,y) TE_MATH_EULER3(zxz,z,x,z) TE_MATH_EULER3(zyz,z,y,z)
#undef TE_MATH_EULER3
    template<std::floating_point T> constexpr mat<T,4> yaw_pitch_roll(T y,T p,T r){return euler_angle_yxz(y,p,r);}
    template<std::floating_point T> constexpr T pitch(quat_t<T> q){T y=T(2)*(q.y*q.z+q.w*q.x),x=q.w*q.w-q.x*q.x-q.y*q.y+q.z*q.z;if(std::abs(x)<=EPSILON<T>&&std::abs(y)<=EPSILON<T>)return T(2)*std::atan2(q.x,q.w);return std::atan2(y,x);}
    template<std::floating_point T> constexpr T yaw(quat_t<T> q){return std::asin(std::clamp(T(2)*(q.w*q.y-q.x*q.z),T(-1),T(1)));}
    template<std::floating_point T> constexpr T roll(quat_t<T> q){T y=T(2)*(q.x*q.y+q.w*q.z),x=q.w*q.w+q.x*q.x-q.y*q.y-q.z*q.z;if(std::abs(x)<=EPSILON<T>&&std::abs(y)<=EPSILON<T>)return T(0);return std::atan2(y,x);}
    template<std::floating_point T> constexpr vec<T,3> euler_angles(quat_t<T> q){return {pitch(q),yaw(q),roll(q)};}
    template<std::floating_point T> constexpr quat_t<T> quat_look_at_rh(const vec<T,3>& dir,const vec<T,3>& up_dir){auto z=-dir;auto x=normalize(cross(up_dir,z));return quat_cast_unit(mat<T,3>{x,cross(z,x),z});}
    template<std::floating_point T> constexpr quat_t<T> quat_look_at_lh(const vec<T,3>& dir,const vec<T,3>& up_dir){auto z=dir;auto x=normalize(cross(up_dir,z));return quat_cast_unit(mat<T,3>{x,cross(z,x),z});}
    template<std::floating_point T> constexpr quat_t<T> quat_look_at(const vec<T,3>& dir,const vec<T,3>& up_dir){return quat_look_at_rh(dir,up_dir);}
    template<std::floating_point T> constexpr vec<T,3> rotate_x(vec<T,3> v,T a){T c=std::cos(a),s=std::sin(a);return {v.x,c*v.y-s*v.z,s*v.y+c*v.z};}
    template<std::floating_point T> constexpr vec<T,3> rotate_y(vec<T,3> v,T a){T c=std::cos(a),s=std::sin(a);return {c*v.x+s*v.z,v.y,-s*v.x+c*v.z};}
    template<std::floating_point T> constexpr vec<T,3> rotate_z(vec<T,3> v,T a){T c=std::cos(a),s=std::sin(a);return {c*v.x-s*v.y,s*v.x+c*v.y,v.z};}
    template<std::floating_point T> constexpr mat<T,4> perspective_fov_rh_zo(T fov,T width,T height,T n,T f){return perspective_rh_zo(fov,width/height,n,f);}
    template<std::floating_point T> constexpr mat<T,4> perspective_fov_rh_no(T fov,T width,T height,T n,T f){return perspective_rh_no(fov,width/height,n,f);}
    template<std::floating_point T> constexpr mat<T,4> perspective_fov_lh_zo(T fov,T width,T height,T n,T f){return perspective_lh_zo(fov,width/height,n,f);}
    template<std::floating_point T> constexpr mat<T,4> perspective_fov_lh_no(T fov,T width,T height,T n,T f){return perspective_lh_no(fov,width/height,n,f);}
    template<std::floating_point T> constexpr mat<T,4> perspective(T fov,T aspect,T n,T f){return perspective_rh_zo(fov,aspect,n,f);}
    template<std::floating_point T> constexpr mat<T,4> ortho(T l,T r,T b,T t,T n,T f){return orthographic_rh_zo(l,r,b,t,n,f);}
    template<std::floating_point T> constexpr mat<T,4> look_at(const vec<T,3>& e,const vec<T,3>& t,const vec<T,3>& u){return look_at_rh(e,t,u);}
    template<std::floating_point T> constexpr vec<T,3> project(const vec<T,3>& p,const mat<T,4>& m,const mat<T,4>& q,const vec<T,4>& v){return project_zo(p,m,q,v);}
    template<std::floating_point T> constexpr vec<T,3> unproject(const vec<T,3>& p,const mat<T,4>& m,const mat<T,4>& q,const vec<T,4>& v){return unproject_zo(p,m,q,v);}
    template<std::floating_point T> constexpr mat<T,4> pick_matrix(const vec<T,2>& center,const vec<T,2>& delta,const vec<T,4>& viewport){assert(delta.x>0&&delta.y>0);vec<T,3> tr{(viewport.z-T(2)*(center.x-viewport.x))/delta.x,(viewport.w-T(2)*(center.y-viewport.y))/delta.y,0};return scale(translation_matrix(tr),vec<T,3>{viewport.z/delta.x,viewport.w/delta.y,1});}
    template<scalar T,std::size_t C,std::size_t R> TE_MATH_HOT_INLINE constexpr mat<T,C,R> diagonal_matrix(const vec<T,std::min(C,R)>& v){mat<T,C,R> m{};for(std::size_t i=0;i<std::min(C,R);++i)m[i][i]=v[i];return m;}
    template<scalar T> constexpr mat<T,3> matrix_cross3(vec<T,3> v){return {T(0),v.z,-v.y,-v.z,T(0),v.x,v.y,-v.x,T(0)};}
    template<std::floating_point T> constexpr mat<T,4> matrix_cross4(vec<T,3> v){auto m=matrix_cross3(v).template cast<T,4,4>();m[3][3]=0;return m;}
    template<std::floating_point T> constexpr vec<T,3> triangle_normal(vec<T,3> a,vec<T,3> b,vec<T,3> c){return normalize(cross(b-a,c-a));}
    template<scalar T> constexpr T mixed_product(vec<T,3> a,vec<T,3> b,vec<T,3> c){return dot(a,cross(b,c));}
    template<std::floating_point T,std::size_t N> constexpr T normalize_dot(const vec<T,N>& a,const vec<T,N>& b){return dot(normalize(a),normalize(b));}
    template<scalar T,std::size_t N> constexpr vec<T,N> make_vector(const T* p){return generate<T,N>([&](auto i){return p[i];});}
    template<scalar T,std::size_t C,std::size_t R=C> constexpr mat<T,C,R> make_matrix(const T* p){mat<T,C,R> m{};for(std::size_t c=0;c<C;++c)for(std::size_t r=0;r<R;++r)m[c][r]=p[c*R+r];return m;}
    template<std::floating_point T> constexpr quat_t<T> make_quaternion_wxyz(const T* p){return {p[0],p[1],p[2],p[3]};}
    template<scalar T,std::size_t N> constexpr void copy_to(const vec<T,N>& a,T* p){for(std::size_t i=0;i<N;++i)p[i]=a[i];}
    template<scalar T,std::size_t C,std::size_t R> constexpr void copy_to(const mat<T,C,R>& a,T* p){for(std::size_t c=0;c<C;++c)for(std::size_t r=0;r<R;++r)p[c*R+r]=a[c][r];}
}
namespace te::math::colors {
    template<std::floating_point T> constexpr vec<T,4> invert_rgba(vec<T,4> c){return T(1)-c;}
    template<std::floating_point T> constexpr vec<T,4> pack_rgbm(vec<T,3> c,T range=T(6)){assert(range>0);auto rgb=c/range;T a=std::clamp(std::max(comp_max(rgb),T(1e-6)),T(0),T(1));a=std::ceil(a*T(255))/T(255);return {rgb/a,a};}
    template<std::floating_point T> constexpr vec<T,3> unpack_rgbm(vec<T,4> c,T range=T(6)){return rgb_channels(c)*c.w*range;}
    template<std::floating_point T> constexpr vec<T,3> blend_add(vec<T,3> b,vec<T,3> s){return b+s;}
    template<std::floating_point T> constexpr vec<T,3> blend_subtract(vec<T,3> b,vec<T,3> s){return b-s;}
}
namespace te::math {using colors::invert_rgba;using colors::pack_rgbm;using colors::unpack_rgbm;using colors::blend_add;using colors::blend_subtract;}

#undef TE_MATH_HOT_INLINE
