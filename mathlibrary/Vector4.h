#pragma once
#include <cmath>
namespace MathClasses
{
	struct Vector4
	{
		float x, y, z, w;
		Vector4() : x(0), y(0), z(0), w(0) {}
		Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

		Vector4 operator+(const Vector4& rhs) const
		{
			return Vector4(x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w);
		}
		Vector4 operator-(const Vector4& rhs) const
		{
			return Vector4(x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w);
		}
		Vector4 operator*(float scalar)const
		{
			return Vector4(x * scalar, y * scalar, z * scalar, w * scalar);
		}
		Vector4 operator/(float scalar) const
		{
			return Vector4(x / scalar, y / scalar, z / scalar, w / scalar);
		}
		float Dot(const Vector4& rhs) const
		{
			return x * rhs.x + y * rhs.y + z * rhs.z + w * rhs.w;
		}
		float Length() const
		{
			return sqrtf(x * x + y * y + z * z + w * w);
		}
		Vector4 Normalize() const
		{
			float len = Length();
			if (len == 0) return Vector4(0, 0, 0, 0);
			return *this / len;
		}
	};
 }
