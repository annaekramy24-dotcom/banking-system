#include "Empolyee Manager.h"
#include <iostream>
#include <limits>
#include "ClientManager.h"
#include "File Manager.h"
#include "Input.h"
using namespace std;

void EmployeeManager::printEmployeeMenu() {
    cout << "\n========== Employee Menu ==========\n";
    cout << "1. Add New Client\n";
    cout << "2. List All Clients\n";
    cout << "3. Search For Client\n";
    cout << "4. Edit Client Information\n";
    cout << "5. Display My Information\n";
    cout << "6. Update Password\n";
    cout << "7. Logout\n";
    cout << "Enter your choice: ";
}

void EmployeeManager::newClient(Employee* employee) {
    if (employee == nullptr) {
        cout << "Invalid employee\n";
        return;
    }

    Client client;
    string text;
    double value;

    while (true) {
        if (!readText("Enter client name: ", text)) return;
        if (client.setName(text)) break;
        cout << "Invalid name (letters and spaces only, 3-40 characters)\n";
    }

    while (true) {
        if (!readText("Enter client password: ", text)) return;
        if (client.setPassword(text)) break;
        cout << "Invalid password (8-20 characters, no spaces)\n";
    }

    while (true) {
        if (!readDouble("Enter initial balance (minimum 1500): ", value)) return;
        if (client.setBalance(value)) break;
        cout << "Balance must be at least 1500\n";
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

    double id;
    if (!readDouble("Enter Client ID: ", id)) return;

    Client* found = employee->searchClient((int)id);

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

    double id, balance;
    string name, password;

    if (!readDouble("Enter Client ID: ", id)) return;

    if (employee->searchClient((int)id) == nullptr) {
        cout << "Client not found\n";
        return;
    }

    if (!readText("Enter new name: ", name)) return;
    if (!readText("Enter new password: ", password)) return;
    if (!readDouble("Enter new balance: ", balance)) return;

    employee->editClient((int)id, name, password, balance);   // checks the data and saves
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
        if (cin.eof())
            return false;       // input ended: log out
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
        employee->display();
        break;
    case 6: {
        ClientManager::updatePassword(employee);
        FileManager fm;
        fm.UpdateEmployee();
        break;
    }
    case 7:
        return false;
    default:
        cout << "Invalid choice\n";
        break;
    }

    return true;
}