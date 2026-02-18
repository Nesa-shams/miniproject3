#include "../include/BankSystem.h"

int main() {
    BankSystem bank;

    bank.addCustomer(1, "Ali");
    bank.addCustomer(2, "Sara");

    bank.createAccount(1, 100, "Ali", 1000, Account::Type::SAVINGS);
    bank.createAccount(2, 200, "Sara", 500, Account::Type::CHECKING);

    bank.deposit(1, 100, 300);
    bank.withdraw(2, 200, 100);
    bank.transfer(1, 100, 2, 200, 200);

    bank.printReport();
    return 0;
}
