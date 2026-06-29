// A Vector in 2 dimensions
#pragma once

class Vector2{
    public:
        double x;
        double y;

       Vector2(double x=0, double y=0);

       // Operators
       Vector2 operator+(const Vector2& other) const;
       bool operator==(const Vector2& other) const;
       bool operator!=(const Vector2& other) const;
};