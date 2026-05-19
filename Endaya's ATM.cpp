#include <iostream>
using namespace std;

string trim(string s) {
    s.erase(s.begin(), find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !isspace(ch);
    }));

    s.erase(find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !isspace(ch);
    }).base(), s.end());

    return s;
}

struct Account {
    int id;
    string name;
    string pin;
    double balance;
};

class ATMSystem {
private:
    vector<Account> accounts;
    string filename = "accounts.txt";

    void createDefaultAccounts() {
        ofstream file(filename);
        file << "1,admin,1234,10000\n";
        file << "2,Juan,1111,5000\n";
        file << "3,Maria,2222,8000\n";
        file.close();
    }

    void loadAccounts() {
        accounts.clear();

        ifstream file(filename);
        if (!file) {
            createDefaultAccounts();
            file.open(filename);
        }

        string line;

        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string idStr, name, pin, balanceStr;

            getline(ss, idStr, ',');
            getline(ss, name, ',');
            getline(ss, pin, ',');
            getline(ss, balanceStr);

            Account acc;
            acc.id = stoi(trim(idStr));
            acc.name = trim(name);
            acc.pin = trim(pin);
            acc.balance = stod(trim(balanceStr));

            accounts.push_back(acc);
        }

        file.close();
    }

    void saveAccounts() {
        ofstream file(filename);

        for (auto &acc : accounts) {
            file << acc.id << ","
                 << acc.name << ","
                 << acc.pin << ","
                 << fixed << setprecision(2)
                 << acc.balance << "\n";
        }

        file.close();
    }

    int findAccount(string name, string pin) {
        name = trim(name);
        pin = trim(pin);

        for (int i = 0; i < accounts.size(); i++) {
            if (trim(accounts[i].name) == name &&
                trim(accounts[i].pin) == pin) {
                return i;
            }
        }
        return -1;
    }

public:
    ATMSystem() {
        loadAccounts();
    }

    void run() {
        string name, pin;

        cout << "===== ATM LOGIN =====\n";

        cout << "Enter Account Name: ";
        getline(cin >> ws, name);

        cout << "Enter PIN: ";
        getline(cin >> ws, pin);

        int index = findAccount(name, pin);

        if (index == -1) {
            cout << "\nInvalid Account Name or PIN.\n";
            return;
        }

        int choice;

        do {
            cout << "\n===== ATM MENU =====\n";
            cout << "Welcome, " << accounts[index].name << "\n";
            cout << "1. Check Balance\n";
            cout << "2. Deposit Money\n";
            cout << "3. Withdraw Money\n";
            cout << "4. Change PIN\n";
            cout << "5. Exit\n";
            cout << "Choose: ";
            cin >> choice;

            if (choice == 1) {
                cout << fixed << setprecision(2);
                cout << "\nBalance: $" << accounts[index].balance << "\n";
            }

            else if (choice == 2) {
                double amount;
                cout << "Deposit amount: ";
                cin >> amount;

                if (amount > 0) {
                    accounts[index].balance += amount;
                    saveAccounts();
                    cout << "Deposit successful.\n";
                }
            }

            else if (choice == 3) {
                double amount;
                cout << "Withdraw amount: ";
                cin >> amount;

                if (amount > accounts[index].balance) {
                    cout << "Insufficient balance.\n";
                } else if (amount > 0) {
                    accounts[index].balance -= amount;
                    saveAccounts();
                    cout << "Withdrawal successful.\n";
                }
            }

            else if (choice == 4) {
                string oldPin, newPin;

                cout << "Enter current PIN: ";
                cin >> oldPin;

                if (oldPin == accounts[index].pin) {
                    cout << "Enter new PIN: ";
                    cin >> newPin;

                    accounts[index].pin = newPin;
                    saveAccounts();

                    cout << "PIN changed successfully.\n";
                } else {
                    cout << "Incorrect PIN.\n";
                }
            }

            else if (choice == 5) {
                cout << "Thank you for using ATM.\n";
            }

        } while (choice != 5);
    }
};

int main() {
    ATMSystem atm;
    atm.run();
    return 0;
}