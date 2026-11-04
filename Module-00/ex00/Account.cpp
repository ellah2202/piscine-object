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

bool Account::setValue(int amount)
{
	if (amount < 0)
		return (false);

	long sold = value + amount;

	if (amount > INT_MAX || sold > INT_MAX)
	{
		std::cout << "Declined transaction: limit reached" << std::endl;
		return (false);
	}
	value = amount;
	return (true);
}

bool Account::setDebtValue(int amount)
{
	if (amount < 0)
		return (false);

	long sold = debtValue + amount;

	if (amount > INT_MAX || sold > INT_MAX)
	{
		std::cout << "Declined transaction: limit reached" << std::endl;
		return (false);
	}
	debtValue = amount;
	return (true);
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