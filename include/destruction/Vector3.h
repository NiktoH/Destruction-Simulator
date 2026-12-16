#pragma once

namespace destruction
{
    class Vector3
    {
        public:
            double x;
            double y;
            double z;

            Vector3();

            Vector3(double x, double y, double z);

            double length() const;

            double lengthSquared() const;

            double dot(const Vector3& other) const;

            Vector3 cross(const Vector3& other) const;

            Vector3 normalized() const;

            Vector3 operator+(const Vector3& other) const;

            Vector3 operator-(const Vector3& other) const;

            Vector3 operator*(double scalar) const;

            Vector3 operator/(double scalar) const;

            Vector3& operator+=(const Vector3& other);

            Vector3& operator-=(const Vector3& other);

    };
}