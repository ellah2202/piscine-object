#ifndef BANK_HPP
# define BANK_HPP

# include <vector>
# include <iostream>

class Account;

class Bank
{
private:
	int                 liquidity;
	std::vector<Account*> clientAccounts;

	Bank(const Bank& other);
	Bank& operator=(const Bank& other);

public:
	Bank(void);
	Bank(int initialLiquidity);
	~Bank(void);

	int                 createAccount(void);
	bool                deleteAccount(int id);
	bool                deposit(int id, int amount);
	bool				cashOut(int id, int amount);
	bool                giveLoan(int id, int amount);
	bool				repayLoan(int id, int amount);
	int                 getLiquidity(void) const;
	const Account*      getAccount(int id) const;
	void                print(std::ostream& p_os) const;
};

std::ostream& operator<<(std::ostream& p_os, const Bank& p_bank);

#endif
