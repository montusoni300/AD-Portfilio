// Bank Management System - classes, encapsulation, vectors, exceptions
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <iomanip>
using namespace std;

class Account {
    int id;
    string owner;
    double balance;

public:
    Account(int id, string owner, double balance = 0)
        : id(id), owner(move(owner)), balance(balance) {}

    int getId() const { return id; }
    string getOwner() const { return owner; }
    double getBalance() const { return balance; }

    void deposit(double amount) {
        if (amount <= 0) throw invalid_argument("Deposit must be positive");
        balance += amount;
    }
    void withdraw(double amount) {
        if (amount <= 0) throw invalid_argument("Withdrawal must be positive");
        if (amount > balance) throw runtime_error("Insufficient balance");
        balance -= amount;
    }
};

class Bank {
    vector<Account> accounts;
    int nextId = 1001;

    Account& find(int id) {
        for (auto& a : accounts)
            if (a.getId() == id) return a;
        throw runtime_error("Account not found");
    }

public:
    int open(const string& owner, double initial) {
        accounts.emplace_back(nextId, owner, initial);
        return nextId++;
    }
    void deposit(int id, double amt) { find(id).deposit(amt); }
    void withdraw(int id, double amt) { find(id).withdraw(amt); }
    void transfer(int from, int to, double amt) {
        Account& a = find(from);
        Account& b = find(to);
        a.withdraw(amt);
        b.deposit(amt);
    }
    void show(int id) {
        Account& a = find(id);
        cout << "ID: " << a.getId() << " | " << a.getOwner()
             << " | Balance: " << fixed << setprecision(2) << a.getBalance() << "\n";
    }
};

int main() {
    Bank bank;
    int choice;
    do {
        cout << "\n1.Open  2.Deposit  3.Withdraw  4.Transfer  5.Show  0.Exit\n> ";
        cin >> choice;
        try {
            if (choice == 1) {
                string name; double amt;
                cout << "Name: "; cin >> name;
                cout << "Initial deposit: "; cin >> amt;
                cout << "Account created. ID = " << bank.open(name, amt) << "\n";
            } else if (choice == 2 || choice == 3) {
                int id; double amt;
                cout << "Account ID: "; cin >> id;
                cout << "Amount: "; cin >> amt;
                choice == 2 ? bank.deposit(id, amt) : bank.withdraw(id, amt);
                cout << "Done.\n";
            } else if (choice == 4) {
                int f, t; double amt;
                cout << "From ID, To ID, Amount: "; cin >> f >> t >> amt;
                bank.transfer(f, t, amt);
                cout << "Transfer successful.\n";
            } else if (choice == 5) {
                int id; cout << "Account ID: "; cin >> id;
                bank.show(id);
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0 && cin);
    return 0;
}
