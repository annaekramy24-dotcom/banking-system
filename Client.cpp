
#include "Client.h"

vector<Client> Client::clients;

bool Client::setBalance(double b) {
    if (Validation::checkBalance(b)) {
        balance = b;
        return true;
    }
    return false;
}

double Client::getBalance() const {
    return balance;
}

void Client::deposit(double amount) {
    if (amount > 0) {
        balance += amount;
        cout << "Deposit successful" << endl;
    }
    else {
        cout << "Invalid amount" << endl;
    }
}

void Client::withdraw(double amount) {
    if (amount > 0 && balance - amount >= 1500) {
        balance -= amount;
        cout << "Withdraw successful" << endl;
    }
    else {
        cout << "Insufficient balance" << endl;
    }
}

void Client::transferTo(double amount, Client& recipient) {
    if (amount <= 0) {
        cout << "Invalid amount" << endl;
    }
    else if (balance - amount < 1500) {
        cout << "Insufficient balance or minimum balance requirement (1500) not met" << endl;
    }
    else {
        balance -= amount;
        recipient.deposit(amount);
        cout << "Transfer successful" << endl;
    }
}

void Client::checkBalance() const {
    cout << "Current Balance: " << balance << endl;
}

void Client::display() const {
    cout << "Client ID: " << getId() << endl;
    cout << "Client Name: " << getName() << endl;
    cout << "Balance: " << balance << endl;
}

