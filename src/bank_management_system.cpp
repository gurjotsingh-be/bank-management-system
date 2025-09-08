#include "../include/bank_management_system.hpp"

BankAccount::BankAccount(string accNum, string name, string type, double initialBalance) {
    accountNumber = accNum;
    accountHolderName = name;
    accountType = type;
    balance = initialBalance;
    time_t now = time(0);
    char* dt = ctime(&now);
    dateCreated = dt;
    dateCreated.pop_back();
}

BankAccount::BankAccount() {
    accountNumber = "";
    accountHolderName = "";
    accountType = "";
    balance = 0.0;
    dateCreated = "";
}

string BankAccount::getAccountNumber() const { return accountNumber; }
string BankAccount::getAccountHolderName() const { return accountHolderName; }
string BankAccount::getAccountType() const { return accountType; }
double BankAccount::getBalance() const { return balance; }
string BankAccount::getDateCreated() const { return dateCreated; }

void BankAccount::setAccountHolderName(string name) { accountHolderName = name; }
void BankAccount::setAccountType(string type) { accountType = type; }

bool BankAccount::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        return true;
    }
    return false;
}

bool BankAccount::withdraw(double amount) {
    if (amount > 0 && amount <= balance) {
        balance -= amount;
        return true;
    }
    return false;
}

void BankAccount::displayAccount() const {
    cout << "╔══════════════════════════════════════╗" << endl;
    cout << "║           ACCOUNT DETAILS            ║" << endl;
    cout << "╠══════════════════════════════════════╣" << endl;
    cout << "║ Account Number: " << setw(20) << left << accountNumber << "║" << endl;
    cout << "║ Account Holder: " << setw(20) << left << accountHolderName << "║" << endl;
    cout << "║ Account Type  : " << setw(20) << left << accountType << "║" << endl;
    cout << "║ Balance       : $" << setw(19) << left << fixed << setprecision(2) << balance << "║" << endl;
    cout << "║ Date Created  : " << setw(20) << left << dateCreated.substr(0,20) << "║" << endl;
    cout << "╚══════════════════════════════════════╝" << endl;
}

string BankAccount::toFileString() const {
    return accountNumber + "," + accountHolderName + "," + accountType + "," + 
           to_string(balance) + "," + dateCreated;
}

void BankAccount::fromFileString(const string& line) {
    size_t pos1 = line.find(',');
    size_t pos2 = line.find(',', pos1 + 1);
    size_t pos3 = line.find(',', pos2 + 1);
    size_t pos4 = line.find(',', pos3 + 1);
    
    accountNumber = line.substr(0, pos1);
    accountHolderName = line.substr(pos1 + 1, pos2 - pos1 - 1);
    accountType = line.substr(pos2 + 1, pos3 - pos2 - 1);
    balance = stod(line.substr(pos3 + 1, pos4 - pos3 - 1));
    dateCreated = line.substr(pos4 + 1);
}

string BankManagementSystem::generateAccountNumber() {
    srand(time(0));
    string accNum = "ACC";
    for (int i = 0; i < 7; i++) {
        accNum += to_string(rand() % 10);
    }
    return accNum;
}

int BankManagementSystem::findAccount(const string& accountNumber) {
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccountNumber() == accountNumber) {
            return i;
        }
    }
    return -1;
}

void BankManagementSystem::loadAccountsFromFile() {
    ifstream file(filename);
    string line;
    accounts.clear();
    
    while (getline(file, line)) {
        if (!line.empty()) {
            BankAccount account;
            account.fromFileString(line);
            accounts.push_back(account);
        }
    }
    file.close();
}

void BankManagementSystem::saveAccountsToFile() {
    ofstream file(filename);
    for (const auto& account : accounts) {
        file << account.toFileString() << endl;
    }
    file.close();
}

void BankManagementSystem::createAccount() {
    string name, type;
    double initialDeposit;
    
    cout << "\n╔═══════════════════════════════════════╗" << endl;
    cout << "║         CREATE NEW ACCOUNT            ║" << endl;
    cout << "╚═══════════════════════════════════════╝" << endl;
    
    cout << "Enter Account Holder Name: ";
    cin.ignore();
    getline(cin, name);
    
    cout << "Enter Account Type (Savings/Current/Fixed): ";
    getline(cin, type);
    
    cout << "Enter Initial Deposit Amount: $";
    cin >> initialDeposit;
    
    if (initialDeposit < 0) {
        cout << "Initial deposit cannot be negative!" << endl;
        return;
    }
    
    string accountNumber = generateAccountNumber();
    BankAccount newAccount(accountNumber, name, type, initialDeposit);
    accounts.push_back(newAccount);
    
    saveAccountsToFile();
    
    cout << "\nAccount created successfully!" << endl;
    cout << "Your Account Number is: " << accountNumber << endl;
}

void BankManagementSystem::displayAccount() {
    string accountNumber;
    cout << "\nEnter Account Number: ";
    cin >> accountNumber;
    
    int index = findAccount(accountNumber);
    if (index != -1) {
        accounts[index].displayAccount();
    } else {
        cout << "Account not found!" << endl;
    }
}

void BankManagementSystem::depositMoney() {
    string accountNumber;
    double amount;
    
    cout << "\nEnter Account Number: ";
    cin >> accountNumber;
    
    int index = findAccount(accountNumber);
    if (index == -1) {
        cout << "Account not found!" << endl;
        return;
    }
    
    cout << "Current Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << endl;
    cout << "Enter Amount to Deposit: $";
    cin >> amount;
    
    if (accounts[index].deposit(amount)) {
        saveAccountsToFile();
        cout << "Amount deposited successfully!" << endl;
        cout << "New Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << endl;
    } else {
        cout << "Invalid deposit amount!" << endl;
    }
}

void BankManagementSystem::withdrawMoney() {
    string accountNumber;
    double amount;
    
    cout << "\nEnter Account Number: ";
    cin >> accountNumber;
    
    int index = findAccount(accountNumber);
    if (index == -1) {
        cout << "Account not found!" << endl;
        return;
    }
    
    cout << "Current Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << endl;
    cout << "Enter Amount to Withdraw: $";
    cin >> amount;
    
    if (accounts[index].withdraw(amount)) {
        saveAccountsToFile();
        cout << "Amount withdrawn successfully!" << endl;
        cout << "New Balance: $" << fixed << setprecision(2) << accounts[index].getBalance() << endl;
    } else {
        cout << "Invalid withdrawal amount or insufficient balance!" << endl;
    }
}

void BankManagementSystem::displayAllAccounts() {
    if (accounts.empty()) {
        cout << "\nNo accounts found!" << endl;
        return;
    }
    
    cout << "\n╔═══════════════════════════════════════╗" << endl;
    cout << "║              ALL ACCOUNTS             ║" << endl;
    cout << "╚═══════════════════════════════════════╝" << endl;
    
    cout << left << setw(12) << "Acc Number" 
         << setw(20) << "Name" 
         << setw(12) << "Type" 
         << setw(12) << "Balance" << endl;
    cout << string(56, '-') << endl;
    
    for (const auto& account : accounts) {
        cout << left << setw(12) << account.getAccountNumber()
             << setw(20) << account.getAccountHolderName().substr(0, 19)
             << setw(12) << account.getAccountType()
             << "$" << setw(11) << fixed << setprecision(2) << account.getBalance() << endl;
    }
}

void BankManagementSystem::modifyAccount() {
    string accountNumber;
    cout << "\nEnter Account Number to Modify: ";
    cin >> accountNumber;
    
    int index = findAccount(accountNumber);
    if (index == -1) {
        cout << "Account not found!" << endl;
        return;
    }
    
    cout << "\nCurrent Account Details:" << endl;
    accounts[index].displayAccount();
    
    string newName, newType;
    cout << "\nEnter New Account Holder Name: ";
    cin.ignore();
    getline(cin, newName);
    
    cout << "Enter New Account Type: ";
    getline(cin, newType);
    
    accounts[index].setAccountHolderName(newName);
    accounts[index].setAccountType(newType);
    
    saveAccountsToFile();
    cout << "Account modified successfully!" << endl;
}

void BankManagementSystem::deleteAccount() {
    string accountNumber;
    cout << "\nEnter Account Number to Delete: ";
    cin >> accountNumber;
    
    int index = findAccount(accountNumber);
    if (index == -1) {
        cout << "Account not found!" << endl;
        return;
    }
    
    cout << "\nAccount to be deleted:" << endl;
    accounts[index].displayAccount();
    
    char confirm;
    cout << "\nAre you sure you want to delete this account? (y/n): ";
    cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        accounts.erase(accounts.begin() + index);
        saveAccountsToFile();
        cout << "Account deleted successfully!" << endl;
    } else {
        cout << "Account deletion cancelled!" << endl;
    }
}

void BankManagementSystem::displayMenu() {
    cout << "\n╔═══════════════════════════════════════╗" << endl;
    cout << "║        BANK MANAGEMENT SYSTEM         ║" << endl;
    cout << "╠═══════════════════════════════════════╣" << endl;
    cout << "║ 1. Create New Account                 ║" << endl;
    cout << "║ 2. Display Account Details            ║" << endl;
    cout << "║ 3. Deposit Money                      ║" << endl;
    cout << "║ 4. Withdraw Money                     ║" << endl;
    cout << "║ 5. Display All Accounts               ║" << endl;
    cout << "║ 6. Modify Account                     ║" << endl;
    cout << "║ 7. Delete Account                     ║" << endl;
    cout << "║ 8. Exit                               ║" << endl;
    cout << "╚═══════════════════════════════════════╝" << endl;
    cout << "Enter your choice: ";
}

void BankManagementSystem::run() {
    loadAccountsFromFile();
    
    int choice;
    do {
        displayMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                displayAccount();
                break;
            case 3:
                depositMoney();
                break;
            case 4:
                withdrawMoney();
                break;
            case 5:
                displayAllAccounts();
                break;
            case 6:
                modifyAccount();
                break;
            case 7:
                deleteAccount();
                break;
            case 8:
                cout << "\nThank you for using Bank Management System!" << endl;
                saveAccountsToFile();
                break;
            default:
                cout << "Invalid choice! Please try again." << endl;
        }
        
        if (choice != 8) {
            cout << "\nPress Enter to continue...";
            cin.ignore();
            cin.get();
            system("clear");
        }
        
    } while (choice != 8);
}

int main() {
    BankManagementSystem bms;
    bms.run();
    return 0;
}
