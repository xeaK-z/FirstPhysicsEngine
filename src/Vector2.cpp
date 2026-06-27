#include "../includes/Vector2.hpp"
#include <iostream>

// Apparantly it is more efficient to do a member initialiser list
// Rather than creating normal constructors

Vector2::Vector2(double x, double y)
    : x(x), y(y)
    {}