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
Employee* EmployeeManager::login(int id, string password) {
    for (size_t i = 0; i < Employee::employees.size(); i++) {
        if (Employee::employees[i].getId() == id &&
            Employee::employees[i].getPassword() == password) {
            return &Employee::employees[i];
        }
    }
    return nullptr;
}

bool EmployeeManager::employeeOptions(Employee* employee) {
    if (employee == nullptr) {
        cout << "Invalid employee\n";
        return false;
    }

    printEmployeeMenu();

    int choice;
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice\n";
        return true;
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    switch (choice) {
    case 1:
        newClient(employee);
        break;
    case 2:
        listAllClients(employee);
        break;
    case 3:
        searchForClient(employee);
        break;
    case 4:
        editClientInfo(employee);
        break;
    case 5:
        return false;
    default:
        cout << "Invalid choice\n";
        break;
    }

    return true;
}