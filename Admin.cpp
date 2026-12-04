#include "Admin.h"
#include "File Manager.h"
using namespace std;

vector<Admin> Admin::admins;

// ---- 5.7 client management (reuse the Employee implementation) ----
Client* Admin::searchClient(int id) {
    return Employee::searchClient(id);
}

void Admin::listClient() {
    Employee::listClient();
}

void Admin::editClient(int id, string name, string password, double balance) {
    Employee::editClient(id, name, password, balance);
}

// ---- 5.7 employee management ----
void Admin::addEmployee(Employee& employee) {
    FileManager fm;
    employee.setId(Employee::employees.empty() ? 1 : Employee::employees.back().getId() + 1);
    fm.addEmployee(employee);   // goes into Employee::employees and into employees.txt
    cout << "Employee added with ID: " << employee.getId() << endl;
}

Employee* Admin::searchEmployee(int id) {
    for (size_t i = 0; i < Employee::employees.size(); i++) {
        if (Employee::employees[i].getId() == id)
            return &Employee::employees[i];
    }
    return nullptr;
}

void Admin::listEmployee() {
    if (Employee::employees.empty()) {
        cout << "No employees found" << endl;
        return;
    }
    for (size_t i = 0; i < Employee::employees.size(); i++) {
        Employee::employees[i].display();
        cout << "-------------------" << endl;
    }
}

void Admin::editEmployee(int id, string name, string password, double salary) {
    Employee* found = searchEmployee(id);
    if (found == nullptr) {
        cout << "Employee not found" << endl;
        return;
    }

    Employee updated = *found;
    if (!updated.setName(name) || !updated.setPassword(password) || !updated.setSalary(salary)) {
        cout << "Invalid data, employee was not updated" << endl;
        return;
    }

    *found = updated;             
    FileManager fm;
    fm.UpdateEmployee();          
    cout << "Employee updated" << endl;
}