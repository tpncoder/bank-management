#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>

using std::getline;

#include "database.h" 

Database::Database(std::string file) {
    fileName = file;
}

/* -------------- HELPER METHODS ------------------- */

int Database::find_account(int acc_number, const std::vector<Account>& accounts) {
    for(int i = 0; i < accounts.size(); i++) {
        if(accounts[i].acc_number == acc_number) {
            return i;
        }
    }

    std::cerr << "account number not found";
    return -1;
}

std::vector<Account> Database::load_accounts() {
    std::string line;
    std::ifstream file(fileName + ".txt");
    std::vector<Account> accounts;
    
    while(getline(file, line)) {
        std::istringstream data(line);
        std::string acc_number, balance, name;

        if(getline(data, acc_number, ',') && getline(data, name, ',') && getline(data, balance)) {
            Account s;

            s.acc_number = std::stoi(acc_number);
            s.name = name;
            s.balance = std::stod(balance);

            accounts.push_back(s);
        }
    }

    file.close();

    return accounts;
}

void Database::write_accounts(const std::vector<Account>& accounts) {
    std::ofstream file(fileName + ".txt");

    if(!file.is_open()) { 
        std::cerr << "db file not found";
        return;
    }
    
    for(const auto& account : accounts) {
        file << account.acc_number << "," << account.name << "," << account.balance << std::endl;
    }

    file.close();
}

/* --------------------------------- */

void Database::add_account(const Account& account) {
    std::ofstream file(fileName + ".txt", std::ios::app);

    if(!file.is_open()) { 
        std::cerr << "db file not found"; 
        return;
    }

    file << account.acc_number << "," << account.name << "," << account.balance << std::endl;

    file.close();
}

void Database::remove_account(int acc_number) {
    std::vector<Account> accounts = load_accounts();
    int found_index = find_account(acc_number, accounts);

    if(found_index == -1) {
        return;
    }

    accounts.erase(accounts.begin() + found_index);
    write_accounts(accounts);
}

void Database::deposit(int acc_number, double amt) {
    std::vector<Account> accounts = load_accounts();
    int found_index = find_account(acc_number, accounts);
    
    if(found_index == -1) {
        return;
    }

    accounts[found_index].balance += amt;
    write_accounts(accounts);
}

void Database::withdraw(int acc_number, double amt) {
    std::vector<Account> accounts = load_accounts();
    int found_index = find_account(acc_number, accounts);
    
    if(found_index == -1) {
        return;
    }

    if(amt < 0) {
        std::cerr << "invalid amount";
        return;
    }

    if(accounts[found_index].balance < amt) {
        std::cerr << "insufficient balance";
        return;
    }

    accounts[found_index].balance -= amt; 
    write_accounts(accounts);
}

void Database::check_balance(int acc_number) {
    std::vector<Account> accounts = load_accounts();
    int found_index = find_account(acc_number, accounts);
    
    if(found_index == -1) {
        return;
    }

    std::cout << "//==================================//" << std::endl
              << "Account Details" << std::endl
              << "Name: " << accounts[found_index].name << std::endl
              << "Balance: " << accounts[found_index].balance << std::endl;
}