#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string note;

    Transaction(string t, double amt, string n = "") {
        type = t;
        amount = amt;
        note = n;
    }

    void display() {
        cout << type << " : Rs. " << amount;
        if (note != "") cout << " (" << note << ")";
        cout << endl;
    }
};
class Account {
private:
    int accountNumber;
    double balance;
    vector<Transaction> history;

public:
    Account(int accNo, double initialBalance = 0) {
        accountNumber = accNo;
        balance = initialBalance;
    }

    int getAccountNumber() { return accountNumber; }
    double getBalance() { return balance; }

    // Deposit
    void deposit(double amount) {
        balance += amount;
        history.push_back(Transaction("Deposit", amount));
        cout << "✔ Amount Deposited Successfully!\n";
    }

    // Withdraw
    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient balance!\n";
            return;
        }
        balance -= amount;
        history.push_back(Transaction("Withdrawal", amount));
        cout << "✔ Amount Withdrawn Successfully!\n";
    }

    // Transfer to another account
    void transfer(Account &receiver, double amount) {
        if (amount > balance) {
            cout << "Transfer failed: Insufficient balance.\n";
            return;
        }
        balance -= amount;
        receiver.balance += amount;

        history.push_back(Transaction("Transfer Sent", amount,
                                      "To Acc " + to_string(receiver.getAccountNumber())));
        receiver.history.push_back(Transaction("Transfer Received", amount,
                                               "From Acc " + to_string(accountNumber)));
        cout << "✔ Transfer Successful!\n";
    }

    void displayInfo() {
        cout << "\n--- Account Information ---\n";
        cout << "Account Number: " << accountNumber << endl;
        cout << "Balance: Rs. " << balance << endl;
    }

    void showTransactions() {
        cout << "\n--- Transaction History ---\n";
        if (history.empty()) {
            cout << "No transactions yet.\n";
            return;
        }
        for (auto &t : history) t.display();
    }
};

class Customer {
private:
    int customerID;
    string name;
    vector<Account> accounts;

public:
    Customer(int id, string n) {
        customerID = id;
        name = n;
    }

    void createAccount(int accNo) {
        accounts.push_back(Account(accNo));
        cout << "✔ Account created successfully for " << name << "!\n";
    }

    Account* getAccount(int accNo) {
        for (auto &acc : accounts) {
            if (acc.getAccountNumber() == accNo)
                return &acc;
        }
        return nullptr;
    }

    void displayCustomer() {
        cout << "\n--- Customer Details ---\n";
        cout << "Customer ID: " << customerID << endl;
        cout << "Name: " << name << endl;
        cout << "Total Accounts: " << accounts.size() << endl;
    }
};

int main() {
    Customer cust1(101, "Radhika");
    cust1.createAccount(5001);
    cust1.createAccount(5002);

    Account* acc1 = cust1.getAccount(5001);
    Account* acc2 = cust1.getAccount(5002);

    if (acc1 && acc2) {
        acc1->deposit(3000);
        acc1->withdraw(500);
        acc1->transfer(*acc2, 1000);
    }

    cust1.displayCustomer();
    acc1->displayInfo();
    acc1->showTransactions();

    acc2->displayInfo();
    acc2->showTransactions();

    return 0;
}
