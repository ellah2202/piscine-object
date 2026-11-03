
class Account
{
private:
	int id;
	int value;
    static int accountCounter;

public:
    Account(void);
    Account(const Account& other);
    Account& operator=(const Account& other);
    ~Account(void);

public:
    int getId(void) const;
    int getValue(void) const;
    int setValue(int newValue);
};

std::ostream& operator << (std::ostream& p_os, const Account& p_account)
{
	p_os << "[" << p_account.id << "] - [" << p_account.value << "]";
	return (p_os);
}
