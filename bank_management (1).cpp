#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

// ─────────────────────────────────────────
//  Account class (OOP)
// ─────────────────────────────────────────
class Account {
private:
    int    accountNumber;
    string holderName;
    double balance;

public:
    // Constructors
    Account() : accountNumber(0), holderName(""), balance(0.0) {}
    Account(int accNo, const string& name, double bal)
        : accountNumber(accNo), holderName(name), balance(bal) {}

    // Getters
    int    getAccountNumber() const { return accountNumber; }
    string getHolderName()    const { return holderName;    }
    double getBalance()       const { return balance;       }

    // Banking operations
    bool deposit(double amount) {
        if (amount <= 0) return false;
        balance += amount;
        return true;
    }

    bool withdraw(double amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    // File I/O helpers
    void saveToFile(ofstream& out) const {
        out << accountNumber << "\n"
            << holderName    << "\n"
            << fixed << setprecision(2) << balance << "\n";
    }

    bool loadFromFile(ifstream& in) {
        if (!(in >> accountNumber)) return false;
        in.ignore();
        getline(in, holderName);
        in >> balance;
        in.ignore();
        return true;
    }

    void display() const {
        cout << "  Account No : " << accountNumber            << "\n"
             << "  Name       : " << holderName               << "\n"
             << "  Balance    : $" << fixed << setprecision(2)
             << balance            << "\n";
    }
};

// ─────────────────────────────────────────
//  Bank class – manages all accounts
// ─────────────────────────────────────────
class Bank {
private:
    const string DATA_FILE = "accounts.dat";
    vector<Account> accounts;

    // ── persistence ──────────────────────
    void saveAll() const {
        ofstream out(DATA_FILE);
        if (!out) { cerr << "  [!] Could not open file for writing.\n"; return; }
        out << accounts.size() << "\n";
        for (const auto& a : accounts) a.saveToFile(out);
    }

    void loadAll() {
        accounts.clear();
        ifstream in(DATA_FILE);
        if (!in) return;          // first run – no file yet
        size_t count = 0;
        in >> count;
        in.ignore();
        for (size_t i = 0; i < count; ++i) {
            Account a;
            if (a.loadFromFile(in)) accounts.push_back(a);
        }
    }

    // ── helpers ───────────────────────────
    Account* findAccount(int accNo) {
        for (auto& a : accounts)
            if (a.getAccountNumber() == accNo) return &a;
        return nullptr;
    }

    bool accountExists(int accNo) const {
        for (const auto& a : accounts)
            if (a.getAccountNumber() == accNo) return true;
        return false;
    }

    int nextAccountNumber() const {
        int maxNo = 1000;
        for (const auto& a : accounts)
            maxNo = max(maxNo, a.getAccountNumber());
        return maxNo + 1;
    }

public:
    Bank() { loadAll(); }

    // ── public operations ─────────────────
    void createAccount() {
        string name;
        double initialDeposit;

        cout << "\n  Enter account holder name : ";
        cin.ignore();
        getline(cin, name);

        cout << "  Initial deposit amount    : $";
        cin >> initialDeposit;

        if (initialDeposit < 0) {
            cout << "  [!] Deposit amount cannot be negative.\n";
            return;
        }

        int accNo = nextAccountNumber();
        accounts.emplace_back(accNo, name, initialDeposit);
        saveAll();

        cout << "\n  ✔ Account created successfully!\n";
        cout << "  Your account number is: " << accNo << "\n";
    }

    void deposit() {
        int accNo; double amount;
        cout << "\n  Enter account number : "; cin >> accNo;
        Account* acc = findAccount(accNo);
        if (!acc) { cout << "  [!] Account not found.\n"; return; }

        cout << "  Enter deposit amount : $"; cin >> amount;
        if (acc->deposit(amount)) {
            saveAll();
            cout << "  ✔ Deposit successful. New balance: $"
                 << fixed << setprecision(2) << acc->getBalance() << "\n";
        } else {
            cout << "  [!] Invalid deposit amount.\n";
        }
    }

    void withdraw() {
        int accNo; double amount;
        cout << "\n  Enter account number  : "; cin >> accNo;
        Account* acc = findAccount(accNo);
        if (!acc) { cout << "  [!] Account not found.\n"; return; }

        cout << "  Enter withdrawal amount : $"; cin >> amount;
        if (acc->withdraw(amount)) {
            saveAll();
            cout << "  ✔ Withdrawal successful. New balance: $"
                 << fixed << setprecision(2) << acc->getBalance() << "\n";
        } else {
            cout << "  [!] Insufficient funds or invalid amount.\n";
        }
    }

    void checkBalance() const {
        int accNo;
        cout << "\n  Enter account number : "; cin >> accNo;
        for (const auto& a : accounts) {
            if (a.getAccountNumber() == accNo) {
                cout << "\n"; a.display(); return;
            }
        }
        cout << "  [!] Account not found.\n";
    }

    void listAllAccounts() const {
        if (accounts.empty()) { cout << "  No accounts found.\n"; return; }
        cout << "\n  ── All Accounts ──────────────────────\n";
        for (const auto& a : accounts) { a.display(); cout << "  ──────────────────────────────────────\n"; }
    }

    void deleteAccount() {
        int accNo;
        cout << "\n  Enter account number to delete : "; cin >> accNo;
        auto it = remove_if(accounts.begin(), accounts.end(),
            [accNo](const Account& a){ return a.getAccountNumber() == accNo; });
        if (it == accounts.end()) { cout << "  [!] Account not found.\n"; return; }
        accounts.erase(it, accounts.end());
        saveAll();
        cout << "  ✔ Account deleted.\n";
    }
};

// ─────────────────────────────────────────
//  Menu
// ─────────────────────────────────────────
void printMenu() {
    cout << "\n╔══════════════════════════════════════╗\n"
         << "║     BANK MANAGEMENT APPLICATION      ║\n"
         << "╠══════════════════════════════════════╣\n"
         << "║  1. Create Account                   ║\n"
         << "║  2. Deposit                          ║\n"
         << "║  3. Withdraw                         ║\n"
         << "║  4. Check Balance                    ║\n"
         << "║  5. List All Accounts                ║\n"
         << "║  6. Delete Account                   ║\n"
         << "║  0. Exit                             ║\n"
         << "╚══════════════════════════════════════╝\n"
         << "  Choice: ";
}

int main() {
    Bank bank;
    int choice;

    do {
        printMenu();
        cin >> choice;

        switch (choice) {
            case 1: bank.createAccount();   break;
            case 2: bank.deposit();         break;
            case 3: bank.withdraw();        break;
            case 4: bank.checkBalance();    break;
            case 5: bank.listAllAccounts(); break;
            case 6: bank.deleteAccount();   break;
            case 0: cout << "\n  Goodbye!\n"; break;
            default: cout << "  [!] Invalid option.\n";
        }
    } while (choice != 0);

    return 0;
}
