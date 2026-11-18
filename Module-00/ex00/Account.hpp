#ifndef ACCOUNT_HPP
# define ACCOUNT_HPP

#include "Bank.hpp"
#include <iostream>

class Bank;

class Account
{
private:
	int             id;
	int             value;
	int			 	debtValue;
	static int      accountCounter;

	
public:
	Account(void);
	Account(int id, int value, int debtValue);
	Account(const Account& other);
	Account& operator = (const Account& other);
	~Account(void);

	int             getId(void) const;
	int             getValue(void) const;
	int			 	getDebtValue(void) const;
};

std::ostream& operator << (std::ostream& p_os, const Account& p_account);

#endif
