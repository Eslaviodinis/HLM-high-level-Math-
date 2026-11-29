#pragma once
#include <cmath>
#include "linear/vector/vec2.hpp"

namespace math
{
    template <typename T>
    struct vec3
    {
        T x;
        T y;
        T z;
        vec3(T x1, T y1, T z1, T x2, T y2, T z2) : x(x2 - x1), y(y2 - y1), z(z2 - z1) {}
        vec3(T a, T b, T c) : x(a), y(b), z(c) {}
        vec3(vec2<T> ab, T c) : x(ab.x), y(ab.y), z(c) {}
        vec3(T n) : x(n), y(n), z(z) {}
        vec3()
        {
            x = static_cast<T>(0);
            y = static_cast<T>(0);
            z = static_cast<T>(0);
        }
        template <typename A, typename B>
        vec3(A a, B b, A c)
        {
            x = static_cast<T>(a);
            y = static_cast<T>(b);
            z = static_cast<T>(c);
        }
        template <typename A>
        vec3(A n)
        {
            x = static_cast<T>(n);
            y = static_cast<T>(n);
            z = static_cast<T>(n);
        }
        [[nodiscard]] T &operator[](unsigned int index) noexcept
        {
            unsigned int idx = index <= 2 ? index : 0;
            return *(&x + idx);
        }
        [[nodiscard]] const T &operator[](unsigned int index) const noexcept
        {
            unsigned int idx = index <= 2 ? index : 0;
            return *(&x + idx);
        }
        [[nodiscard]] vec3 &operator=(const vec3 &other) noexcept
        {
            x = other.x;
            y = other.y;
            z = other.z;

            return *this;
        }

        // programming helper

        [[nodiscard]] vec2<T> xy() const noexcept
        {
            return vec2(x, y);
        }
        [[nodiscard]] vec3 operator+(const T &value) const noexcept
        {
            return vec3(x + value, y + value, z + value);
        }
        [[nodiscard]] vec3 operator-(const T &value) const noexcept
        {
            return vec3(x - value, y - value, z - value);
        }
        // math op
        [[nodiscard]] vec3 operator+(const vec3 &other) const noexcept
        {
            return vec3(x + other.x, y + other.y, z + other.z);
        }
        [[nodiscard]] vec3 operator-(const vec3 &other) const noexcept
        {
            return vec3(x - other.x, y - other.y, z - other.z);
        }
        [[nodiscard]] vec3 operator*(T value) const noexcept
        {
            return vec3(x * value, y * value, z * value);
        }
        [[nodiscard]] vec3 operator/(T value) const noexcept
        {
            if (value == 0)
                return vec3();
            return vec3(x * (1 / value), y * (1 / value), z * (1 / value));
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
        static [[nodiscard]] bool parallel(const vec3 &a, const vec3 &b) noexcept
        {
            T cx = a.y * b.z - a.z * b.y;
            T cy = a.z * b.x - a.x * b.z;
            T cz = a.x * b.y - a.y * b.x;

            return (cx * cx + cy * cy + cz * cz) < (EPSILON * EPSILON);
        }

        static [[nodiscard]] T distance(const vec3 &a, const vec3 &b) noexcept
        {
            return std::sqrt(((b.x - a.x) * (b.x - a.x)) + ((b.y - a.y) * (b.y - a.y)) + ((b.z - a.z) * (b.z - a.z)));
        }

        static [[nodiscard]] T dot_prod(const vec3 &a, const vec3 &b) noexcept
        {
            return (a.x * b.x) + (a.y * b.y) + (a.z * b.z);
        }
        static [[nodiscard]] vec3 cross_prod(const vec3 &a, const vec3 &b) noexcept
        {
            return vec3((a.y * b.z - a.z * b.y),
                        -(a.x * b.z - a.z * b.x),
                        (a.x * b.y - a.y * b.x));
        }

        static [[nodiscard]] T comp(const vec3 &a, const vec3 &b) noexcept
        {
            return dot_prod(a, b) / b.module();
        }
        static [[nodiscard]] vec3 proj(const vec3 &a, const vec3 &b) noexcept
        {
            return b * (dot_prod(a, b) / dot_prod(b, b));
        }
        static [[nodiscard]] vec3 normalize(const vec3 &v) noexcept
        {
            T mag = v.module();
            if (mag == 0.0f)
                return vec3(0, 0, 0);

            return vec3(v.x / mag, v.y / mag, v.z / mag);
        }
    };
}