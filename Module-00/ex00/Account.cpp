#include "Account.hpp"

Account::accountCounter = 0;

Account::Account(void) : 
    id(accountCounter++),
    value(0)
{
}

Account::Account(const Account& other)
{
    (void)other;
}

Account& Account::operator=(const Account& other)
{
    if (this != &other)
    {
        this->id = other.id;
        this->value = other.value;
    }
    return *this;
}

Account::~Account(void)
{
}

int Account::getId(void) const 
{
    return (id);
}

int Account::getValue(void) const
{
    return (value);
}

int setValue(int newValue)
{
    value = newValue;
    return (value);
}
