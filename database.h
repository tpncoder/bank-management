#ifndef DATABASE_H
#define DATABASE_H

#include <string>
#include <vector>
#include "account.h"

class Database {
private:
    std::string fileName;
    std::vector<Account> load_accounts();
    int find_account(int acc_number, const std::vector<Account>& accounts);
    void write_accounts(const std::vector<Account>& accounts);
public:
    Database(std::string file);
    void add_account(const Account& account);
    void deposit(int acc_id, double amt);
    void withdraw(int acc_id, double amt);
    void check_balance(int acc_id);
    void remove_account(int acc_id);
};

#endif