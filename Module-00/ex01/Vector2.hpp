#include <iostream>

class Vector2
{
private:
    

public:
    Vector2();
    Vector2(const Vector2& other);
    Vector2& operator=(const Vector2& other);
    ~Vector2();

    void read(std::ostream& os) const;
};

std::ostream& operator>>(std::ostream& os,const Vector2& p_vector);
