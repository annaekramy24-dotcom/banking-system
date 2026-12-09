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