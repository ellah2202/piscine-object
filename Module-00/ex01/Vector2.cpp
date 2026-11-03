#include "Vector2.hpp"

Vector2::Vector2()
{
}

Vector2::Vector2(const Vector2& other)
{
    (void)other;
}

Vector2& Vector2::operator=(const Vector2& other)
{
    if (this != &other)
    {
    }
    return *this;
}

Vector2::~Vector2()
{
}

void Vector2::read(std::ostream& os) const
{
    (void)os;
}

std::ostream& operator>>(std::ostream& os,const Vector2& p_vector)
{
    p_vector.read(os);
    return os;
}