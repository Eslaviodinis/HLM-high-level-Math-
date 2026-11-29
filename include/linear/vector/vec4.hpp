#pragma once
#include <cmath>
#include "linear/vector/vec3.hpp"

namespace math
{
    template <typename T>
    struct vec4
    {
        T x;
        T y;
        T z;
        T w;
        vec4(T x1, T y1, T z1, T w1, T x2, T y2, T z2, T w2) : x(x2 - x1), y(y2 - y1), z(z2 - z1), w(w2 - w1) {}
        vec4(T a, T b, T c, T d) : x(a), y(b), z(c), w(d) {}
        vec4(vec3<T> ab, T c) : x(ab.x), y(ab.y), z(ab.z), w(c) {}
        vec4(vec4<T> a, vec4<T> b) : x(a.x), y(a.y), z(b.x), w(b.y) {}
        vec4(T n) : x(n), y(n), z(z), w(n) {}
        vec4()
        {
            x = static_cast<T>(0);
            y = static_cast<T>(0);
            z = static_cast<T>(0);
            w = static_cast<T>(0);
        }
        template <typename A, typename B>
        vec4(A a, B b, A c, B d)
        {
            x = static_cast<T>(a);
            y = static_cast<T>(b);
            z = static_cast<T>(c);
            w = static_cast<T>(d);
        }
        template <typename A>
        vec4(A n)
        {
            x = static_cast<T>(n);
            y = static_cast<T>(n);
            z = static_cast<T>(n);
            w = static_cast<T>(n);
        }
        [[nodiscard]] T &operator[](unsigned int index) noexcept
        {
            unsigned int idx = index <= 3 ? index : 0;
            return *(&x + idx);
        }
        [[nodiscard]] const T &operator[](unsigned int index) const noexcept
        {
            unsigned int idx = index <= 3 ? index : 0;
            return *(&x + idx);
        }
        [[nodiscard]] vec4 &operator=(const vec4 &other) noexcept
        {
            x = other.x;
            y = other.y;
            z = other.z;
            w = other.w;

            return *this;
        }

        // programming helper
        [[nodiscard]] vec3<T> xyz() const noexcept
        {
            return vec3(x, y, z);
        }

        [[nodiscard]] vec4 operator+(const T &value) const noexcept
        {
            return vec4(x + value, y + value, z + value, w + value);
        }
        [[nodiscard]] vec4 operator-(const T &value) const noexcept
        {
            return vec4(x - value, y - value, z - value, z - value);
        }
        // math op
        [[nodiscard]] vec4 operator+(const vec4 &other) const noexcept
        {
            return vec4(x + other.x, y + other.y, z + other.z, w + other.w);
        }
        [[nodiscard]] vec4 operator-(const vec4 &other) const noexcept
        {
            return vec4(x - other.x, y - other.y, z - other.z, w - other.w);
        }
        [[nodiscard]] vec4 operator*(T value) const noexcept
        {
            return vec4(x * value, y * value, z * value, w * value);
        }
        [[nodiscard]] vec4 operator/(T value) const noexcept
        {
            if (value == 0)
                return vec4();
            return vec4(x * (1 / value), y * (1 / value), z * (1 / value), w * (1 / value));
        }

        [[nodiscard]] inline T module() const noexcept
        {
            return std::sqrt(x * x + y * y + z * z);
        }

        [[nodiscard]] T cosA() const noexcept // alpha angle
        {
            return x / module();
        }
        [[nodiscard]] T cosB() const noexcept // beta angle
        {
            return y / module();
        }
        [[nodiscard]] T cosC() const noexcept // gamma angle
        {
            return z / module();
        }
        // static
        static [[nodiscard]] bool parallel(const vec4 &a, const vec4 &b) noexcept
        {
            T cx = a.y * b.z - a.z * b.y;
            T cy = a.z * b.x - a.x * b.z;
            T cz = a.x * b.y - a.y * b.x;

            return (cx * cx + cy * cy + cz * cz) < (EPSILON * EPSILON);
        }

        static [[nodiscard]] T distance(const vec4 &a, const vec4 &b) noexcept
        {
            return std::sqrt(((b.x - a.x) * (b.x - a.x)) + ((b.y - a.y) * (b.y - a.y)) + ((b.z - a.z) * (b.z - a.z)));
        }

        static [[nodiscard]] T dot_prod(const vec4 &a, const vec4 &b) noexcept
        {
            return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
        }
        static [[nodiscard]] vec4 cross_prod(const vec4 &a, const vec4 &b) noexcept
        {
            return vec4((a.y * b.z - a.z * b.y),
                        -(a.x * b.z - a.z * b.x),
                        (a.x * b.y - a.y * b.x));
        }

        static [[nodiscard]] T comp(const vec4 &a, const vec4 &b) noexcept
        {
            return dot_prod(a, b) / b.module();
        }
        static [[nodiscard]] vec4 proj(const vec4 &a, const vec4 &b) noexcept
        {
            return b * (dot_prod(a, b) / dot_prod(b, b));
        }
         static [[nodiscard]] vec4 normalize(const vec4 &v) noexcept
        {
            T mag = v.module();
            if (mag == 0.0f)
                return vec4(0, 0, 0);

            return vec4(v.x / mag, v.y / mag, v.z / mag,1);
        }
    };
}