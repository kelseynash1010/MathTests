#pragma once
#include <cmath>
#include <cassert>

namespace MathClasses
{
	struct Vector2 
  {
		float x{}, y{};
	
		Vector2() = default;
		Vector2(float x, float y) : x(x), y(y) {}
		
		bool operator==(const Vector2& rhs) const 
    { 
  return x == rhs.x && y == rhs.y; 
    }
		bool operator!=(const Vector2& rhs) const 
    {
      return !(*this == rhs); 
    }
		bool Equals(const Vector2& rhs) const 
    {
	return *this == rhs;
    }

		Vector2 operator+(const Vector2& rhs) const 
    {
      return { x + rhs.x, y + rhs.y }; 
    }
		Vector2 operator-(const Vector2& rhs) const 
    { 
      return { x - rhs.x, y - rhs.y }; 
    }
		Vector2 operator*(float scalar) const
    { 
      return { x * scalar, y * scalar }; 
    }
		Vector2 operator/(float scalar) const 
    {
			assert(scalar != 0.0f && "Division by zero");
			return { x / scalar, y / scalar };
    }

		Vector2& operator+=(const Vector2& rhs) 
    { 
      x += rhs.x; y += rhs.y; return *this; 
    }
		Vector2& operator-=(const Vector2& rhs) 
    { 
      x -= rhs.x; y -= rhs.y; return *this; 
    }
		Vector2& operator*=(float scalar) 
    { 
      x *= scalar; y *= scalar; return *this; 
    }
		Vector2& operator/=(float scalar) 
    {
			assert(scalar != 0.0f && "Division by zero");
			x /= scalar; y /= scalar;
			return *this;
		}

		
		friend Vector2 operator*(float scalar, const Vector2& v) 
    {
			return v * scalar;
		}

		
		float Magnitude() const 
    { 
      return std::sqrt(x * x + y * y); 
    }

		Vector2 Normalised() const
    {
			float len = Magnitude();
			return len == 0.0f ? Vector2{} : *this / len;
		}

		void Normalise() 
    {
			float len = Magnitude();
			if (len != 0.0f) *this /= len;
		}

		float Dot(const Vector2& rhs) const 
    { 
      return x * rhs.x + y * rhs.y;
    }

	
		operator float* ()
    { 
      return &x;
    }
		operator const float* () const
    { 
      return &x; 
    }
	};
}
