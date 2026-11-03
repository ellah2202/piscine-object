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

	Account(const Account& other);
	Account& operator = (const Account& other);

public:
	Account(void);
	~Account(void);

	int             getId(void) const;
	int             getValue(void) const;
	void            setValue(int amount);
	int			 	getDebtValue(void) const;
	void 		  	setDebtValue(int amount);
};

std::ostream& operator<<(std::ostream& p_os, const Account& p_account);

#endif
