#pragma once
#include <cmath>
namespace MathClasses
{
    struct Vector3 {
        float x, y, z;

        Vector3() : x(0), y(0), z(0) {}
        Vector3(float x, float y, float z) : x(x), y(y), z(z) {}

        Vector3 operator+(const Vector3& rhs) const 
        {
            return Vector3(x + rhs.x, y + rhs.y, z + rhs.z);
        }

        Vector3 operator-(const Vector3& rhs) const 
        {
            return Vector3(x - rhs.x, y - rhs.y, z - rhs.z);
        }

        Vector3 operator*(float scalar) const 
        {
            return Vector3(x * scalar, y * scalar, z * scalar);
        }

        Vector3 operator/(float scalar) const 
        {
            return Vector3(x / scalar, y / scalar, z / scalar);
        }

        float Dot(const Vector3& rhs) const 
        {
            return x * rhs.x + y * rhs.y + z * rhs.z;
        }

        Vector3 Cross(const Vector3& rhs) const 
        {
            return Vector3(
                y * rhs.z - z * rhs.y,
                z * rhs.x - x * rhs.z,
                x * rhs.y - y * rhs.x
            );
        }

        float Length() const
        {
            return sqrtf(x * x + y * y + z * z);
        }

        Vector3 Normalize() const 
        {
            float len = Length();
            if (len == 0) return Vector3(0, 0, 0);
            return *this / len;
        }
    };

}