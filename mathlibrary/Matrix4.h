#pragma once
#include <cmath>
#include "Vector3.h"
#include "Vector4.h"

namespace MathClasses 
{

	struct Matrix4 
    {

		float m1, m2, m3, m4;
		float m5, m6, m7, m8;
		float m9, m10, m11, m12;
		float m13, m14, m15, m16;

		Matrix4()
			: m1(0), m2(0), m3(0), m4(0),
			  m5(0), m6(0), m7(0), m8(0),
			  m9(0), m10(0), m11(0), m12(0),
			  m13(0), m14(0), m15(0), m16(0) {}

		Matrix4(float _m1, float _m2, float _m3, float _m4,
				float _m5, float _m6, float _m7, float _m8,
				float _m9, float _m10, float _m11, float _m12,
				float _m13, float _m14, float _m15, float _m16)
			: m1(_m1), m2(_m2), m3(_m3), m4(_m4),
			  m5(_m5), m6(_m6), m7(_m7), m8(_m8),
			  m9(_m9), m10(_m10), m11(_m11), m12(_m12),
			  m13(_m13), m14(_m14), m15(_m15), m16(_m16) {}

		Matrix4(const float* ptr)
			: m1(ptr[0]), m2(ptr[1]), m3(ptr[2]), m4(ptr[3]),
			  m5(ptr[4]), m6(ptr[5]), m7(ptr[6]), m8(ptr[7]),
			  m9(ptr[8]), m10(ptr[9]), m11(ptr[10]), m12(ptr[11]),
			  m13(ptr[12]), m14(ptr[13]), m15(ptr[14]), m16(ptr[15]) {}

		bool operator==(const Matrix4& o) const 
        {
			return m1 == o.m1 && m2 == o.m2 && m3 == o.m3 && m4 == o.m4 &&
				   m5 == o.m5 && m6 == o.m6 && m7 == o.m7 && m8 == o.m8 &&
				   m9 == o.m9 && m10 == o.m10 && m11 == o.m11 && m12 == o.m12 &&
				   m13 == o.m13 && m14 == o.m14 && m15 == o.m15 && m16 == o.m16;
		}
		bool operator!=(const Matrix4& o) const
        {
			return !(*this == o);
		}

		static Matrix4 MakeIdentity() 
        {
			return Matrix4
            (
				1, 0, 0, 0,
				0, 1, 0, 0,
				0, 0, 1, 0,
				0, 0, 0, 1
			);
		}

		static Matrix4 MakeTranslation(float x, float y, float z) 
        {
			return Matrix4
            (
				1, 0, 0, 0,
				0, 1, 0, 0,
				0, 0, 1, 0,
				x, y, z, 1
			);
		}
		static Matrix4 MakeTranslation(const Vector3& v)
        {
			return MakeTranslation(v.x, v.y, v.z);
		}

		static Matrix4 MakeRotateX(float radians)
        {
			float c = std::cos(radians);
			float s = std::sin(radians);
			return Matrix4
            (
				1, 0, 0, 0,
				0, c, s, 0,
				0, -s, c, 0,
				0, 0, 0, 1
			);
		}
		static Matrix4 MakeRotateY(float radians) 
        {
			float c = std::cos(radians);
			float s = std::sin(radians);
			return Matrix4
            (
				c, 0, -s, 0,
				0, 1, 0, 0,
				s, 0, c, 0,
				0, 0, 0, 1
			);
		}
		static Matrix4 MakeRotateZ(float radians) 
        {
			float c = std::cos(radians);
			float s = std::sin(radians);
			return Matrix4
            (
				c, s, 0, 0,
				-s, c, 0, 0,
				0, 0, 1, 0,
				0, 0, 0, 1
			);
		}

		static Matrix4 MakeEuler(const Vector3& v) 
        {
			return MakeEuler(v.x, v.y, v.z);
		}
		static Matrix4 MakeEuler(float x, float y, float z) 
        {
			return MakeRotateZ(z) * MakeRotateY(y) * MakeRotateX(x);
		}

		static Matrix4 MakeScale(float sx, float sy, float sz) 
        {
			return Matrix4
            (
				sx, 0, 0, 0,
				0, sy, 0, 0,
				0, 0, sz, 0,
				0, 0, 0, 1
			);
		}
		static Matrix4 MakeScale(const Vector3& v) 
        {
			return MakeScale(v.x, v.y, v.z);
		}

		Matrix4 operator*(const Matrix4& o) const 
         {
	        Matrix4 r;
	        r.m1  = m1 * o.m1 + m2 * o.m5 + m3 * o.m9  + m4 * o.m13;
	        r.m2  = m1 * o.m2 + m2 * o.m6 + m3 * o.m10 + m4 * o.m14;
	        r.m3  = m1 * o.m3 + m2 * o.m7 + m3 * o.m11 + m4 * o.m15;
	        r.m4  = m1 * o.m4 + m2 * o.m8 + m3 * o.m12 + m4 * o.m16;

	        r.m5  = m5 * o.m1 + m6 * o.m5 + m7 * o.m9  + m8 * o.m13;
	        r.m6  = m5 * o.m2 + m6 * o.m6 + m7 * o.m10 + m8 * o.m14;
	        r.m7  = m5 * o.m3 + m6 * o.m7 + m7 * o.m11 + m8 * o.m15;
	        r.m8  = m5 * o.m4 + m6 * o.m8 + m7 * o.m12 + m8 * o.m16;

	        r.m9  = m9 * o.m1 + m10 * o.m5 + m11 * o.m9  + m12 * o.m13;
	        r.m10 = m9 * o.m2 + m10 * o.m6 + m11 * o.m10 + m12 * o.m14;
	        r.m11 = m9 * o.m3 + m10 * o.m7 + m11 * o.m11 + m12 * o.m15;
	        r.m12 = m9 * o.m4 + m10 * o.m8 + m11 * o.m12 + m12 * o.m16;

	        r.m13 = m13 * o.m1 + m14 * o.m5 + m15 * o.m9  + m16 * o.m13;
	        r.m14 = m13 * o.m2 + m14 * o.m6 + m15 * o.m10 + m16 * o.m14;
	        r.m15 = m13 * o.m3 + m14 * o.m7 + m15 * o.m11 + m16 * o.m15;
	        r.m16 = m13 * o.m4 + m14 * o.m8 + m15 * o.m12 + m16 * o.m16;

	    return r;
       }
     Vector4 operator*(const Vector4& v) const
		{
			return Vector4
            (
				m1 * v.x + m2 * v.y + m3 * v.z + m4 * v.w,
				m5 * v.x + m6 * v.y + m7 * v.z + m8 * v.w,
				m9 * v.x + m10 * v.y + m11 * v.z + m12 * v.w,
				m13 * v.x + m14 * v.y + m15 * v.z + m16 * v.w
			);
        }
