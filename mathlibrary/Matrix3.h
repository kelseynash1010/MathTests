#pragma once
#include <cassert>
namespace MathClasses
{


    class Matrix3 {
    public:
        union {
            float data[9];
            float m[3][3];
        };

        Matrix3() {
            for (int i = 0; i < 9; ++i)
                data[i] = (i % 4 == 0) ? 1.0f : 0.0f;
        }

        Matrix3(const float* values) {
            for (int i = 0; i < 9; ++i)
                data[i] = values[i];
        }

        float& operator[](int index) {
            assert(index >= 0 && index < 9);
            return data[index];
        }

        const float& operator[](int index) const {
            assert(index >= 0 && index < 9);
            return data[index];
        }

        Matrix3 operator*(const Matrix3& rhs) const {
            Matrix3 result;
            for (int row = 0; row < 3; ++row)
                for (int col = 0; col < 3; ++col)
                    result.m[row][col] =
                    m[row][0] * rhs.m[0][col] +
                    m[row][1] * rhs.m[1][col] +
                    m[row][2] * rhs.m[2][col];
            return result;
        }
    };
}


