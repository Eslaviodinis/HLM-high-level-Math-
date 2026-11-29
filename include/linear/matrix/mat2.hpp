#pragma once

#include "linear/vector/vec4.hpp"
#include <cstdint>

namespace math
{
    template <typename T>
    struct mat2
    {
        vec2<T> mat[2];

        mat2(T a11, T a12, T b11, T b12)
        {
            mat[0][0] = a11;
            mat[0][1] = a12;
            mat[1][0] = b11;
            mat[1][1] = b12;
        };
        mat2(const vec2<T> &a, const vec2<T> &b)
        {
            mat[0] = a;
            mat[1] = b;
        };
        mat2(const vec4<T> &m)
        {
            mat[0][0] = m.x;
            mat[0][1] = m.y;
            mat[1][0] = m.z;
            mat[1][1] = m.w;
        };
        mat2(const T value)
        {
            mat[0] = vec2<T>(value);
            mat[1] = vec2<T>(value);
        };
        mat2() = default;

        template <typename A, typename B>
        mat2(B a11, A a12, B b11, A b12)
        {
            mat[0][0] = static_cast<T>(a11);
            mat[0][1] = static_cast<T>(a12);
            mat[1][0] = static_cast<T>(b11);
            mat[1][1] = static_cast<T>(b12);
        };
        template <typename A, typename B>
        mat2(const vec2<A> &a, const vec2<B> &b)
        {
            mat[0][0] = static_cast<T>(a.x);
            mat[0][1] = static_cast<T>(a.y);
            mat[1][0] = static_cast<T>(b.x);
            mat[1][1] = static_cast<T>(b.y);
        };
        template <typename A>
        mat2(const vec4<A> &m)
        {
            mat[0][0] = static_cast<T>(m.x);
            mat[0][1] = static_cast<T>(m.y);
            mat[1][0] = static_cast<T>(m.z);
            mat[1][1] = static_cast<T>(m.w);
        };
        template <typename A>
        mat2(const A &value)
        {
            mat[0] = vec2<T>(static_cast<T>(value));
            mat[1] = vec2<T>(static_cast<T>(value));
        };
        [[nodiscard]] inline vec2<T> &operator[](unsigned int row) noexcept
        {
            return mat[(row >= 2 ? 1 : row)];
        }
        [[nodiscard]] inline const vec2<T> &operator[](unsigned int row) const noexcept
        {
            return mat[(row >= 2 ? 1 : row)];
        }
        [[nodiscard]] inline mat2 &operator=(const mat2 &other) noexcept
        {
            mat[0] = other[0];
            mat[1] = other[1];
            return *this;
        }
        [[nodiscard]] inline mat2 &operator=(const vec4<T> &other) noexcept
        {
            mat[0][0] = other[0];
            mat[0][1] = other[1];
            mat[1][0] = other[2];
            mat[1][1] = other[3];

            return *this;
        }

        [[nodiscard]] inline vec2<T> operator-(const vec2<T> &other) noexcept
        {
            return other - mat[0] - mat[1];
        }
        [[nodiscard]] inline mat2 operator-(const mat2 &other) noexcept
        {
            return mat2(mat[0] - other[0], mat[1] - other[1]);
        }
        [[nodiscard]] inline mat2 operator-(const T &scalar) noexcept
        {
            return mat2(mat[0] - scalar, mat[1] - scalar);
        }
        [[nodiscard]] inline vec2<T> operator*(const vec2<T> &vec) noexcept
        {
            return vec2(vec.x * mat[0][0] + vec.y * mat[1][0], vec.x * mat[0][1] + vec.y * mat[1][1]);
        }
        [[nodiscard]] inline mat2 operator*(const mat2 &other) noexcept
        {
            /*
            [1 2] [5 6]    [1*5+2*7 1*6+2*8]
            [3 4] [7 8]  = [3*5+4*7 3*6+4*8]
            */
            return mat2(
                mat[0][0] * other[0][0] + mat[0][1] * other[1][0],
                mat[0][0] * other[0][1] + mat[0][1] * other[1][1],
                mat[1][0] * other[0][0] + mat[1][1] * other[1][0],
                mat[1][0] * other[0][1] + mat[1][1] * other[1][1]);
        }
        [[nodiscard]] inline mat2 operator*(const T &scalar) noexcept
        {
            return mat2(mat[0] * scalar, mat[1] * scalar);
        }
        [[nodiscard]] inline T det() noexcept
        {
            return (mat[0][0] * mat[1][1]) - (mat[0][1] * mat[1][0]);
        }
        [[nodiscard]] inline mat2 t() noexcept
        {
            return mat2(mat[0][0], mat[1][0], mat[0][1], mat[1][1]);
        }

        [[nodiscard]] T tr()
        {
            return mat[0][0] + mat[1][1];
        }

        void swapLines(uint32_t lr, uint32_t ls)
        {
            if ((lr >= 2 || lr < 0) || (ls >= 2 || ls < 0) || (lr == ls))
                return;

            vec2<T> inter = mat[lr];
            mat[lr] = mat[ls];
            mat[ls] = inter;
        }
        void scaleLine(uint32_t lr, T scale)
        {
            if ((lr >= 2 || lr < 0) && scale != 0)
                return;

            mat[lr] * scale;
        }

        void scaleAndReplaceLine(uint32_t lr, uint32_t ls, T scale)
        {
            if (((lr >= 2 || lr < 0) || (ls >= 2 || ls < 0)) && scale != 0)
                return;

            mat[lr] = mat[lr] + mat[ls] * scale;
        }
        [[nodiscard]] T *begin()
        {
            return &mat[0][0];
        }
        [[nodiscard]] T *end() noexcept
        {
            return (&mat[1][1]) + 1;
        }
        // static

        static [[nodiscard]] mat2 identity() noexcept
        {
            return mat2(
                1, 0,
                0, 1);
        }
        static [[nodiscard]] void identity(mat2 &target) noexcept
        {
            target = identity();
        }

        static void rotate(mat2 &target, const float &angle) noexcept
        {
            float rads = RAD(angle);
            float c = std::cos(rads);
            float s = std::sin(rads);

            mat2 t;
            t[0][0] = c;
            t[0][1] = -s;
            t[1][0] = s;
            t[1][1] = c;

            target = target * t;
        }

        static void scale(mat2 &target, float x, float y) noexcept
        {
            mat2 t;
            t[0][0] = x;
            t[0][1] = 0.0f;
            t[1][0] = 0.0f;
            t[1][1] = y;

            target = target * t;
        }

        static void scale(mat2 &target, const vec2<T> &sc) noexcept
        {
            scale(target, sc.x, sc.y);
        }

        // x' = x + k * y
        static void shearX(mat2 &target, const float &k) noexcept
        {
            mat2 t;
            t[0][0] = 1.0f;
            t[0][1] = k;
            t[1][0] = 0.0f;
            t[1][1] = 1.0f;

            target = target * t;
        }

        // y' = y + k * x
        static void shearY(mat2 &target, const float &k) noexcept
        {
            mat2 t;
            t[0][0] = 1.0f;
            t[0][1] = 0.0f;
            t[1][0] = k;
            t[1][1] = 1.0f;

            target = target * t;
        }
    };
}