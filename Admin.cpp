#include "Admin.h"
#include "File Manager.h"
#include "FilesHelper.h"
using namespace std;

Client *Admin::searchClient(int id)
{
    return Employee::searchClient(id);
}

void Admin::listClient()
{
    Employee::listClient();
}

void Admin::editClient(int id, string name, string password, double balance)
{
    Employee::editClient(id, name, password, balance);
}

void Admin::addEmployee(Employee &employee)
{
    FileManager fm;
    fm.addEmployee(employee);
}

Employee *Admin::searchEmployee(int id)
{
    FilesHelper::fetchEmployees();

    for (int i = 0; i < FilesHelper::employees.size(); i++)
    {
        if (FilesHelper::employees[i].getId() == id)
        {
            return &FilesHelper::employees[i];
        }
    }
    return nullptr;
}

void Admin::listEmployee()
{
    FilesHelper::fetchEmployees();

    for (int i = 0; i < FilesHelper::employees.size(); i++)
    {
        FilesHelper::employees[i].display();
        cout << "------------------" << endl;
    }
}

void Admin::editEmployee(int id, string name, string password, double salary)
{
    Employee *employee = searchEmployee(id);

    if (employee == nullptr)
    {
        cout << "Employee not found!" << endl;
        return;
    }

    if (!employee->setName(name) ||
        !employee->setPassword(password) ||
        !employee->setSalary(salary))
    {
        cout << "Invalid data!" << endl;
        return;
    }

    FileManager fm;
    fm.updateEmployee(*employee);
}