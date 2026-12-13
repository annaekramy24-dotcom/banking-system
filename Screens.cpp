#include "Screens.h"
#include <iostream>
#include <string>
#include "Admin.h"
#include "AdminManager.h"
#include "Client.h"
#include "ClientManager.h"
#include "Employee.h"
#include "Empolyee Manager.h"
#include "File Manager.h"
#include "Input.h"
using namespace std;


int Screens::loginAs() {
    loginOptions();
    cout << "Enter your choice: ";

    int choice;
    if (!(cin >> choice)) {
        if (cin.eof())
            return 4;           // input ended: exit
        cin.clear();
        skipRestOfLine();
        return -1;
    }
    skipRestOfLine();
    return choice;
}

void Screens::loginScreen(int c) {
    double idValue;
    string password;

    if (!readDouble("Enter ID: ", idValue)) return;
    if (!readText("Enter password: ", password)) return;
    int id = (int)idValue;

    if (c == 1) {
        Client* client = ClientManager::login(id, password);
        if (client == nullptr) { cout << "Invalid ID or password" << endl; return; }
        cout << "Welcome, " << client->getName() << endl;
        while (client != nullptr && ClientManager::clientOptions(client))
            client = findClient(id);
        logout();
    }
    else if (c == 2) {
        Employee* employee = EmployeeManager::login(id, password);
        if (employee == nullptr) { cout << "Invalid ID or password" << endl; return; }
        cout << "Welcome, " << employee->getName() << endl;
        while (employee != nullptr && EmployeeManager::employeeOptions(employee))
            employee = findEmployee(id);
        logout();
    }
    else if (c == 3) {
        Admin* admin = AdminManager::login(id, password);
        if (admin == nullptr) { cout << "Invalid ID or password" << endl; return; }
        cout << "Welcome, " << admin->getName() << endl;
        while (admin != nullptr && AdminManager::AdminOptions(admin))
            admin = findAdmin(id);
        logout();
    }
}

void Screens::invalid(int c) {
    if (c == -1)
        cout << "Invalid input, please enter a number" << endl;
    else
        cout << "Invalid choice: " << c << endl;
}

void Screens::logout() {
    cout << "You have been logged out" << endl;
}

void Screens::runApp() {
    FileManager fm;

    // Load the files into the vectors
    fm.fetchAllClients();
    fm.fetchAllEmployees();
    fm.fetchAllAdmins();

    // First run: there must be at least one admin to log in with
    if (Admin::admins.empty()) {
        Admin admin;
        admin.setId(1);
        admin.setName("Default Admin");
        admin.setPassword("admin1234");
        admin.setSalary(10000);
        fm.addAdmin(admin);
        cout << "First run: default admin created (ID 1, password admin1234)" << endl;
    }
    static Client* findClient(int id) {
    for (size_t i = 0; i < Client::clients.size(); i++) {
        if (Client::clients[i].getId() == id)
            return &Client::clients[i];
    }
    return nullptr;
}

static Employee* findEmployee(int id) {
    for (size_t i = 0; i < Employee::employees.size(); i++) {
        if (Employee::employees[i].getId() == id)
            return &Employee::employees[i];
    }
    return nullptr;
}

static Admin* findAdmin(int id) {
    for (size_t i = 0; i < Admin::admins.size(); i++) {
        if (Admin::admins[i].getId() == id)
            return &Admin::admins[i];
    }
    return nullptr;
}

    bankName();
    welcome();

    while (true) {
        int c = loginAs();
        if (c == 4)
            break;
        if (c >= 1 && c <= 3)
            loginScreen(c);
        else
            invalid(c);
    }

    cout << "Goodbye" << endl;
}
void Screens::bankName() {
    cout << "=====================================\n";
    cout << "         ROUTE BANKING SYSTEM        \n";
    cout << "=====================================\n";
}

void Screens::welcome() {
    cout << "Welcome to our Bank System!\n";
}

void Screens::loginOptions() {
    cout << "\n--- Login As ---\n";
    cout << "1. Client\n";
    cout << "2. Employee\n";
    cout << "3. Admin\n";
    cout << "4. Exit\n";
}