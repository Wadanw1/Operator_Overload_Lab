#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std; // I am using this because it is easier for me

class BankAccount {
private:
    string accountNumber;
    string accountHolderName;
    double balance;

public:
    // going to work on  the constructor part
    BankAccount() {
        accountNumber = "0000";
        accountHolderName = "None";
        balance = 0.0;
    }

    // now I am going to try to start and do the parameters on the constructors part
    BankAccount(string num, string name, double bal) {
        accountNumber = num;
        accountHolderName = name;
        // It can not be negative so gotta do if else for that
        if (bal < 0) {
            balance = 0;
        } else {
            balance = bal;
        }
    }

    //  this is the part of the lab where we have to do the rule of three
    ~BankAccount() {
    }

    // now im going to get everything over here
    BankAccount(const BankAccount& other) {
        accountNumber = other.accountNumber;
        accountHolderName = other.accountHolderName;
        balance = other.balance;
    }

    // so now I am going to do the copy assignment part and going to use things like acc 1 = acc2....
    BankAccount& operator=(const BankAccount& other) {
        // I HAVE to do the check part
        if (this != &other) {
            accountNumber = other.accountNumber;
            accountHolderName = other.accountHolderName;
            balance = other.balance;
        }
        return *this;
    }

    // Going to try to do the overloading part and use += for the deposits
    BankAccount& operator+=(double amount) {
        if (amount > 0) {
            balance = balance + amount;
        }
        return *this;
    }

    // since i did that for deposits, for the withdrawals ima use whats left which is -=
    BankAccount& operator-=(double amount) {
        if (amount > 0 && amount <= balance) {
            balance = balance - amount;
        } else {
            cout << "Insufficient funds or bad amount!" << endl;
        }
        return *this;
    }

    // comparing
    bool operator==(const BankAccount& other) const {
        return this->accountNumber == other.accountNumber;
    }

    // also comparing
    bool operator<(const BankAccount& other) const {
        return this->balance < other.balance;
    }

    bool operator>(const BankAccount& other) const {
        return this->balance > other.balance;
    }

    // Going to do the part of the lab which is using static functions
    static void printAccount(const BankAccount& acc) {
        cout << fixed << setprecision(2);
        cout << "Acc: " << acc.accountNumber << " | Name: " << acc.accountHolderName
             << " | Balance: $" << acc.balance << endl;
    }


    static BankAccount createAccountFromInput() {
        string n, id;
        double b;
        cout << "Enter Account ID: ";
        cin >> id;
        cout << "Enter Holder Name: ";
        cin.ignore(); // fix the getline skip bug
        getline(cin, n);
        cout << "Enter Start Balance: ";
        cin >> b;
        return BankAccount(id, n, b);
    } // used static functions to get the input to make the account

    // loop
    string getID() {
        return accountNumber;
    }
};

int main() {
    vector<BankAccount> accounts;
    int choice = 0;

    // loop
    while (choice != 5) {
        cout << "\n--- Bank Menu v2 ---" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Deposit Money (+=)" << endl;
        cout << "3. Withdraw Money (-=)" << endl;
        cout << "4. Display All" << endl;
        cout << "5. Exit" << endl;
        cout << "Selection: ";
        cin >> choice;

        if (choice == 1) {
            // calling the static function
            accounts.push_back(BankAccount::createAccountFromInput());
        }
        else if (choice == 2) {
            string id;
            cout << "Account ID: ";
            cin >> id;
            bool found = false;
            for (int i = 0; i < accounts.size(); i++) {
                if (accounts[i].getID() == id) {
                    double dep;
                    cout << "Deposit amount: ";
                    cin >> dep;
                    accounts[i] += dep;
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Account not found." << endl;
        }
        else if (choice == 3) {
            string id;
            cout << "Account ID: ";
            cin >> id;
            bool found = false;
            for (int i = 0; i < accounts.size(); i++) {
                if (accounts[i].getID() == id) {
                    double draw;
                    cout << "Withdraw amount: ";
                    cin >> draw;
                    accounts[i] -= draw;
                    found = true;
                    break;
                }// continuing on the loop basic of the other code
            }
            if (!found) cout << "Account not found." << endl;
        }
        else if (choice == 4) {
            cout << "\n--- Current Database ---\n";
            for (int i = 0; i < accounts.size(); i++) {
                BankAccount::printAccount(accounts[i]);
            }
        }
    }

    cout << "Exiting program..." << endl;
    return 0;
}