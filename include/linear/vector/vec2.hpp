#pragma once
#include <cmath>

#define EPSILON 1e-9

#define RAD(x) ((x) * (M_PI / 180.0f))    // convert degrees to rads
#define DEGREE(x) ((M_PI) / (x * 180.0f)) // convert rads to degrees

#define M_PI 3.14159265358979323846 // PI const

namespace math
{
    template <typename T>
    struct vec2
    {
        T x;
        T y;

        vec2(T x1, T y1, T x2, T y2) : x(x2 - x1), y(y2 - y1) {}
        vec2(T a, T b) : x(a), y(b) {}
        vec2(T n) : x(n), y(n) {}
        vec2()
        {
            x = static_cast<T>(0);
            y = static_cast<T>(0);
        }
        template <typename A, typename B>
        vec2(A a, B b)
        {
            x = static_cast<T>(a);
            y = static_cast<T>(b);
        }
        template <typename A>
        vec2(A n)
        {
            x = static_cast<T>(n);
            y = static_cast<T>(n);
        }
        [[nodiscard]] T &operator[](unsigned int index) noexcept
        {
            unsigned int idx = index >= 1 ? 1 : 0;
            return *(&x + idx);
        }
        [[nodiscard]] const T &operator[](unsigned int index) const noexcept
        {
            unsigned int idx = index >= 1 ? 1 : 0;
            return *(&x + idx);
        }
        [[nodiscard]] vec2 &operator=(const vec2 &other) noexcept
        {
            x = other.x;
            y = other.y;

            return *this;
        }

        // programming helper
        [[nodiscard]] vec2 operator+(const T &value) const noexcept
        {
            return vec2(x + value, y + value);
        }
        [[nodiscard]] vec2 operator-(const T &value) const noexcept
        {
            return vec2(x - value, y - value);
        }
        // math op
        [[nodiscard]] vec2 operator+(const vec2 &other) const noexcept
        {
            return vec2(x + other.x, y + other.y);
        }
        [[nodiscard]] vec2 operator-(const vec2 &other) const noexcept
        {
            return vec2(x - other.x, y - other.y);
        }
        [[nodiscard]] vec2 operator*(T value) const noexcept
        {
            return vec2(x * value, y * value);
        }
        [[nodiscard]] vec2 operator/(T value) const noexcept
        {
            if (value == 0)
                return vec2();
            return vec2(x * (1 / value), y * (1 / value));
        }

        [[nodiscard]] inline T module() const noexcept
        {
            return std::sqrt(x * x + y * y);
        }

        [[nodiscard]] T cosA() const noexcept
        {
            return x / module();
        }
        [[nodiscard]] T cosB() const noexcept
        {
            return y / module();
        }
        // static
        static [[nodiscard]] bool parallel(const vec2 &a, const vec2 &b) noexcept
        {
            return std::abs(a.x * b.y - a.y * b.x) < EPSILON;
        }
        static [[nodiscard]] T distance(const vec2 &a, const vec2 &b) noexcept
        {
            return std::sqrt(((b.x - a.x) * (b.x - a.x)) + ((b.y - a.y) * (b.y - a.y)));
        }

        static [[nodiscard]] T dot_prod(const vec2 &a, const vec2 &b) noexcept
        {
            return (a.x * b.x) + (a.y * b.y);
        }

        static [[nodiscard]] T comp(const vec2 &a, const vec2 &b) noexcept
        {
            return dot_prod(a, b) / b.module();
        }
        static [[nodiscard]] vec2 proj(const vec2 &a, const vec2 &b) noexcept
        {
            return b * (dot_prod(a, b) / dot_prod(b, b));
        }
        static [[nodiscard]] vec2 normalize(const vec2 &v) noexcept
        {
            T mag = v.module();
            if (mag == 0.0f)
                return vec2(0, 0, 0);

            return vec2(v.x / mag, v.y / mag);
        }
    };
}