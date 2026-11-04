#include <iostream>

struct Vector2
{
    float x;
    float y;

    Vector2(void);
    Vector2(float x, float y);
    Vector2(const Vector2& other);
    Vector2& operator=(const Vector2& other);
    ~Vector2(void);
};

