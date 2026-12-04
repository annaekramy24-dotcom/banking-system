#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Employee.h"
#include "Validation.h"
using namespace std;

class Admin : public Employee {
public:

    static vector<Admin> admins;


    bool setName(string n) override {
        if (!Validation::checkName(n, 3, 20))
            return false;
        return Employee::setName(n);
    }

    void display() const {
        cout << "Admin ID: " << getId() << endl;
        cout << "Admin Name: " << getName() << endl;
        cout << "Admin Salary: " << getSalary() << endl;
    }

    Client* searchClient(int id);   
    void listClient();
    void editClient(int id, string name, string password, double balance);


    void addEmployee(Employee& employee);
    Employee* searchEmployee(int id);   
    void editEmployee(int id, string name, string password, double salary);
    void listEmployee();
};