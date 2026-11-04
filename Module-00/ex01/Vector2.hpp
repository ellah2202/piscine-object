#include <iostream>

class Vector2
{
private:
    float x;
    float y;

public:
    Vector2(void);
    Vector2(const Vector2& other);
    Vector2& operator=(const Vector2& other);
    ~Vector2(void);

    void read(std::ostream& os) const;
};

std::ostream& operator>>(std::ostream& os,const Vector2& p_vector);
