#include "Account.hpp"
#include <ostream>

#define INT_MAX 2147483647

int Account::accountCounter = 0;

Account::Account(void) :
	id(accountCounter++),
	value(0),
	debtValue(0)
{
}

Account::Account(int id, int value, int debtValue) :
	id(id),
	value(value),
	debtValue(debtValue)
{
}

Account::Account(const Account& other) :
	id(other.id),
	value(other.value),
	debtValue(other.debtValue)
{
	*this = other;
}

Account& Account::operator = (const Account& other)
{
	if (this != &other)
	{
		value = other.value;
		debtValue = other.debtValue;
	}
	return (*this);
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

int Account::getDebtValue(void) const
{
	return (debtValue);
}

std::ostream& operator<<(std::ostream& p_os, const Account& p_account)
{
	p_os << "[" << p_account.getId() << "] - ";
	p_os << "value : " << p_account.getValue() << " - debt : " << p_account.getDebtValue() << "\n";
	return (p_os);
}