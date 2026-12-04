#pragma once
#include <string>
#include <vector>
#include "Person.h"
#include "Client.h"
#include "Validation.h"
using namespace std;

class Employee : public Person {
private:
    double salary = 5000;

public:
    // All employees currently in memory (loaded from employees.txt at start-up)
    static vector<Employee> employees;

    bool setSalary(double s) {
        if (Validation::checkSalary(s)) {
            salary = s;
            return true;
        }
        return false;
    }

    double getSalary() const;
    void display() const;

    // ---- Phase 2 (5.6): employee management operations (defined in Employee.cpp) ----
    void addClient(Client& client);
    Client* searchClient(int id);   // points INTO Client::clients (do not delete) or nullptr
    void listClient();
    void editClient(int id, string name, string password, double balance);
};