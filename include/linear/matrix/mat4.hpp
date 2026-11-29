#pragma once

#include "linear/vector/vec4.hpp"

namespace math
{
    template <typename T>
    struct mat4
    {
        vec4<T> mat[4];

        mat4(T a11, T a12, T a13, T a14, T b11, T b12, T b13, T b14, T c11, T c12, T c13, T c14, T d11, T d12, T d13, T d14)
        {
            mat[0][0] = a11;
            mat[0][1] = a12;
            mat[0][2] = a13;
            mat[0][3] = a14;
            mat[1][0] = b11;
            mat[1][1] = b12;
            mat[1][2] = b13;
            mat[1][3] = b14;
            mat[2][0] = c11;
            mat[2][1] = c12;
            mat[2][2] = c13;
            mat[2][3] = c14;
            mat[3][0] = d11;
            mat[3][1] = d12;
            mat[3][2] = d13;
            mat[3][3] = d14;
        }
        mat4(const vec4<T> &a, const vec4<T> &b, const vec4<T> &c, const vec4<T> &d)
        {
            mat[0] = a;
            mat[1] = b;
            mat[2] = c;
            mat[3] = d;
        }
        mat4(const T value)
        {
            mat[0] = vec4<T>(value);
            mat[1] = vec4<T>(value);
            mat[2] = vec4<T>(value);
            mat[3] = vec4<T>(value);
        }
        mat4() = default;

        template <typename A, typename B, typename C>
        mat4(A a11, B a12, C a13, A a14, B b11, C b12, A b13, B b14, C c11, A c12, B c13, C c14, A d11, B d12, C d13, A d14)
        {
            mat[0][0] = static_cast<T>(a11);
            mat[0][1] = static_cast<T>(a12);
            mat[0][2] = static_cast<T>(a13);
            mat[0][3] = static_cast<T>(a14);
            mat[1][0] = static_cast<T>(b11);
            mat[1][1] = static_cast<T>(b12);
            mat[1][2] = static_cast<T>(b13);
            mat[1][3] = static_cast<T>(b14);
            mat[2][0] = static_cast<T>(c11);
            mat[2][1] = static_cast<T>(c12);
            mat[2][2] = static_cast<T>(c13);
            mat[2][3] = static_cast<T>(c14);
            mat[3][0] = static_cast<T>(d11);
            mat[3][1] = static_cast<T>(d12);
            mat[3][2] = static_cast<T>(d13);
            mat[3][3] = static_cast<T>(d14);
        }
        template <typename A, typename B, typename C>
        mat4(const vec4<A> &a, const vec4<B> &b, const vec4<C> &c, const vec4<A> &d)
        {
            mat[0][0] = static_cast<T>(a.x);
            mat[0][1] = static_cast<T>(a.y);
            mat[0][2] = static_cast<T>(a.z);
            mat[0][3] = static_cast<T>(a.w);
            mat[1][0] = static_cast<T>(b.x);
            mat[1][1] = static_cast<T>(b.y);
            mat[1][2] = static_cast<T>(b.z);
            mat[1][3] = static_cast<T>(b.w);
            mat[2][0] = static_cast<T>(c.x);
            mat[2][1] = static_cast<T>(c.y);
            mat[2][2] = static_cast<T>(c.z);
            mat[2][3] = static_cast<T>(c.w);
            mat[3][0] = static_cast<T>(d.x);
            mat[3][1] = static_cast<T>(d.y);
            mat[3][2] = static_cast<T>(d.z);
            mat[3][3] = static_cast<T>(d.w);
        }

        template <typename A>
        mat4(const A value)
        {
            mat[0] = vec4<T>(static_cast<T>(value));
            mat[1] = vec4<T>(static_cast<T>(value));
            mat[2] = vec4<T>(static_cast<T>(value));
            mat[3] = vec4<T>(static_cast<T>(value));
        }

        [[nodiscard]] inline vec4<T> &operator[](unsigned int row) noexcept
        {

            return mat[(row >= 4 ? 3 : row)];
        }
        [[nodiscard]] inline const vec4<T> &operator[](unsigned int row) const noexcept
        {
            return mat[(row >= 4 ? 3 : row)];
        }
        [[nodiscard]] inline mat4 &operator=(const mat4 &other) noexcept
        {
            mat[0] = other[0];
            mat[1] = other[1];
            mat[2] = other[2];
            mat[3] = other[3];

            return *this;
        }
        [[nodiscard]] inline vec4<T> operator+(const vec4<T> &other) noexcept
        {
            return other + mat[0] + mat[1] + mat[2] + mat[3];
        }
        [[nodiscard]] inline mat4 operator+(const mat4 &other) noexcept
        {
            return mat4(mat[0] + other[0], mat[1] + other[1], mat[2] + other[2], mat[3] + other[3]);
        }
        [[nodiscard]] inline mat4 operator+(const T &scalar) noexcept
        {
            return mat4(mat[0] + scalar, mat[1] + scalar, mat[2] + scalar, mat[3] + scalar);
        }
        [[nodiscard]] inline vec4<T> operator-(const vec4<T> &other) noexcept
        {
            return other - mat[0] - mat[1] - mat[2] - mat[3];
        }
        [[nodiscard]] inline mat4 operator-(const mat4 &other) noexcept
        {
            return mat4(mat[0] - other[0], mat[1] - other[1], mat[2] - other[2], mat[3] - other[3]);
        }
        [[nodiscard]] inline mat4 operator-(const T &scalar) noexcept
        {
            return mat4(mat[0] - scalar, mat[1] - scalar, mat[2] - scalar, mat[3] - scalar);
        }

        [[nodiscard]] inline vec4<T> operator*(const vec4<T> &other) noexcept
        {
            /*
            [1 2 3 4] [4 5 6 2]
                      [7 8 9 3]
                      [1 2 3 4]
                      [3 4 1 4]

                      1*4+2*7+3*1+4*3

            */
            return vec4(
                other.x * mat[0][0] + other.y * mat[1][0] + other.z * mat[2][0] + other.w * mat[3][0],
                other.x * mat[0][1] + other.y * mat[1][1] + other.z * mat[2][1] + other.w * mat[3][1],
                other.x * mat[0][2] + other.y * mat[1][2] + other.z * mat[2][2] + other.w * mat[3][2],
                other.x * mat[0][3] + other.y * mat[1][3] + other.z * mat[2][3] + other.w * mat[3][3]);
        }
        [[nodiscard]] inline mat4 operator*(const mat4 &other) noexcept
        {
            /*
            [1 2 3 4] [4 5 6 2]
            [5 6 7 8] [7 8 9 3]
            [1 3 5 7] [1 2 3 4]
            [1 3 5 6] [3 4 1 4]

                      1*4+2*7+3*1+4*3
            */
            return mat4(
                mat[0][0] * other[0][0] + mat[0][1] * other[1][0] + mat[0][2] * other[2][0] + mat[0][3] * other[3][0],
                mat[0][0] * other[0][1] + mat[0][1] * other[1][1] + mat[0][2] * other[2][1] + mat[0][3] * other[3][1],
                mat[0][0] * other[0][2] + mat[0][1] * other[1][2] + mat[0][2] * other[2][2] + mat[0][3] * other[3][2],
                mat[0][0] * other[0][3] + mat[0][1] * other[1][3] + mat[0][2] * other[2][3] + mat[0][3] * other[3][3],

                mat[1][0] * other[0][0] + mat[1][1] * other[1][0] + mat[1][2] * other[2][0] + mat[1][3] * other[3][0],
                mat[1][0] * other[0][1] + mat[1][1] * other[1][1] + mat[1][2] * other[2][1] + mat[1][3] * other[3][1],
                mat[1][0] * other[0][2] + mat[1][1] * other[1][2] + mat[1][2] * other[2][2] + mat[1][3] * other[3][2],
                mat[1][0] * other[0][3] + mat[1][1] * other[1][3] + mat[1][2] * other[2][3] + mat[1][3] * other[3][3],

                mat[2][0] * other[0][0] + mat[2][1] * other[1][0] + mat[2][2] * other[2][0] + mat[2][3] * other[3][0],
                mat[2][0] * other[0][1] + mat[2][1] * other[1][1] + mat[2][2] * other[2][1] + mat[2][3] * other[3][1],
                mat[2][0] * other[0][2] + mat[2][1] * other[1][2] + mat[2][2] * other[2][2] + mat[2][3] * other[3][2],
                mat[2][0] * other[0][3] + mat[2][1] * other[1][3] + mat[2][2] * other[2][3] + mat[2][3] * other[3][3],

                mat[3][0] * other[0][0] + mat[3][1] * other[1][0] + mat[3][2] * other[2][0] + mat[3][3] * other[3][0],
                mat[3][0] * other[0][1] + mat[3][1] * other[1][1] + mat[3][2] * other[2][1] + mat[3][3] * other[3][1],
                mat[3][0] * other[0][2] + mat[3][1] * other[1][2] + mat[3][2] * other[2][2] + mat[3][3] * other[3][2],
                mat[3][0] * other[0][3] + mat[3][1] * other[1][3] + mat[3][2] * other[2][3] + mat[3][3] * other[3][3]);
        }

        [[nodiscard]] inline mat4 operator*(const T &scalar) noexcept
        {
            return mat4(mat[0] * scalar, mat[1] * scalar, mat[2] * scalar, mat[3] * scalar);
        }

        [[nodiscard]] inline T det() const noexcept
        {

            const T s0 = mat[2][0] * mat[3][1] - mat[2][1] * mat[3][0];
            const T s1 = mat[2][0] * mat[3][2] - mat[2][2] * mat[3][0];
            const T s2 = mat[2][0] * mat[3][3] - mat[2][3] * mat[3][0];
            const T s3 = mat[2][1] * mat[3][2] - mat[2][2] * mat[3][1];
            const T s4 = mat[2][1] * mat[3][3] - mat[2][3] * mat[3][1];
            const T s5 = mat[2][2] * mat[3][3] - mat[2][3] * mat[3][2];

            return (mat[0][0] * (mat[1][1] * s5 - mat[1][2] * s4 + mat[1][3] * s3) -
                    mat[0][1] * (mat[1][0] * s5 - mat[1][2] * s2 + mat[1][3] * s1) +
                    mat[0][2] * (mat[1][0] * s4 - mat[1][1] * s2 + mat[1][3] * s0) -
                    mat[0][3] * (mat[1][0] * s3 - mat[1][1] * s1 + mat[1][2] * s0));
        }

        [[nodiscard]] inline mat4 t() noexcept
        {
            return mat4(
                mat[0][0], mat[1][0], mat[2][0], mat[3][0],
                mat[0][1], mat[1][1], mat[2][1], mat[3][1],
                mat[0][2], mat[1][2], mat[2][2], mat[3][2],
                mat[0][3], mat[1][3], mat[2][3], mat[3][3]);
        }

        [[nodiscard]] T tr() noexcept
        {
            return mat[0][0] + mat[1][1] + mat[2][2] + mat[3][3];
        }

        void swapLines(uint32_t lr, uint32_t ls) noexcept
        {
            if ((lr >= 4 || lr < 0) || (ls >= 4 || ls < 0) || (lr == ls))
                return;

            vec4<T> inter = mat[lr];
            mat[lr] = mat[ls];
            mat[ls] = inter;
        }
        void scaleLine(uint32_t lr, T scale) noexcept
        {
            if ((lr >= 4 || lr < 0) && scale != 0)
                return;

            mat[lr] * scale;
        }

        void scaleAndReplaceLine(uint32_t lr, uint32_t ls, T scale) noexcept
        {
            if (((lr >= 4 || lr < 0) || (ls >= 4 || ls < 0)) && scale != 0)
                return;

            mat[lr] = mat[lr] + mat[ls] * scale;
        }

        [[nodiscard]] T *begin()
        {
            return &mat[0][0];
        }
        [[nodiscard]] T *end() noexcept
        {
            return (&mat[3][3]) + 1;
        }
        // static

        static [[nodiscard]] mat4 identity() noexcept
        {
            return mat4(
                1, 0, 0, 0,
                0, 1, 0, 0,
                0, 0, 1, 0,
                0, 0, 0, 1);
        }
        static [[nodiscard]] void identity(mat4 &target) noexcept
        {
            target = identity();
        }

        static void translate(mat4 &target, float x, float y, float z) noexcept
        {
            mat4 t;
            identity(t);

            t[0][3] = x;
            t[1][3] = y;
            t[2][3] = z;

            target = target * t;
        }

        static void translate(mat4 &target, const vec3<T> &offset) noexcept
        {
            translate(target, offset.x, offset.y, offset.z);
        }

        static void rotateX(mat4 &target, float angle) noexcept
        {
            float rads = RAD(angle);
            float c = std::cos(rads), s = std::sin(rads);

            mat4 t;
            identity(t);

            t[1][1] = c;
            t[1][2] = -s;
            t[2][1] = s;
            t[2][2] = c;

            target = target * t;
        }

        static void rotateY(mat4 &target, float angle) noexcept
        {
            float rads = RAD(angle);
            float c = std::cos(rads), s = std::sin(rads);

            mat4 t;
            identity(t);

            t[0][0] = c;
            t[0][2] = s;
            t[2][0] = -s;
            t[2][2] = c;

            target = target * t;
        }

        static void rotateZ(mat4 &target, float angle) noexcept
        {
            float rads = RAD(angle);
            float c = std::cos(rads), s = std::sin(rads);

            mat4 t;
            identity(t);

            t[0][0] = c;
            t[0][1] = -s;
            t[1][0] = s;
            t[1][1] = c;

            target = target * t;
        }

        // target * Rx * Ry * Rz
        static void rotate(mat4 &target, const vec3<T> &angles) noexcept
        {
            rotateX(target, angles.x);
            rotateY(target, angles.y);
            rotateZ(target, angles.z);
        }

        static void rotate(mat4 &target, float x, float y, float z) noexcept
        {
            rotate(target, vec3<T>(x, y, z));
        }

        static void scale(mat4 &target, float x, float y, float z) noexcept
        {
            mat4 t;
            identity(t);

            t[0][0] = x;
            t[1][1] = y;
            t[2][2] = z;

            target = target * t;
        }

        static void scale(mat4 &target, const vec3<T> &sc) noexcept
        {
            scale(target, sc.x, sc.y, sc.z);
        }

        static [[nodiscard]] mat4 perspective(float fov, float aspectRatio, float nearPlane, float farPlane) noexcept
        {
            float f = 1.0f / std::tan(RAD(fov) * 0.5f);
            const float a = f / aspectRatio;
            const float b = (farPlane + nearPlane) / (nearPlane - farPlane);
            const float c = (2.0f * farPlane * nearPlane) / (nearPlane - farPlane);

            return mat4(
                a, 0.0f, 0.0f, 0.0f,
                0.0f, f, 0.0f, 0.0f,
                0.0f, 0.0f, b, c,
                0.0f, 0.0f, -1.0f, 0.0f);
        }

        static [[nodiscard]] mat4 lookAt(const vec3<T> &pos, const vec3<T> &trg, const vec3<T> &up) noexcept
        {
            vec3<T> f = vec3<T>::normalize(trg - pos);
            vec3<T> s = vec3<T>::normalize(vec3<T>::cross_prod(f, up));
            vec3<T> u = vec3<T>::cross_prod(s, f);

            return mat4(
                s.x, s.y, s.z, -vec3<T>::dot_prod(s, pos),
                u.x, u.y, u.z, -vec3<T>::dot_prod(u, pos),
                -f.x, -f.y, -f.z, vec3<T>::dot_prod(f, pos),
                0.0f, 0.0f, 0.0f, 1.0f);
        }

        static [[nodiscard]] mat4 orthographic(float left, float right, float bottom, float top, float nearPlane, float farPlane) noexcept
        {
            const float w = right - left;
            const float h = top - bottom;
            const float d = farPlane - nearPlane;

            return mat4(
                2.0f / w, 0.0f, 0.0f, -(right + left) / w,
                0.0f, 2.0f / h, 0.0f, -(top + bottom) / h,
                0.0f, 0.0f, -2.0f / d, -(farPlane + nearPlane) / d,
                0.0f, 0.0f, 0.0f, 1.0f);
        }
    };

}