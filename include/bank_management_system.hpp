#ifndef BANK_MANAGEMENT_SYSTEM_HPP
#define BANK_MANAGEMENT_SYSTEM_HPP

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <ctime>

using namespace std;

class BankAccount {
private:
    string accountNumber;
    string accountHolderName;
    string accountType;
    double balance;
    string dateCreated;
    
public:
    BankAccount(string accNum, string name, string type, double initialBalance);
    BankAccount();
    
    string getAccountNumber() const;
    string getAccountHolderName() const;
    string getAccountType() const;
    double getBalance() const;
    string getDateCreated() const;
    
    void setAccountHolderName(string name);
    void setAccountType(string type);
    
    bool deposit(double amount);
    bool withdraw(double amount);
    void displayAccount() const;
    string toFileString() const;
    void fromFileString(const string& line);
};

class BankManagementSystem {
private:
    vector<BankAccount> accounts;
    const string filename = "data/bank_accounts.txt";
    
    string generateAccountNumber();
    int findAccount(const string& accountNumber);
    
public:
    void loadAccountsFromFile();
    void saveAccountsToFile();
    void createAccount();
    void displayAccount();
    void depositMoney();
    void withdrawMoney();
    void displayAllAccounts();
    void modifyAccount();
    void deleteAccount();
    void displayMenu();
    void run();
};

#endif
