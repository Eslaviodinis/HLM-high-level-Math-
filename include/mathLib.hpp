#pragma once

#include "linear/vector/vec2.hpp"
#include "linear/vector/vec3.hpp"
#include "linear/vector/vec4.hpp"
#include "linear/matrix/mat2.hpp"
#include "linear/matrix/mat3.hpp"
#include "linear/matrix/mat4.hpp"

#include <cstdint>

namespace math
{
    
    typedef vec2<float> float2;
    typedef vec2<double> double2;
    typedef vec2<int> int2;
    typedef vec2<int64_t> long2;
    typedef vec2<int16_t> short2;
    typedef vec2<uint32_t> uint2;
    typedef vec2<uint64_t> ulong2;
    typedef vec2<uint16_t> ushort2;

    typedef vec3<float> float3;
    typedef vec3<double> double3;
    typedef vec3<int> int3;
    typedef vec3<int64_t> long3;
    typedef vec3<int16_t> short3;
    typedef vec3<uint32_t> uint3;
    typedef vec3<uint64_t> ulong3;
    typedef vec3<uint16_t> ushort3;

    typedef vec4<float> float4;
    typedef vec4<double> double4;
    typedef vec4<int> int4;
    typedef vec4<int64_t> long4;
    typedef vec4<int16_t> short4;
    typedef vec4<uint32_t> uint4;
    typedef vec4<uint64_t> ulong4;
    typedef vec4<uint16_t> ushort4;

    typedef mat2<float> float2x2;
    typedef mat2<double> double2x2;
    typedef mat2<int> int2x2;
    typedef mat2<int64_t> long2x2;
    typedef mat2<int16_t> short2x2;
    typedef mat2<uint32_t> uint2x2;
    typedef mat2<uint64_t> ulong2x2;
    typedef mat2<uint16_t> ushort2x2;

    typedef mat3<float> float3x3;
    typedef mat3<double> double3x3;
    typedef mat3<int> int3x3;
    typedef mat3<int64_t> long3x3;
    typedef mat3<int16_t> short3x3;
    typedef mat3<uint32_t> uint3x3;
    typedef mat3<uint64_t> ulong3x3;
    typedef mat3<uint16_t> ushort3x3;

    typedef mat4<float> float4x4;
    typedef mat4<double> double4x4;
    typedef mat4<int> int4x4;
    typedef mat4<int64_t> long4x4;
    typedef mat4<int16_t> short4x4;
    typedef mat4<uint32_t> uint4x4;
    typedef mat4<uint64_t> ulong4x4;
    typedef mat4<uint16_t> ushort4x4;

}