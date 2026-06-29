#include "../includes/Vector2.hpp"
#include <iostream>

// Apparantly it is more efficient to do a member initialiser list
// Rather than creating normal constructors

Vector2::Vector2(double x, double y)
    : x(x), y(y)
    {}

// Operators
Vector2 Vector2::operator+(const Vector2& other) const {
        return Vector2(x+ other.x, y + other.y);
        }

bool Vector2::operator==(const Vector2& other) const{
    return(x == other.x && y == other.y); 
}

bool Vector2::operator!=(const Vector2& other) const{
    return(x != other.x || y != other.y); 
}