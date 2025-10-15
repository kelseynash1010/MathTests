#pragma once
#include <cassert>

#include "Matrix3.h"
namespace MathClasses
{
    class Matrix4x4
    {
    public:
        union
        {
            float data[16];
            float m[4][4];
        };

        Matrix4x4()
        {
            for (int i = 0; i < 16; ++i)
                data[i] = (i % 5 == 0) ? 1.0f : 0.0f; // Identity
        }

        Matrix4x4(const float* values)
        {
            for (int i = 0; i < 16; ++i)
                data[i] = values[i];
        }

        float& operator[](int index)
        {
            assert(index >= 0 && index < 16);
            return data[index];
        }

        const float& operator[](int index) const
        {
            assert(index >= 0 && index < 16);
            return data[index];
        }

        Matrix4x4 operator*(const Matrix4x4& rhs) const
        {
            Matrix4x4 result;
            for (int row = 0; row < 4; ++row)
                for (int col = 0; col < 4; ++col)
                    result.m[row][col] =
                    m[row][0] * rhs.m[0][col] +
                    m[row][1] * rhs.m[1][col] +
                    m[row][2] * rhs.m[2][col] +
                    m[row][3] * rhs.m[3][col];
            return result;
        }
    };
}