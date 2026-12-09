#include "Empolyee Manager.h"
#include <iostream>
#include <limits>
using namespace std;

void EmployeeManager::printEmployeeMenu() {
    cout << "\n========== Employee Menu ==========\n";
    cout << "1. Add New Client\n";
    cout << "2. List All Clients\n";
    cout << "3. Search For Client\n";
    cout << "4. Edit Client Information\n";
    cout << "5. Logout\n";
    cout << "Enter your choice: ";
}

void EmployeeManager::newClient(Employee* employee) {
    if (employee == nullptr) {
        cout << "Invalid employee\n";
        return;
    }

    string name, password;
    double balance;

    cout << "Enter client name: ";
    cin >> name;

    cout << "Enter password: ";
    cin >> password;

    cout << "Enter initial balance: ";
    if (!(cin >> balance)) {
        cout << "Invalid balance input\n";
        cin.clear();
      
        return;
    }

    Client client;

    if (!client.setName(name)) {
        cout << "Invalid name\n";
        return;
    }

    if (!client.setPassword(password)) {
        cout << "Invalid password\n";
        return;
    }

    if (!client.setBalance(balance)) {
        cout << "Invalid balance\n";
        return;
    }

    employee->addClient(client);
}

void EmployeeManager::listAllClients(Employee* employee) {
    if (employee == nullptr) {
        cout << "Invalid employee\n";
        return;
    }

    employee->listClient();
}

void EmployeeManager::searchForClient(Employee* employee) {
    if (employee == nullptr) {
        cout << "Invalid employee\n";
        return;
    }

    int id;

    cout << "Enter Client ID: ";
    if (!(cin >> id)) {
        cout << "Invalid ID\n";
        cin.clear();
        
        return;
    }

    Client* found = employee->searchClient(id);

    if (found == nullptr) {
        cout << "Client not found\n";
    }
    else {
        found->display();
    }
}

void EmployeeManager::editClientInfo(Employee* employee) {
    if (employee == nullptr) {
        cout << "Invalid employee\n";
        return;
    }

    int id;
    string name, password;
    double balance;

    cout << "Enter Client ID: ";
    if (!(cin >> id)) {
        cout << "Invalid ID\n";
        cin.clear();
      
        return;
    }

    if (employee->searchClient(id) == nullptr) {
        cout << "Client not found\n";
        return;
    }

    cout << "Enter new name: ";
    cin >> name;

    cout << "Enter new password: ";
    cin >> password;

    cout << "Enter new balance: ";
    if (!(cin >> balance)) {
        cout << "Invalid balance\n";
        cin.clear();
    
        return;
    }

    employee->editClient(id, name, password, balance);
}
