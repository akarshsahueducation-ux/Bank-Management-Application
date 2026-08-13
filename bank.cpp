#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// class for bank account
class Account {
private:
    int accNo;
    char name[40];
    char type;       // 'S' for Saving, 'C' for Current
    float balance;

public:
    // constructor to initialize default values
    Account() {
        accNo = 0;
        name[0] = '\0';
        type = 'S'; // default saving account
        balance = 0;
    }

    // function to create new account
    void createAccount() {
        cout << "\n--- Create New Account ---\n";
        cout << "Account Number: ";
        cin >> accNo;
        cin.ignore();

        cout << "Account Holder Name: ";
        cin.getline(name, 40);

        cout << "Account Type (S = Saving / C = Current): ";
        cin >> type;
        type = toupper(type);

        cout << "Initial Deposit Amount: ";
        cin >> balance;

        if (balance < 500) {
            cout << "\nInitial deposit should be at least Rs. 500!\n";
            balance = 0;
            accNo = 0;
        }
    }

    // function to display account info
    void showAccount() {
        cout << "Account No    : " << accNo << endl;
        cout << "Holder Name   : " << name << endl;
        cout << "Account Type  : " << type << endl;
        cout << "Balance       : Rs. " << balance << endl;
        cout << "------------------------------\n";
    }

    // function to deposit money
    void deposit(float amt) {
        if (amt > 0) {
            balance += amt;
            cout << "\nRs. " << amt << " deposited successfully!\n";
            cout << "Current Balance: Rs. " << balance << "\n";
        } else {
            cout << "\nInvalid amount! Deposit failed.\n";
        }
    }

    // function to withdraw money
    void withdraw(float amt) {
        if (amt <= 0) {
            cout << "\nInvalid amount! Withdrawal failed.\n";
        } else if (amt > balance) {
            cout << "\nInsufficient Balance! You have only Rs. " << balance << "\n";
        } else if (type == 'S' && (balance - amt) < 500) {
            cout << "\nCannot withdraw! Saving account must maintain minimum Rs. 500 balance.\n";
            cout << "Current Balance: Rs. " << balance << "\n";
        } else {
            balance -= amt;
            cout << "\nRs. " << amt << " withdrawn successfully!\n";
            cout << "Remaining Balance: Rs. " << balance << "\n";
        }
    }

    // getter for account number
    int getAccNo() {
        return accNo;
    }

    // function to modify account
    void modify() {
        cout << "\n--- Modify Account Details ---\n";
        cout << "Account Holder Name: ";
        cin.getline(name, 40);

        cout << "Account Type (S = Saving / C = Current): ";
        cin >> type;
        cin.ignore();
    }

    // function to display short info for table
    void showShort() {
        cout << setw(10) << accNo
             << setw(22) << left << name << right
             << setw(8) << type
             << setw(12) << balance << endl;
    }
};

// file name to store records
const char FILE_NAME[] = "accounts.dat";

// function to write account to file
void writeAccount(Account &a) {
    ofstream fout(FILE_NAME, ios::binary | ios::app);
    fout.write((char *)&a, sizeof(Account));
    fout.close();
}

// function to check if account exists
bool accountExists(int acc) {
    ifstream fin(FILE_NAME, ios::binary);
    Account temp;
    while (fin.read((char *)&temp, sizeof(Account))) {
        if (temp.getAccNo() == acc) {
            fin.close();
            return true;
        }
    }
    fin.close();
    return false;
}

// create new account
void createNewAccount() {
    Account a;
    a.createAccount();

    // account number should not be 0 (means creation failed)
    if (a.getAccNo() == 0)
        return;

    // check duplicate account number
    if (accountExists(a.getAccNo())) {
        cout << "\nError: Account number already exists!\n";
        return;
    }

    writeAccount(a);
    cout << "\nAccount created successfully!\n";
    cout << "Note your Account No: " << a.getAccNo() << " for future reference.\n";
}

// deposit amount
void depositMoney() {
    int acc;
    float amt;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    if (!accountExists(acc)) {
        cout << "\nAccount not found!\n";
        return;
    }

    cout << "Enter Amount to Deposit: ";
    cin >> amt;

    ifstream fin(FILE_NAME, ios::binary);
    ofstream fout("temp.dat", ios::binary);

    Account a;
    while (fin.read((char *)&a, sizeof(Account))) {
        if (a.getAccNo() == acc) {
            cout << "\n--- Current Account ---\n";
            a.showAccount();
            a.deposit(amt);
        }
        fout.write((char *)&a, sizeof(Account));
    }

    fin.close();
    fout.close();

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
}

// withdraw amount
void withdrawMoney() {
    int acc;
    float amt;

    cout << "\nEnter Account Number: ";
    cin >> acc;

    if (!accountExists(acc)) {
        cout << "\nAccount not found!\n";
        return;
    }

    cout << "Enter Amount to Withdraw: ";
    cin >> amt;

    ifstream fin(FILE_NAME, ios::binary);
    ofstream fout("temp.dat", ios::binary);

    Account a;
    while (fin.read((char *)&a, sizeof(Account))) {
        if (a.getAccNo() == acc) {
            cout << "\n--- Current Account ---\n";
            a.showAccount();
            a.withdraw(amt);
        }
        fout.write((char *)&a, sizeof(Account));
    }

    fin.close();
    fout.close();

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
}

// check balance
void checkBalance() {
    int acc;
    cout << "\nEnter Account Number: ";
    cin >> acc;

    ifstream fin(FILE_NAME, ios::binary);
    Account a;
    bool found = false;

    while (fin.read((char *)&a, sizeof(Account))) {
        if (a.getAccNo() == acc) {
            cout << "\n--- Account Balance ---\n";
            a.showAccount();
            found = true;
            break;
        }
    }

    if (!found)
        cout << "\nAccount not found!\n";

    fin.close();
}

// display all accounts
void displayAll() {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "\nNo accounts found. No records file exists.\n";
        return;
    }

    Account a;
    int count = 0;

    cout << "\n========= ALL ACCOUNTS =========\n";
    while (fin.read((char *)&a, sizeof(Account))) {
        count++;
        a.showAccount();
    }

    if (count == 0)
        cout << "No records found.\n";
    else
        cout << "\nTotal Accounts: " << count << "\n";

    cout << "=================================\n";
    fin.close();
}

// table view
void showTable() {
    ifstream fin(FILE_NAME, ios::binary);
    if (!fin) {
        cout << "\nNo records found.\n";
        return;
    }

    Account a;
    int count = 0;

    cout << "\n";
    cout << setw(10) << "Acc No" << setw(22) << "Name" << setw(8) << "Type"
         << setw(12) << "Balance" << endl;
    cout << "------------------------------------------------------" << endl;

    while (fin.read((char *)&a, sizeof(Account))) {
        a.showShort();
        count++;
    }

    cout << "------------------------------------------------------" << endl;
    cout << "Total: " << count << " accounts\n";

    fin.close();
}

// modify account
void modifyAccount() {
    int acc;
    cout << "\nEnter Account Number to modify: ";
    cin >> acc;
    cin.ignore();

    ifstream fin(FILE_NAME, ios::binary);
    ofstream fout("temp.dat", ios::binary);

    Account a;
    bool found = false;

    while (fin.read((char *)&a, sizeof(Account))) {
        if (a.getAccNo() == acc) {
            cout << "\nCurrent account details:\n";
            a.showAccount();
            a.modify();
            found = true;
        }
        fout.write((char *)&a, sizeof(Account));
    }

    fin.close();
    fout.close();

    if (!found) {
        cout << "\nAccount not found!\n";
        remove("temp.dat");
        return;
    }

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    cout << "\nAccount updated successfully!\n";
}

// delete account
void deleteAccount() {
    int acc;
    cout << "\nEnter Account Number to delete: ";
    cin >> acc;

    ifstream fin(FILE_NAME, ios::binary);
    ofstream fout("temp.dat", ios::binary);

    Account a;
    bool found = false;
    int kept = 0;

    while (fin.read((char *)&a, sizeof(Account))) {
        if (a.getAccNo() == acc) {
            cout << "\nDeleting account:\n";
            a.showAccount();
            found = true;
        } else {
            fout.write((char *)&a, sizeof(Account));
            kept++;
        }
    }

    fin.close();
    fout.close();

    if (!found) {
        cout << "\nAccount not found!\n";
        remove("temp.dat");
        return;
    }

    remove(FILE_NAME);
    rename("temp.dat", FILE_NAME);
    cout << "\nAccount deleted successfully!\n";
    cout << "Accounts remaining: " << kept << "\n";
}

// show main menu
void showMenu() {
    cout << "\n============================================\n";
    cout << "      BANK MANAGEMENT APPLICATION\n";
    cout << "============================================\n";
    cout << "  1. Create New Account\n";
    cout << "  2. Deposit Money\n";
    cout << "  3. Withdraw Money\n";
    cout << "  4. Check Balance\n";
    cout << "  5. Display All Accounts\n";
    cout << "  6. Show Table View\n";
    cout << "  7. Modify Account\n";
    cout << "  8. Delete Account\n";
    cout << "  9. Exit\n";
    cout << "============================================\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1: createNewAccount(); break;
            case 2: depositMoney();     break;
            case 3: withdrawMoney();    break;
            case 4: checkBalance();     break;
            case 5: displayAll();       break;
            case 6: showTable();        break;
            case 7: modifyAccount();    break;
            case 8: deleteAccount();    break;
            case 9:
                cout << "\nThank you for using Bank Management Application!\n";
                cout << "Program by: Akarsh\n";
                break;
            default:
                cout << "\nInvalid choice! Please enter 1-9.\n";
        }

    } while (choice != 9);

    return 0;
}
