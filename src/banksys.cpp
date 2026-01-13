#include <iostream>
#include <string>
using namespace std;

const string SYSTEM_PASSWORD = "1234";
const int MAX_ACCOUNTS = 5;

class Account {
private:
    string name;
    int accountNumber;
    double balance;
    string password;  // ?? account password

public:
    Account() {
        name = "";
        accountNumber = 0;
        balance = 0.0;
        password = "";
    }

    void setDetails(string n, int accNo, double initialBal, string pass) {
        name = n;
        accountNumber = accNo;
        balance = initialBal;
        password = pass;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    string getPassword() const {
        return password;
    }

    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful.\n";
        } else {
            cout << "Invalid amount.\n";
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawal successful.\n";
        } else {
            cout << "Insufficient balance or invalid amount.\n";
        }
    }

    void display() const {
        cout << "Name: " << name << "\nAccount No: " << accountNumber
             << "\nCurrent Balance: " << balance << "\n";
    }

    double getBalance() const {
        return balance;
    }
};

class LoginSystem {
protected:
    bool login() {
        string pass;
        cout << "Enter system password: ";
        cin >> pass;
        return pass == SYSTEM_PASSWORD;
    }
};

class BankSystem : public LoginSystem {
private:
    Account accounts[MAX_ACCOUNTS];
    int accountCount = 0;

    int findAccountIndex(int accNo) {
        for (int i = 0; i < accountCount; ++i) {
            if (accounts[i].getAccountNumber() == accNo) {
                return i;
            }
        }
        return -1;
    }

    bool verifyAccountPassword(int index) {
        string inputPass;
        cout << "Enter account password: ";
        cin >> inputPass;
        return accounts[index].getPassword() == inputPass;
    }

public:
    void run() {
        if (!login()) {
            cout << "Access Denied!\n";
            return;
        }

        int choice;
        do {
            cout << "\n--- Bank Menu ---\n";
            cout << "1. Create Account\n2. Deposit\n3. Withdraw\n4. Show Account\n5. Exit\n";
            cout << "Choose option: ";
            cin >> choice;

            switch (choice) {
                case 1: createAccount(); break;
                case 2: depositMoney(); break;
                case 3: withdrawMoney(); break;
                case 4: showAccount(); break;
                case 5: cout << "Thank you!\n"; break;
                default: cout << "Invalid option.\n";
            }
        } while (choice != 5);
    }

    void createAccount() {
        if (accountCount >= MAX_ACCOUNTS) {
            cout << "Account limit reached (5 accounts max).\n";
            return;
        }

        string name, pass;
        int accNo;
        double initialBal;

        cout << "Enter name: ";
        cin >> name;
        cout << "Enter account number: ";
        cin >> accNo;

        if (findAccountIndex(accNo) != -1) {
            cout << "Account number already exists. Try another.\n";
            return;
        }

        cout << "Enter initial balance: ";
        cin >> initialBal;
        cout << "Set account password: ";
        cin >> pass;

        accounts[accountCount++].setDetails(name, accNo, initialBal, pass);
        cout << "Account created successfully.\n";
    }

    void depositMoney() {
        int accNo;
        double amount;
        cout << "Enter account number: ";
        cin >> accNo;

        int index = findAccountIndex(accNo);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        if (!verifyAccountPassword(index)) {
            cout << "Incorrect password.\n";
            return;
        }

        cout << "Enter amount to deposit: ";
        cin >> amount;
        accounts[index].deposit(amount);
    }

    void withdrawMoney() {
        int accNo;
        double amount;
        cout << "Enter account number: ";
        cin >> accNo;

        int index = findAccountIndex(accNo);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        if (!verifyAccountPassword(index)) {
            cout << "Incorrect password.\n";
            return;
        }

        cout << "Enter amount to withdraw: ";
        cin >> amount;
        accounts[index].withdraw(amount);
    }

    void showAccount() {
        int accNo;
        cout << "Enter account number: ";
        cin >> accNo;

        int index = findAccountIndex(accNo);
        if (index == -1) {
            cout << "Account not found.\n";
            return;
        }

        if (!verifyAccountPassword(index)) {
            cout << "Incorrect password.\n";
            return;
        }

        accounts[index].display();
    }
};

int main() {
    BankSystem bank;
    bank.run();
    return 0;
}