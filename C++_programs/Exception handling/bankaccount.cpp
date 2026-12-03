#include <iostream>
#include <string>
using namespace std;

class BankAccount
{
    string name;
    string accType;
    int accNum;
    float balance;

public:
    // Constructor assigns initial values
    BankAccount(string n, string t, int num, float bal)
    {
        name = n;
        accType = t;
        accNum = num;
        balance = bal;
    }

    void deposit(float amount)
    {
        if (amount <= 0)
            throw "Deposit amount must be greater than 0";

        balance = balance + amount;
        cout << "Updated Balance: " << balance << endl;
    }

    void withdraw(float amount)
    {
        if (amount <= 0)
            throw "Withdrawal amount must be greater than 0";

        if (amount > balance)
            throw "Insufficient Balance";

        balance = balance - amount;
        cout << "Updated Balance: " << balance << endl;
    }

    void display()
    {
        cout << "\nName: " << name << endl;
        cout << "Account Type: " << accType << endl;
        cout << "Account Number: " << accNum << endl;
        cout << "Balance: " << balance << endl;
    }
};

int main()
{
    string name, type;
    int num;
    float bal;

    cout << "Name: ";
    getline(cin, name);
    cout << "Account Type: ";
    getline(cin, type);
    cout << "Account Number: ";
    cin >> num;
    cout << "Initial Balance: ";
    cin >> bal;

    BankAccount b(name, type, num, bal);

    int option = 0;
    float amount;

    while (option != 4)
    {
        cout << "\n1. Deposit\n2. Withdraw\n3. Display\n4. Exit\n";
        cout << "Enter choice: ";
        cin >> option;

        try
        {
            if (option == 1)
            {
                cout << "Enter amount to deposit: ";
                cin >> amount;
                b.deposit(amount);
            }
            else if (option == 2)
            {
                cout << "Enter amount to withdraw: ";
                cin >> amount;
                b.withdraw(amount);
            }
            else if (option == 3)
            {
                b.display();
            }
            else if (option == 4)
            {
                cout << "Thank you!" << endl;
            }
            else
            {
                throw "Invalid choice";
            }
        }
        catch (const char *msg)
        {
            cout << "Exception: " << msg << endl;
        }
    }

    return 0;
}