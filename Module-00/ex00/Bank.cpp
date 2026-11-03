#include "Bank.hpp"
#include "Account.hpp"
#include <iostream>

Bank::Bank(void) :
	liquidity(0)
{
}

Bank::~Bank(void)
{
	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		delete *it;
	}
	clientAccounts.clear();
}

int Bank::createAccount(void)
{
	Account* account = new Account();
	clientAccounts.push_back(account);
	return (account->getId());
}

bool Bank::deleteAccount(int id)
{
	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			if ((*it)->getDebtValue() > 0)
			{
				std::cout << "Transaction declined : another loan in progress" << std::endl;
				return (false);
			}
			delete *it;
			clientAccounts.erase(it);
			return (true);
		}
	}
	return (false);
}

bool Bank::deposit(int id, int amount)
{
	if (amount <= 0)
		return (false);

	int fee = amount * 0.05;
	int credit = amount - fee;

	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			int newValue = 2147483647 - (*it)->getValue();
			if (newValue == 0 || newValue < amount)
			{
				std::cout << "Transaction declined : limit reached"
				        << std::endl;
				return (false);
			}
			(*it)->setValue(newValue);
			liquidity += fee;
			return (true);
		}
	}
	return (false);
}

bool Bank::giveLoan(int id, int amount)
{
	if (amount <= 0)
		return (false);
	if (liquidity < amount)
	{
		std::cout << "Transaction declined : Not enough liquidity" << std::endl;
		return (false);	
	}
	int credit = amount - (amount * 0.05);
	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			if ((*it)->getDebtValue() > 0)
			{
				std::cout << "Transaction declined : another loan in progress" << std::endl;
				return (false);
			}
			int newValue = 2147483647 - (*it)->getValue();
			if (newValue == 0 || newValue < credit)
			{
				std::cout << "Transaction declined : limit reached" << std::endl;
				return (false);
			}
			(*it)->setValue((*it)->getValue() + credit);
			(*it)->setDebtValue(amount);
			liquidity -= amount;
			return (true);
		}
	}
	return (false);
}

bool Bank::repayLoan(int id, int amount)
{
	if (amount <= 0)
		return (false);
	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			if ((*it)->getValue() < amount)
			{
				std::cout << "Transaction declined : Not enough funds"
				          << std::endl;
				return (false);
			}
			if ((*it)->getDebtValue() - amount < 0)
			{
				std::cout << "Transaction declined : Repayment amount exceeds debt"
				          << std::endl;
				return (false);
			}
			(*it)->setValue((*it)->getValue() - amount);
			(*it)->setDebtValue((*it)->getDebtValue() - amount);
			liquidity += amount;
			return (true);
		}
	}
	return (false);
}

int Bank::getLiquidity(void) const
{
	return (liquidity);
}

const Account* Bank::getAccount(int id) const
{
	for (std::vector<Account*>::const_iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
			return (*it);
	}
	return (0);
}

void Bank::print(std::ostream& p_os) const
{
	p_os << "Bank informations :" << std::endl;
	p_os << "Liquidity : " << liquidity << std::endl;
	for (std::vector<Account*>::const_iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		p_os << *(*it);
	}
}

std::ostream& operator<<(std::ostream& p_os, const Bank& p_bank)
{
	p_bank.print(p_os);
	return (p_os);
}

Bank::Bank(int initialLiquidity) :
	liquidity(initialLiquidity)
{
}

bool Bank::cashOut(int id, int amount)
{
	if (amount <= 0)
		return (false);

	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			if ((*it)->getValue() < amount)
			{
				std::cout << "Transaction declined: Not enough funds"
				          << std::endl;
				return (false);
			}
			(*it)->setValue((*it)->getValue() - amount);
			liquidity -= amount;
			return (true);
		}
	}
	return (false);
}
