#pragma once
#include <cmath>
#include <cassert>

namespace MathClasses
{
	struct Vector3 
    {
		float x{}, y{}, z{};

		
		Vector3() = default;
		Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

		
		Vector3 operator+(const Vector3& rhs) const 
        { 
            return { x + rhs.x, y + rhs.y, z + rhs.z }; 
        }
		    Vector3& operator+=(const Vector3& rhs) 
        {
            x += rhs.x; y += rhs.y; z += rhs.z; return *this; 
        }

		Vector3 operator-(const Vector3& rhs) const 
        { 
            return { x - rhs.x, y - rhs.y, z - rhs.z }; 
        }
		Vector3& operator-=(const Vector3& rhs) 
        {
            x -= rhs.x; y -= rhs.y; z -= rhs.z; return *this;
        }

		Vector3 operator*(float scalar) const 
        { 
            return { x * scalar, y * scalar, z * scalar }; 
        }
		Vector3& operator*=(float scalar) 
        { 
            x *= scalar; y *= scalar; z *= scalar; return *this;
        }

		Vector3 operator/(float scalar) const 
        {
			assert(scalar != 0.0f && "Division by zero");
			return { x / scalar, y / scalar, z / scalar };
		}
		Vector3& operator/=(float scalar) 
        {
			assert(scalar != 0.0f && "Division by zero");
			x /= scalar; y /= scalar; z /= scalar;
			return *this;
		}

		friend Vector3 operator*(float scalar, const Vector3& v) 
        {
			return v * scalar;
		}

		bool operator==(const Vector3& rhs) const 
        { 
            return x == rhs.x && y == rhs.y && z == rhs.z; 
        }
		bool operator!=(const Vector3& rhs) const 
        {
            return !(*this == rhs);
        }

		float Dot(const Vector3& rhs) const 
        {
			return x * rhs.x + y * rhs.y + z * rhs.z;
		}

		Vector3 Cross(const Vector3& rhs) const 
        {
			return 
            {
				y * rhs.z - z * rhs.y,
				z * rhs.x - x * rhs.z,
				x * rhs.y - y * rhs.x
			};
		}

		float Magnitude() const 
        { 
            return std::sqrt(x * x + y * y + z * z); 
        }

		Vector3 Normalised() const 
        {
			float len = Magnitude();
			return len == 0.0f ? Vector3{} : *this / len;
		}

		void Normalise() 
        {
			float len = Magnitude();
			if (len != 0.0f) *this /= len;
		}

		bool Equals(const Vector3& rhs) const
        {
			return *this == rhs;
		}
	};
}
