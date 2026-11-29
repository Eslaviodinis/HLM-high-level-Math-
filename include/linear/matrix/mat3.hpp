#pragma once

#include "linear/vector/vec3.hpp"

namespace math
{
    template <typename T>
    struct mat3
    {
        vec3<T> mat[3];

        mat3(T a11, T a12, T a13, T b11, T b12, T b13, T c11, T c12, T c13)
        {
            mat[0][0] = a11;
            mat[0][1] = a12;
            mat[0][2] = a13;
            mat[1][0] = b11;
            mat[1][1] = b12;
            mat[1][2] = b13;
            mat[2][0] = c11;
            mat[2][1] = c12;
            mat[2][2] = c13;
        }
        mat3(const vec3<T> &a, const vec3<T> &b, const vec3<T> &c)
        {
            mat[0] = a;
            mat[1] = b;
            mat[2] = c;
        }
        mat3(const T value)
        {
            mat[0] = vec3<T>(value);
            mat[1] = vec3<T>(value);
            mat[2] = vec3<T>(value);
        }
        mat3() = default;
        template <typename A, typename B>
        mat3(A a11, B a12, B a13, A b11, B b12, B b13, A c11, B c12, B c13)
        {
            mat[0][0] = static_cast<T>(a11);
            mat[0][1] = static_cast<T>(a12);
            mat[0][2] = static_cast<T>(a13);
            mat[1][0] = static_cast<T>(b11);
            mat[1][1] = static_cast<T>(b12);
            mat[1][2] = static_cast<T>(b13);
            mat[2][0] = static_cast<T>(c11);
            mat[2][1] = static_cast<T>(c12);
            mat[2][2] = static_cast<T>(c13);
        }
        template <typename A, typename B, typename C>
        mat3(const vec3<A> &a, const vec3<B> &b, const vec3<C> &c)
        {
            mat[0][0] = static_cast<T>(a.x);
            mat[0][1] = static_cast<T>(a.y);
            mat[0][2] = static_cast<T>(a.z);
            mat[1][0] = static_cast<T>(b.x);
            mat[1][1] = static_cast<T>(b.y);
            mat[1][2] = static_cast<T>(b.z);
            mat[2][0] = static_cast<T>(c.x);
            mat[2][1] = static_cast<T>(c.y);
            mat[2][2] = static_cast<T>(c.z);
        }
        template <typename A>
        mat3(const A value)
        {
            mat[0] = vec3<T>(static_cast<T>(value));
            mat[1] = vec3<T>(static_cast<T>(value));
            mat[2] = vec3<T>(static_cast<T>(value));
        }
        [[nodiscard]] inline vec3<T> &operator[](unsigned int row) noexcept
        {

            return mat[(row >= 3 ? 2 : row)];
        }
        [[nodiscard]] inline const vec3<T> &operator[](unsigned int row) const noexcept
        {
            return mat[(row >= 3 ? 2 : row)];
        }
        [[nodiscard]] inline mat3 &operator=(const mat3 &other) noexcept
        {
            mat[0] = other[0];
            mat[1] = other[1];
            mat[2] = other[2];

            return *this;
        }
        [[nodiscard]] inline vec3<T> operator+(const vec3<T> &other) noexcept
        {
            return other + mat[0] + mat[1] + mat[2];
        }
        [[nodiscard]] inline mat3 operator+(const mat3 &other) noexcept
        {
            return mat3(mat[0] + other[0], mat[1] + other[1], mat[2] + other[2]);
        }
        [[nodiscard]] inline mat3 operator+(const T &scalar) noexcept
        {
            return mat3(mat[0] + scalar, mat[1] + scalar, mat[2] + scalar);
        }
        [[nodiscard]] inline vec3<T> operator-(const vec3<T> &other) noexcept
        {
            return other - mat[0] - mat[1] - mat[2];
        }
        [[nodiscard]] inline mat3 operator-(const mat3 &other) noexcept
        {
            return mat3(mat[0] - other[0], mat[1] - other[1], mat[2] - other[2]);
        }
        [[nodiscard]] inline mat3 operator-(const T &scalar) noexcept
        {
            return mat3(mat[0] - scalar, mat[1] - scalar, mat[2] - scalar);
        }

        [[nodiscard]] inline vec3<T> operator*(const vec3<T> &other) noexcept
        {
            /*
            [1 2 3]   [4 5 6]
                      [7 8 9]
                      [1 2 3]

                      1*4+2*7+3*1
                      1*5+2*8+3*2
                      1*6+2*9+3*3
            */
            return vec3(
                other.x * mat[0][0] + other.y * mat[1][0] + other.z * mat[2][0],
                other.x * mat[0][1] + other.y * mat[1][1] + other.z * mat[2][1],
                other.x * mat[0][2] + other.y * mat[1][2] + other.z * mat[2][2]);
        }
        [[nodiscard]] inline mat3 operator*(const mat3 &other) noexcept
        {
            /*
            [1 2 3]   [4 5 6]
            [4 5 6]   [7 8 9]
            [0 3 2]   [1 2 3]

                      1*4+2*7+3*1
                      1*5+2*8+3*2
                      1*6+2*9+3*3
            */
            return mat3(
                mat[0][0] * other[0][0] + mat[0][1] * other[1][0] + mat[0][2] * other[2][0],
                mat[0][0] * other[0][1] + mat[0][1] * other[1][1] + mat[0][2] * other[2][1],
                mat[0][0] * other[0][2] + mat[0][1] * other[1][2] + mat[0][2] * other[2][2],
                mat[1][0] * other[0][0] + mat[1][1] * other[1][0] + mat[1][2] * other[2][0],
                mat[1][0] * other[0][1] + mat[1][1] * other[1][1] + mat[1][2] * other[2][1],
                mat[1][0] * other[0][2] + mat[1][1] * other[1][2] + mat[1][2] * other[2][2],
                mat[2][0] * other[0][0] + mat[2][1] * other[1][0] + mat[2][2] * other[2][0],
                mat[2][0] * other[0][1] + mat[2][1] * other[1][1] + mat[2][2] * other[2][1],
                mat[2][0] * other[0][2] + mat[2][1] * other[1][2] + mat[2][2] * other[2][2]);
        }

        [[nodiscard]] inline mat3 operator*(const T &scalar) noexcept
        {
            return mat3(mat[0] * scalar, mat[1] * scalar, mat[2] * scalar);
        }

        [[nodiscard]] inline T det() noexcept
        {

            return (
                (mat[0][0] * mat[1][1] * mat[2][2]) +
                (mat[0][2] * mat[1][0] * mat[2][1]) +
                (mat[0][1] * mat[1][2] * mat[2][0]) -
                (mat[0][2] * mat[1][1] * mat[2][0]) -
                (mat[0][0] * mat[1][2] * mat[2][1]) -
                (mat[0][1] * mat[1][0] * mat[2][2]));
        }
        [[nodiscard]] inline mat3 t() noexcept
        {
            return mat3(
                mat[0][0], mat[1][0], mat[2][0],
                mat[0][1], mat[1][1], mat[2][1],
                mat[0][2], mat[1][2], mat[2][2]);
        }

        [[nodiscard]] T tr()
        {
            return mat[0][0] + mat[1][1] + mat[2][2];
        }

        void swapLines(uint32_t lr, uint32_t ls)
        {
            if ((lr >= 3 || lr < 0) || (ls >= 3 || ls < 0) || (lr == ls))
                return;

            vec3<T> inter = mat[lr];
            mat[lr] = mat[ls];
            mat[ls] = inter;
        }
        void scaleLine(uint32_t lr, T scale)
        {
            if ((lr >= 3 || lr < 0) && scale != 0)
                return;

            mat[lr] * scale;
        }

        void scaleAndReplaceLine(uint32_t lr, uint32_t ls, T scale)
        {
            if (((lr >= 3 || lr < 0) || (ls >= 3 || ls < 0)) && scale != 0)
                return;

            mat[lr] = mat[lr] + mat[ls] * scale;
        }

        [[nodiscard]] T *begin()
        {
            return &mat[0][0];
        }
        [[nodiscard]] T *end() noexcept
        {
            return (&mat[2][2]) + 1;
        }
        // static

        static [[nodiscard]] mat3 identity() noexcept
        {
            return mat3(
                1, 0, 0,
                0, 1, 0,
                0, 0, 1);
        }
        static [[nodiscard]] void identity(mat3 &target) noexcept
        {
            target = identity();
        }

        static void translate(mat3 &target, float x, float y) noexcept
        {
            mat3 t;
            identity(t);

            t[0][2] = x;
            t[1][2] = y;

            target = target * t;
        }

        static void translate(mat3 &target, const vec2<T> &offset) noexcept
        {
            translate(target, offset.x, offset.y);
        }

        static void rotate(mat3 &target, const float &angle) noexcept
        {
            float rads = RAD(angle);
            float c = std::cos(rads);
            float s = std::sin(rads);

            mat3 t;
            identity(t);

            t[0][0] = c;
            t[0][1] = -s;
            t[1][0] = s;
            t[1][1] = c;

            target = target * t;
        }

        static void scale(mat3 &target, float x, float y) noexcept
        {
            mat3 t;
            identity(t);

            t[0][0] = x;
            t[1][1] = y;

            target = target * t;
        }

        static void scale(mat3 &target, const vec2<T> &sc) noexcept
        {
            scale(target, sc.x, sc.y);
        }
    };
}