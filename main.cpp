#include <iostream>
#include <string>
#include "database.h"
#include "account.h"

void displayMenu() {
    std::cout << "\n===============================\n";
    std::cout << "    BANK MANAGEMENT SYSTEM     \n";
    std::cout << "===============================\n";
    std::cout << "1. Open Account\n";
    std::cout << "2. Deposit Money\n";
    std::cout << "3. Withdraw Money\n";
    std::cout << "4. Check Balance\n";
    std::cout << "5. Close Account\n";
    std::cout << "6. Exit\n";
    std::cout << "Enter your choice (1-6): ";
}

int main() {
    Database db("accounts");
    int choice;

    do {
        displayMenu();
        std::cin >> choice;

        // non-numeric input logic
        if (std::cin.fail()) {
            std::cin.clear(); 
            std::cin.ignore(10000, '\n'); 
            std::cout << "Invalid input. Please enter a valid number between 1 and 6.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                Account acc;
                std::cout << "Enter Account Number: ";
                std::cin >> acc.acc_number;
                
                std::cin.ignore(); // flush newline char
                std::cout << "Enter Account Holder Name: ";
                std::getline(std::cin, acc.name);

                std::cout << "Enter Initial Balance: ";
                std::cin >> acc.balance;

                db.add_account(acc);
                std::cout << "Account created successfully!\n";
                break;
            }
            case 2: {
                int id;
                double amount;
                std::cout << "Enter Account Number: ";
                std::cin >> id;
                std::cout << "Enter Deposit Amount: ";
                std::cin >> amount;
                
                db.deposit(id, amount);
                break;
            }
            case 3: {
                int id;
                double amount;
                std::cout << "Enter Account Number: ";
                std::cin >> id;
                std::cout << "Enter Withdrawal Amount: ";
                std::cin >> amount;
                
                db.withdraw(id, amount);
                break;
            }
            case 4: {
                int id;
                std::cout << "Enter Account Number: ";
                std::cin >> id;
                
                db.check_balance(id);
                break;
            }
            case 5: {
                int id;
                std::cout << "Enter Account Number to close: ";
                std::cin >> id;
                
                db.remove_account(id);
                break;
            }
            case 6:
                std::cout << "Thank you for banking with us. Goodbye!\n";
                break;
            default:
                std::cout << "Invalid choice! Please pick an option from 1 to 6.\n";
                break;
        }
    } while (choice != 6);

    return 0;
}