#include "Bank.hpp"
#include "Account.hpp"
#include <iostream>

#define INT_MAX 2147483647
#define FEE 5
#define ERR_NOT_ENOUGH_FUND "\n 🏦 Transaction declined: Not enough funds\n\n"
#define ERR_ANOTHER_LOAN "\n 🏦 Transaction declined : another loan in progress\n\n"
#define ERR_LIMIT_REACHED "\n 🏦 Transaction declined : limit reached\n\n"
#define ERR_TRANSACTION_DECLINED "\n 🏦 Transaction declined\n\n"
#define ERR_ACCOUNT_NOT_FOUND "\n 🏦 Account not found\n\n"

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

static int getFee(int amount)
{
	double fee = amount * FEE / 100.0;
	return static_cast<int>(fee);
}

static bool isOverflow(int a, int b)
{
	if (a < 0 || b < 0 || a > INT_MAX || b > INT_MAX)
		return (true);
	if (a > 0 && b > 0 && a > INT_MAX - b)
		return (true);
	return (false);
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
				std::cout << ERR_ANOTHER_LOAN;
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

	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			if (isOverflow((*it)->getValue(), (amount - getFee(amount))) 
				|| isOverflow(liquidity, getFee(amount)) )
			{
				std::cout << ERR_LIMIT_REACHED;
				return (false);
			}
			**it = Account((*it)->getId(), (*it)->getValue() + (amount - getFee(amount)), (*it)->getDebtValue());
			liquidity += getFee(amount);
			return (true);
		}
	}
	return (false);
}

bool Bank::giveLoan(int id, int amount)
{
	if (amount <= 0 || amount > INT_MAX || liquidity < amount)
		return (false);
	for (std::vector<Account*>::iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
		{
			if ((*it)->getDebtValue() > 0)
			{
				std::cout << ERR_ANOTHER_LOAN;
				return (false);
			}
			if (isOverflow(amount - getFee(amount), (*it)->getValue()) || isOverflow(getFee(amount), liquidity))
			{
				std::cout << ERR_LIMIT_REACHED;
				return (false);
			}
			**it = Account((*it)->getId(), (*it)->getValue() + (amount - getFee(amount)), amount);
			liquidity -= amount;
			liquidity += getFee(amount);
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
			if ((*it)->getValue() < amount || (*it)->getDebtValue() < amount || isOverflow(liquidity, amount))
			{
				std::cout << ERR_TRANSACTION_DECLINED;
				return (false);
			}
			**it = Account((*it)->getId(), (*it)->getValue() - amount, (*it)->getDebtValue() - amount);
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

const Account &Bank::getAccount(int id) const
{
	for (std::vector<Account*>::const_iterator it = clientAccounts.begin();
	     it != clientAccounts.end(); ++it)
	{
		if ((*it)->getId() == id)
			return (**it);
	}
	throw std::runtime_error(ERR_ACCOUNT_NOT_FOUND);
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
				std::cout << ERR_NOT_ENOUGH_FUND;
				return (false);
			}
			**it = Account((*it)->getId(), (*it)->getValue() - amount, (*it)->getDebtValue());
			return (true);
		}
	}
	return (false);
}
