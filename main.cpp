#include <bits/stdc++.h>
using namespace std;

class Account
{
    int accNo;
    string name;
    double balance;

public:
    Account() {}
    Account(int no, string n, double bal)
    {
        accNo = no;
        name = n;
        balance = bal;
    }

    void createAccount()
    {
        cout << "Enter Account No: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() const
    {
        cout << left << setw(10) << accNo
             << setw(20) << name
             << "Balance: " << balance << endl;
    }

    int getAccNo() const { return accNo; }
    double getBalance() const { return balance; }
    string getName() const { return name; }

    void deposit(double amt) { balance += amt; }
    bool withdraw(double amt)
    {
        if (amt <= balance)
        {
            balance -= amt;
            return true;
        }
        return false;
    }

    void modify(string n, double b)
    {
        name = n;
        balance = b;
    }
};

// File Handling Functions
void writeAccount(Account acc)
{
    ofstream file("bank.dat", ios::binary | ios::app);
    file.write(reinterpret_cast<char *>(&acc), sizeof(acc));
    file.close();
}

void displayAccounts()
{
    ifstream file("bank.dat", ios::binary);
    Account acc;
    cout << "\n--- All Accounts ---\n";
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        acc.showAccount();
    }
    file.close();
}

bool searchAccount(int no, Account &found)
{
    ifstream file("bank.dat", ios::binary);
    Account acc;
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccNo() == no)
        {
            found = acc;
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}

void updateAccount(Account updated)
{
    fstream file("bank.dat", ios::binary | ios::in | ios::out);
    Account acc;
    while (file.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccNo() == updated.getAccNo())
        {
            file.seekp((int)file.tellg() - sizeof(acc));
            file.write(reinterpret_cast<char *>(&updated), sizeof(updated));
            break;
        }
    }
    file.close();
}

void deleteAccount(int no)
{
    ifstream inFile("bank.dat", ios::binary);
    ofstream outFile("temp.dat", ios::binary);
    Account acc;

    while (inFile.read(reinterpret_cast<char *>(&acc), sizeof(acc)))
    {
        if (acc.getAccNo() != no)
            outFile.write(reinterpret_cast<char *>(&acc), sizeof(acc));
    }
    inFile.close();
    outFile.close();

    remove("bank.dat");
    rename("temp.dat", "bank.dat");
}

// Main Menu
int main()
{
    int choice;
    do
    {
        cout << "\n--- Bank Management System ---\n";
        cout << "1. Create Account\n";
        cout << "2. Display All Accounts\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Search Account\n";
        cout << "6. Delete Account\n";
        cout << "7. Transfer Money\n";
        cout << "0. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            Account acc;
            acc.createAccount();
            writeAccount(acc);
        }
        else if (choice == 2)
        {
            displayAccounts();
        }
        else if (choice == 3)
        {
            int no;
            double amt;
            cout << "Enter Account No: ";
            cin >> no;
            Account acc;
            if (searchAccount(no, acc))
            {
                cout << "Enter Amount to Deposit: ";
                cin >> amt;
                acc.deposit(amt);
                updateAccount(acc);
                cout << "Deposit Successful!\n";
            }
            else
                cout << "Account Not Found.\n";
        }
        else if (choice == 4)
        {
            int no;
            double amt;
            cout << "Enter Account No: ";
            cin >> no;
            Account acc;
            if (searchAccount(no, acc))
            {
                cout << "Enter Amount to Withdraw: ";
                cin >> amt;
                if (acc.withdraw(amt))
                {
                    updateAccount(acc);
                    cout << "Withdraw Successful!\n";
                }
                else
                    cout << "Insufficient Balance.\n";
            }
            else
                cout << "Account Not Found.\n";
        }
        else if (choice == 5)
        {
            int no;
            cout << "Enter Account No: ";
            cin >> no;
            Account acc;
            if (searchAccount(no, acc))
            {
                acc.showAccount();
            }
            else
                cout << "Account Not Found.\n";
        }
        else if (choice == 6)
        {
            int no;
            cout << "Enter Account No to Delete: ";
            cin >> no;
            deleteAccount(no);
            cout << "Account Deleted (if existed).\n";
        }
        else if (choice == 7)
        {
            int fromAcc, toAcc;
            double amt;
            cout << "Enter Sender Account No: ";
            cin >> fromAcc;
            cout << "Enter Receiver Account No: ";
            cin >> toAcc;

            Account sender, receiver;
            if (searchAccount(fromAcc, sender) && searchAccount(toAcc, receiver))
            {
                cout << "Enter Amount to Transfer: ";
                cin >> amt;
                if (sender.withdraw(amt))
                {
                    receiver.deposit(amt);
                    updateAccount(sender);
                    updateAccount(receiver);
                    cout << "Transfer Successful!\n";
                }
                else
                {
                    cout << "Insufficient Balance in Sender Account.\n";
                }
            }
            else
            {
                cout << "Invalid Account(s).\n";
            }
        }

    } while (choice != 0);

    return 0;
}
