#include "Account.hpp"
#include <ostream>

int Account::accountCounter = 0;

Account::Account(void) :
	id(accountCounter++),
	value(0)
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

void Account::setValue(int amount)
{
	long sold = value + amount;

	if (amount < 0)
		return ;

	if (amount > 2147483647 || sold > 2147483647)
	{
		std::cout << "Declined transaction: limit reached" << std::endl;
		return ;
	}
	value = amount;
}

void Account::setDebtValue(int amount)
{
	debtValue = amount;
}

int Account::getDebtValue(void) const
{
	return (debtValue);
}

std::ostream& operator<<(std::ostream& p_os, const Account& p_account)
{
	p_os << "[" << p_account.getId() << "] - [" << p_account.getValue() << "]\n";
	return (p_os);
}