
#include <iostream>
#include "Bank.hpp"
#include "Account.hpp"

static void pass(const char *label, bool expectation, bool reality)
{
	std::cout << "  " << label << " -> " 
			<< (expectation ==  reality ? "✅" : "❌")
			<< std::endl;
}

int main()
{
	try
	{
		
	}
	catch (...)
	{
		std::cerr << "Sowwy 🥺, something went wrong!" << std::endl;
		return (1);
	}
	return (0);
}
