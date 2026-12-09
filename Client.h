#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Person.h"
#include "Validation.h"
using namespace std;

class Client : public Person {
private:
    double balance = 1500;

public:
    static vector<Client> clients;

    bool setBalance(double b);
    double getBalance() const;

    void deposit(double amount);
    void withdraw(double amount);
    void transferTo(double amount, Client& recipient);
    void checkBalance() const;
    void display() const;
};
