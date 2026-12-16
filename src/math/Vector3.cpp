#include "destruction/Vector3.h"

#include <cmath>
#include <stdexcept>

namespace destruction
{
    Vector3::Vector3()
    {
        x = 0.0;
        y = 0.0;
        z = 0.0;
    }

    Vector3::Vector3(double x, double y, double z)
    {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    double Vector3::lengthSquared() const
    {
        return x*x + y*y + z*z;
    }

    double Vector3::length() const
    {
        return std::sqrt(lengthSquared());
    }

    double Vector3::dot(const Vector3& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    Vector3 Vector3::cross(const Vector3& other) const
    {
        return Vector3(y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x);
    }

    Vector3 Vector3::normalized() const
    {
        double magnitude = length();

        if(magnitude == 0.0)
        {
            return Vector3();
        }

        return *this / magnitude;
    }

    Vector3 Vector3::operator+(const Vector3& other) const
    {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    Vector3 Vector3::operator-(const Vector3& other) const
    {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    Vector3 Vector3::operator*(double scalar) const
    {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    Vector3 Vector3::operator/(double scalar) const
    {
        if(scalar == 0.0)
        {
            throw std::invalid_argument("Division by zero!");
        }

        return Vector3(x / scalar, y / scalar, z / scalar);
    }

    Vector3& Vector3::operator+=(const Vector3& other)
    {
        x += other.x;
        y += other.y;
        z += other.z;

        return *this;
    }

    Vector3& Vector3::operator-=(const Vector3& other)
    {
        x -= other.x;
        y -= other.y;
        z -= other.z;

        return *this;
    }
}