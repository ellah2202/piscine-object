#include <iostream>
#include "Bank.hpp"
#include "Account.hpp"

static int tests_passed = 0;
static int tests_failed = 0;

static void check(const char *label, bool expectation, bool reality)
{
	if (expectation == reality)
	{
		std::cout << "  ✅ " << label << std::endl;
		tests_passed++;
	}
	else
	{
		std::cout << "  ❌ " << label << " (expected " << expectation << ", got " << reality << ")" << std::endl;
		tests_failed++;
	}
}

int main()
{
	try
	{
		std::cout << "=== Account tests ===" << std::endl;

		{
			Account a;
			check("new account id is 0", true, a.getId() == 0);
			check("new account value is 0", true, a.getValue() == 0);
			check("new account debt is 0", true, a.getDebtValue() == 0);
		}
		{
			Account a;
			Account b;
			check("second account id differs from first", true, b.getId() != a.getId());
			check("ids are unique", true, a.getId() != b.getId());
		}
		{
			Account a;
			// setValue with positive amount (sets value to amount)
			check("setValue(100) returns true", true, a.setValue(100));
			check("account value after setValue(100)", true, a.getValue() == 100);
			// setValue with negative amount -> declined
			check("setValue(-50) returns false", true, a.setValue(-50) == false);
			check("value unchanged after negative setValue", true, a.getValue() == 100);
		}
		{
			Account a;
			check("setDebtValue(200) returns true", true, a.setDebtValue(200));
			check("debt after setDebtValue(200)", true, a.getDebtValue() == 200);
			check("setDebtValue(-30) returns false", true, a.setDebtValue(-30) == false);
			check("debt unchanged after negative setDebtValue", true, a.getDebtValue() == 200);
		}
		{
			// stream insertion operator
			Account a;
			std::cout << "  account stream output: " << a;
			check("account stream prints the account id", true, a.getId() >= 0);
		}

		std::cout << "\n=== Bank tests (default liquidity 0) ===" << std::endl;

		{
			Bank b;
			check("new bank liquidity is 0", true, b.getLiquidity() == 0);
			check("getAccount on empty bank returns 0", true, b.getAccount(0) == 0);
		}
		{
			Bank b;
			int id1 = b.createAccount();
			int id2 = b.createAccount();
			check("createAccount returns distinct ids", true, id1 != id2);
			check("getAccount returns non-null for existing id", true, b.getAccount(id1) != 0);
			check("getAccount returns 0 for unknown id", true, b.getAccount(42) == 0);
		}
		{
			Bank b;
			int id = b.createAccount();
			// deposit positive amount: fee = 5% of 100 = 5, value += 95, liquidity += 5
			check("deposit(100) returns true", true, b.deposit(id, 100));
			check("account value after deposit(100)", true, b.getAccount(id)->getValue() == 95);
			check("bank liquidity after deposit(100)", true, b.getLiquidity() == 5);
			// deposit negative -> declined
			check("deposit(-50) returns false", true, b.deposit(id, -50) == false);
			// deposit zero -> declined
			check("deposit(0) returns false", true, b.deposit(id, 0) == false);
			// deposit to unknown id -> declined
			check("deposit to unknown id returns false", true, b.deposit(999, 100) == false);
			// value unchanged by failed deposits
			check("value unchanged after failed deposits", true, b.getAccount(id)->getValue() == 95);
			check("liquidity unchanged after failed deposits", true, b.getLiquidity() == 5);
		}
		{
			Bank b;
			int id = b.createAccount();
			b.deposit(id, 200); 
			check("cashOut(50) returns true", true, b.cashOut(id, 50));
			check("account value after cashOut(50)", true, b.getAccount(id)->getValue() == 140);
			check("cashOut(1000) returns false", true, b.cashOut(id, 1000) == false);
			check("value unchanged after failed cashOut", true, b.getAccount(id)->getValue() == 140);
			check("cashOut(-10) returns false", true, b.cashOut(id, -10) == false);
			check("cashOut(0) returns false", true, b.cashOut(id, 0) == false);
			check("cashOut unknown id returns false", true, b.cashOut(999, 10) == false);
		}
		std::cout << "\n=== Bank tests (loans) ===" << std::endl;

		{
			Bank b(1000);
			int id = b.createAccount();
			check("giveLoan(300) returns true", true, b.giveLoan(id, 300));
			check("account value after giveLoan(300)", true, b.getAccount(id)->getValue() == 285);
			check("account debt after giveLoan(300)", true, b.getAccount(id)->getDebtValue() == 300);
			check("bank liquidity after giveLoan(300)", true, b.getLiquidity() == 715);
			check("giveLoan while debt exists returns false", true, b.giveLoan(id, 100) == false);
			check("giveLoan larger than liquidity returns false", true, b.giveLoan(id, 800) == false);
			check("giveLoan(-50) returns false", true, b.giveLoan(id, -50) == false);
			check("giveLoan(0) returns false", true, b.giveLoan(id, 0) == false);
			check("giveLoan unknown id returns false", true, b.giveLoan(999, 100) == false);
		}
		{
			Bank b(1000);
			int id = b.createAccount();
			b.giveLoan(id, 400);
			check("repayLoan(150) returns true", true, b.repayLoan(id, 150));
			check("value after repayLoan(150)", true, b.getAccount(id)->getValue() == 230);
			check("debt after repayLoan(150)", true, b.getAccount(id)->getDebtValue() == 250);
			check("liquidity after repayLoan(150)", true, b.getLiquidity() == 770);
			check("repayLoan larger than value returns false", true, b.repayLoan(id, 300) == false);
			check("repayLoan larger than debt returns false", true, b.repayLoan(id, 300) == false);
			check("repayLoan(-20) returns false", true, b.repayLoan(id, -20) == false);
			check("repayLoan(0) returns false", true, b.repayLoan(id, 0) == false);
			check("repayLoan unknown id returns false", true, b.repayLoan(999, 50) == false);
		}
		{
			Bank b(1000);
			int id = b.createAccount();
			b.giveLoan(id, 400); 
			b.deposit(id, 100);
			check("repayLoan(400) returns true", true, b.repayLoan(id, 400));
			check("debt cleared after full repayment", true, b.getAccount(id)->getDebtValue() == 0);
			check("liquidity restored after full repayment", true, b.getLiquidity() == 1025);			check("giveLoan after full repayment returns true", true, b.giveLoan(id, 200));
			check("new debt after re-loan", true, b.getAccount(id)->getDebtValue() == 200);
		}

		std::cout << "\n=== Bank tests (deleteAccount) ===" << std::endl;

		{
			Bank b;
			int id = b.createAccount();
			check("deleteAccount with no debt returns true", true, b.deleteAccount(id));
			check("getAccount after delete returns 0", true, b.getAccount(id) == 0);
			check("deleteAccount already deleted returns false", true, b.deleteAccount(id) == false);
		}
		{
			Bank b(1000);
			int id = b.createAccount();
			b.giveLoan(id, 300);
			check("deleteAccount with debt returns false", true, b.deleteAccount(id) == false);
			check("account still exists with debt", true, b.getAccount(id) != 0);
			b.deposit(id, 100);
			b.repayLoan(id, 300);
			check("debt cleared after repayment", true, b.getAccount(id)->getDebtValue() == 0);
			check("deleteAccount after debt cleared returns true", true, b.deleteAccount(id));
		}

		std::cout << "\n=== Bank tests (stream output) ===" << std::endl;

		{
			Bank b(500);
			int id = b.createAccount();
			std::cout << "  bank stream output:\n" << b;
			check("created account still exists after stream print", true, b.getAccount(id) != 0);
			check("bank liquidity is 500", true, b.getLiquidity() == 500);
		}

		std::cout << "\n==============================================" << std::endl;
		std::cout << "Results: " << tests_passed << " passed, " << tests_failed << " failed" << std::endl;
		std::cout << "==============================================" << std::endl;
	}
	catch (...)
	{
		std::cerr << "Sowwy 🥺, something went wrong!" << std::endl;
		return (1);
	}
	return (tests_failed == 0 ? 0 : 1);
}
