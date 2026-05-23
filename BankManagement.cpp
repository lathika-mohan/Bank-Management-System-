#include <iostream>
#include <vector>
#include <string>
#include <windows.h>

using namespace std;

class BankAccount {
private:
    string name;
    int accountNumber;
    double balance;

public:
    BankAccount(string accName, int accNumber, double initialBalance) {
        name = accName;
        accountNumber = accNumber;
        balance = initialBalance;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "\nAmount Deposited Successfully!\n";
        } else {
            cout << "\nInvalid Deposit Amount!\n";
        }
    }

    void withdraw(double amount) {
        if (amount <= 0) {
            cout << "\nInvalid Withdrawal Amount!\n";
        }
        else if (amount > balance) {
            cout << "\nInsufficient Balance!\n";
        }
        else {
            balance -= amount;
            cout << "\nWithdrawal Successful!\n";
        }
    }

    void displayAccount() const {

        cout << "\n===================================";
        cout << "\n        ACCOUNT DETAILS";
        cout << "\n===================================";
        cout << "\nAccount Holder : " << name;
        cout << "\nAccount Number : " << accountNumber;
        cout << "\nBalance         : Rs. " << balance;
        cout << "\n===================================\n";
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    string getName() const {
        return name;
    }

    double getBalance() const {
        return balance;
    }

    bool transferMoney(BankAccount &receiver, double amount) {

        if (amount <= 0) {
            cout << "\nInvalid Transfer Amount!\n";
            return false;
        }

        if (amount > balance) {
            cout << "\nInsufficient Balance!\n";
            return false;
        }

        balance -= amount;
        receiver.balance += amount;

        cout << "\nMoney Transferred Successfully!\n";
        return true;
    }
};

BankAccount* findAccount(vector<BankAccount>& accounts, int accNumber) {

    for (auto &account : accounts) {

        if (account.getAccountNumber() == accNumber) {
            return &account;
        }
    }

    return nullptr;
}

void displayAllAccounts(vector<BankAccount>& accounts) {

    cout << "\n========== ALL ACCOUNTS ==========\n";

    if (accounts.empty()) {
        cout << "\nNo Accounts Available!\n";
        return;
    }

    for (auto &account : accounts) {
        account.displayAccount();
    }

    cout << "\nTotal Accounts: " << accounts.size() << endl;
}

void deleteAccount(vector<BankAccount>& accounts, int accNumber) {

    for (auto it = accounts.begin(); it != accounts.end(); it++) {

        if (it->getAccountNumber() == accNumber) {

            cout << "\nAccount Deleted Successfully!\n";
            accounts.erase(it);
            return;
        }
    }

    cout << "\nAccount Not Found!\n";
}

void totalBankBalance(vector<BankAccount>& accounts) {

    double total = 0;

    for (auto &account : accounts) {
        total += account.getBalance();
    }

    cout << "\nTotal Money in Bank : Rs. " << total << endl;
}

void setTheme() {

    system("Color 3F");
}

int main() {

    setTheme();

    vector<BankAccount> accounts;

    accounts.push_back(BankAccount("Arjun", 123, 10000));
    accounts.push_back(BankAccount("Daksh", 456, 15000));
    accounts.push_back(BankAccount("Saravana", 678, 50000));
    accounts.push_back(BankAccount("Vihaan", 789, 25000));
    accounts.push_back(BankAccount("Sanjay", 901, 30000));

    int choice;

    cout << "========================================\n";
    cout << "      BANK MANAGEMENT SYSTEM\n";
    cout << "========================================\n";

    do {

        cout << "\n============== MENU ==============";
        cout << "\n1. Create New Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Display Account Details";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Transfer Money";
        cout << "\n7. Delete Account";
        cout << "\n8. Search Account";
        cout << "\n9. Total Bank Balance";
        cout << "\n10. Exit";
        cout << "\n==================================";
        cout << "\nEnter Your Choice: ";

        cin >> choice;

        switch(choice) {

        case 1: {

            string name;
            int accNumber;
            double initialDeposit;

            cin.ignore();

            cout << "\nEnter Account Holder Name: ";
            getline(cin, name);

            cout << "Enter Account Number: ";
            cin >> accNumber;

            if (findAccount(accounts, accNumber) != nullptr) {

                cout << "\nAccount Number Already Exists!\n";
                break;
            }

            cout << "Enter Initial Deposit: ";
            cin >> initialDeposit;

            if (initialDeposit < 0) {

                cout << "\nInvalid Amount!\n";
            }
            else {

                accounts.push_back(
                    BankAccount(name, accNumber, initialDeposit)
                );

                cout << "\nNew Account Created Successfully!\n";
            }

            break;
        }

        case 2: {

            int accNumber;
            double amount;

            cout << "\nEnter Account Number: ";
            cin >> accNumber;

            BankAccount* account =
                findAccount(accounts, accNumber);

            if (account != nullptr) {

                cout << "Enter Amount to Deposit: ";
                cin >> amount;

                account->deposit(amount);
            }
            else {

                cout << "\nAccount Not Found!\n";
            }

            break;
        }

        case 3: {

            int accNumber;
            double amount;

            cout << "\nEnter Account Number: ";
            cin >> accNumber;

            BankAccount* account =
                findAccount(accounts, accNumber);

            if (account != nullptr) {

                cout << "Enter Withdrawal Amount: ";
                cin >> amount;

                account->withdraw(amount);
            }
            else {

                cout << "\nAccount Not Found!\n";
            }

            break;
        }

        case 4: {

            int accNumber;

            cout << "\nEnter Account Number: ";
            cin >> accNumber;

            BankAccount* account =
                findAccount(accounts, accNumber);

            if (account != nullptr) {

                account->displayAccount();
            }
            else {

                cout << "\nAccount Not Found!\n";
            }

            break;
        }

        case 5:

            displayAllAccounts(accounts);
            break;

        case 6: {

            int senderAcc, receiverAcc;
            double amount;

            cout << "\nEnter Sender Account Number: ";
            cin >> senderAcc;

            cout << "Enter Receiver Account Number: ";
            cin >> receiverAcc;

            BankAccount* sender =
                findAccount(accounts, senderAcc);

            BankAccount* receiver =
                findAccount(accounts, receiverAcc);

            if (sender != nullptr && receiver != nullptr) {

                cout << "Enter Amount to Transfer: ";
                cin >> amount;

                sender->transferMoney(*receiver, amount);
            }
            else {

                cout << "\nInvalid Account Number!\n";
            }

            break;
        }

        case 7: {

            int accNumber;

            cout << "\nEnter Account Number to Delete: ";
            cin >> accNumber;

            deleteAccount(accounts, accNumber);

            break;
        }

        case 8: {

            int accNumber;

            cout << "\nEnter Account Number to Search: ";
            cin >> accNumber;

            BankAccount* account =
                findAccount(accounts, accNumber);

            if (account != nullptr) {

                cout << "\nAccount Found!\n";
                account->displayAccount();
            }
            else {

                cout << "\nAccount Not Found!\n";
            }

            break;
        }

        case 9:

            totalBankBalance(accounts);
            break;

        case 10:

            cout << "\nThank You For Using Our Banking System!\n";
            break;

        default:

            cout << "\nInvalid Choice! Try Again.\n";
        }

    } while(choice != 10);

    return 0;
}
