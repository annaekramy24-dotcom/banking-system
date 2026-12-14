#include "AdminManager.h"
#include <iostream>
#include "ClientManager.h"
#include "Empolyee Manager.h"
#include "File Manager.h"
#include "Input.h"
using namespace std;


bool AdminManager::AdminOptions(Admin* admin) {
    FileManager fm;

    printAdminMenu();
    cout << "Enter your choice: ";

    int choice;
    if (!(cin >> choice)) {
        if (cin.eof())
            return false;       // input ended: log out
        cin.clear();
        skipRestOfLine();
        cout << "Invalid choice" << endl;
        return true;
    }
    skipRestOfLine();

    switch (choice) {
    case 1:  EmployeeManager::newClient(admin); break;
    case 2:  EmployeeManager::listAllClients(admin); break;
    case 3:  EmployeeManager::searchForClient(admin); break;
    case 4:  EmployeeManager::editClientInfo(admin); break;
    case 5:  newEmployee(admin); break;
    case 6:  listAllEmployees(admin); break;
    case 7:  searchForEmployee(admin); break;
    case 8:  editEmployeeInfo(admin); break;
    case 9:  admin->display(); break;
    case 10:
        ClientManager::updatePassword(admin);
        fm.UpdateAdmin();
        break;
    case 11: return false;
    default: cout << "Invalid choice" << endl; break;
    }

    return true;
}
void AdminManager::printAdminMenu() {
    cout << "\n===== Admin Menu =====\n";
    cout << "1. Add New Client\n";
    cout << "2. List All Clients\n";
    cout << "3. Search for Client\n";
    cout << "4. Edit Client Information\n";
    cout << "5. Add New Employee\n";
    cout << "6. List All Employees\n";
    cout << "7. Search for Employee\n";
    cout << "8. Edit Employee Information\n";
    cout << "9. Display Admin Information\n";
    cout << "10. Update Password\n";
    cout << "11. Logout\n";
}

Admin* AdminManager::login(int id, string password) {
    FileManager fm;
    vector<Admin> admins = fm.getAllAdmins();

    for (int i = 0; i < admins.size(); i++) {
        if (admins[i].getId() == id &&
            admins[i].getPassword() == password) {
            return new Admin(admins[i]);
        }
    }

    return nullptr;
}
void AdminManager::newEmployee(Admin* admin) {
    if (admin == nullptr) return;

    Employee employee;
    string text;
    double salary;

    while (true) {
        if (!readText("Enter employee name: ", text)) return;
        if (employee.setName(text)) break;
        cout << "Invalid name" << endl;
    }

    while (true) {
        if (!readText("Enter employee password: ", text)) return;
        if (employee.setPassword(text)) break;
        cout << "Invalid password" << endl;
    }

    while (true) {
        if (!readDouble("Enter employee salary: ", salary)) return;
        if (employee.setSalary(salary)) break;
        cout << "Invalid salary" << endl;
    }

    admin->addEmployee(employee);
}

void AdminManager::listAllEmployees(Admin* admin) {
    if (admin != nullptr)
        admin->listEmployee();
}

void AdminManager::searchForEmployee(Admin* admin) {
    if (admin == nullptr) return;

    double id;
    if (!readDouble("Enter Employee ID: ", id)) return;

    Employee* employee = admin->searchEmployee(static_cast<int>(id));
    if (employee == nullptr)
        cout << "Employee not found" << endl;
    else
        employee->display();
}

void AdminManager::editEmployeeInfo(Admin* admin) {
    if (admin == nullptr) return;

    double id, salary;
    string name, password;

    if (!readDouble("Enter Employee ID: ", id)) return;

    if (admin->searchEmployee(static_cast<int>(id)) == nullptr) {
        cout << "Employee not found" << endl;
        return;
    }

    if (!readText("Enter new name: ", name)) return;
    if (!readText("Enter new password: ", password)) return;
    if (!readDouble("Enter new salary: ", salary)) return;

    admin->editEmployee(static_cast<int>(id), name, password, salary);
}