#pragma once

#include <cassert>
#include <cmath>
#include "Vector3.h"

namespace MathClasses 
{

	class Matrix3 
    {
	public:
		union {
			struct {
				    float m1, m2, m3;
				    float m4, m5, m6;
				    float m7, m8, m9;
			       };
			    float data[9];
			    float mm[3][3];
		      };

		Matrix3()
			: m1(0), m2(0), m3(0),
			  m4(0), m5(0), m6(0),
			  m7(0), m8(0), m9(0) {}

		Matrix3(float a1, float a2, float a3,
				float b1, float b2, float b3,
				float c1, float c2, float c3)
			: m1(a1), m2(a2), m3(a3),
			  m4(b1), m5(b2), m6(b3),
			  m7(c1), m8(c2), m9(c3) {}

		Matrix3(const float* values)
        {
			for (int i = 0; i < 9; ++i)
				data[i] = values[i];
		}

		static Matrix3 MakeIdentity() 
        {
			return Matrix3
            (
				1.f, 0.f, 0.f,
				0.f, 1.f, 0.f,
				0.f, 0.f, 1.f
			);
		}

		static Matrix3 MakeTranslation(float x, float y, float w = 1.0f)
        {
			return Matrix3
            (
				1, 0, 0,
				0, 1, 0,
				x, y, w
			);
		}

		static Matrix3 MakeTranslation(const Vector3& v) 
        {
			return MakeTranslation(v.x, v.y, v.z);
		}

		static Matrix3 MakeRotateX(float radians)
        {
			float cosA = std::cos(radians);
			float sinA = std::sin(radians);
			return Matrix3
            (
				1,    0,     0,
				0, cosA,  sinA,
				0, -sinA, cosA
			);
		}

		static Matrix3 MakeRotateY(float radians)
        {
			float cosA = std::cos(radians);
			float sinA = std::sin(radians);
			return Matrix3
            (
				cosA, 0, -sinA,
				0,    1, 0,
				sinA, 0, cosA
			);
		}

		static Matrix3 MakeRotateZ(float radians)
        {
			float cosA = std::cos(radians);
			float sinA = std::sin(radians);
			return Matrix3
            (
				cosA, sinA, 0,
				-sinA, cosA, 0,
				0,    0,    1
			);
		}

		static Matrix3 MakeEuler(float xRadians, float yRadians, float zRadians) 
        {
			return MakeRotateZ(zRadians) * MakeRotateY(yRadians) * MakeRotateX(xRadians);
		}

		static Matrix3 MakeEuler(const Vector3& euler)
        {
			return MakeEuler(euler.x, euler.y, euler.z);
		}

		static Matrix3 MakeScale(float x, float y) 
        {
			return Matrix3
            (
				x, 0, 0,
				0, y, 0,
				0, 0, 1
			);
		}

		static Matrix3 MakeScale(float x, float y, float z) 
        {
			return Matrix3
            (
				x, 0, 0,
				0, y, 0,
				0, 0, z
			);
		}

		static Matrix3 MakeScale(const Vector3& v)
        {
			return MakeScale(v.x, v.y, v.z);
		}

		Matrix3 operator*(const Matrix3& rhs) const
        {
			return Matrix3
            (
				m1 * rhs.m1 + m2 * rhs.m4 + m3 * rhs.m7,
				m1 * rhs.m2 + m2 * rhs.m5 + m3 * rhs.m8,
				m1 * rhs.m3 + m2 * rhs.m6 + m3 * rhs.m9,

				m4 * rhs.m1 + m5 * rhs.m4 + m6 * rhs.m7,
				m4 * rhs.m2 + m5 * rhs.m5 + m6 * rhs.m8,
				m4 * rhs.m3 + m5 * rhs.m6 + m6 * rhs.m9,

				m7 * rhs.m1 + m8 * rhs.m4 + m9 * rhs.m7,
				m7 * rhs.m2 + m8 * rhs.m5 + m9 * rhs.m8,
				m7 * rhs.m3 + m8 * rhs.m6 + m9 * rhs.m9
			);
		}

		Matrix3& operator*=(const Matrix3& rhs) 
        {
			*this = *this * rhs;
			return *this;
		}

		Vector3 operator*(const Vector3& v) const 
        {
			return Vector3
            (
				m1 * v.x + m2 * v.y + m3 * v.z,
				m4 * v.x + m5 * v.y + m6 * v.z,
				m7 * v.x + m8 * v.y + m9 * v.z
			);
		}

		float& operator[](int index) 
        {
			assert(index >= 0 && index < 9);
			return data[index];
		}

		const float& operator[](int index) const 
        {
			assert(index >= 0 && index < 9);
			return data[index];
		}

		bool operator==(const Matrix3& rhs) const 
        {
			for (int i = 0; i < 9; ++i)
				if (data[i] != rhs.data[i])
					return false;
			return true;
		}

		bool operator!=(const Matrix3& rhs) const 
        {
			return !(*this == rhs);
		}
	};

} 
