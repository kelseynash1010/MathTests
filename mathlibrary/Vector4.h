#pragma once
#include <cmath>

namespace MathClasses 
{

	constexpr float MAX_FLOAT_DELTA = 0.0001f;

	struct Vector4 
	{
		float x{}, y{}, z{}, w{};

		Vector4() = default;
		Vector4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
	
		bool operator==(const Vector4& rhs) const 
		{
			return x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w;
		}
		bool operator!=(const Vector4& rhs) const
		{
			return !(*this == rhs);
		}

		Vector4 operator+(const Vector4& rhs) const 
		{ 
			return { x + rhs.x, y + rhs.y, z + rhs.z, w + rhs.w }; 
		}
		Vector4 operator-(const Vector4& rhs) const 
		{ 
			return { x - rhs.x, y - rhs.y, z - rhs.z, w - rhs.w }; 
		}
		Vector4& operator-=(const Vector4& rhs) 
		{ 
			x -= rhs.x; y -= rhs.y; z -= rhs.z; w -= rhs.w; return *this; 
		}

		Vector4 operator*(float scalar) const 
		{ 
			return { x * scalar, y * scalar, z * scalar, w * scalar };
		}
		Vector4& operator*=(float scalar)
		{ 
			x *= scalar; y *= scalar; z *= scalar; w *= scalar; return *this; 
		}

		Vector4 operator/(float scalar) const 
		{ 
			return { x / scalar, y / scalar, z / scalar, w / scalar }; 
		}
		Vector4& operator/=(float scalar) 
		{ 
			x /= scalar; y /= scalar; z /= scalar; w /= scalar; return *this; 
		}

		friend Vector4 operator*(float scalar, const Vector4& v)
		{
			return v * scalar; 
		}

		float Magnitude() const 
		{
			return std::sqrt(x * x + y * y + z * z + w * w); 
		}

		Vector4 Normalised() const 
		{
			float mag = Magnitude();
			return mag == 0 ? Vector4{} : *this / mag;
		}

		void Normalise() 
		{
			float mag = Magnitude();
			if (mag != 0) *this /= mag;
		}

		float Dot(const Vector4& rhs) const 
		{
			return x * rhs.x + y * rhs.y + z * rhs.z + w * rhs.w;
		}

		Vector4 Cross(const Vector4& rhs) const 
		{
			return 
			{
				y * rhs.z - z * rhs.y,
				z * rhs.x - x * rhs.z,
				x * rhs.y - y * rhs.x,
				0.0f
			};
		}
	};
}
