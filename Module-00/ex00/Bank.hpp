#include <iostream>
#include <vector>

class Bank
{

private:
	int liquidity;
	std::vector<Account *> clientAccounts;

	Bank() :
		liquidity(0)
	{
        
	}
};

std::ostream& operator << (std::ostream& p_os, const Bank& p_bank)
{
    p_os << "Bank informations : " << std::endl;
    p_os << "Liquidity : " << p_bank.liquidity << std::endl;
    for (auto &clientAccount : p_bank.clientAccounts)
    p_os << *clientAccount << std::endl;
    return (p_os);
}