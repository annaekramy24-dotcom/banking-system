#include "File Manager.h"
#include "FilesHelper.h"
#include <fstream>
#include <iomanip>
#include "Parser.h"
using namespace std;

void FileManager::addClient(Client obj)
{
    FilesHelper::saveClient(obj);
}

void FileManager::addEmployee(Employee obj)
{
    FilesHelper::saveEmployee(EMPLOYEES_FILE, EMPLOYEES_LAST_ID_FILE, obj);
}

void FileManager::addAdmin(Admin obj)
{
    FilesHelper::saveEmployee(ADMINS_FILE, ADMINS_LAST_ID_FILE, obj);
}

vector<Client> FileManager::getAllClients()
{
    FilesHelper::fetchClients();
    return FilesHelper::clients;
}

vector<Employee> FileManager::getAllEmployees()
{
    FilesHelper::fetchEmployees();
    return FilesHelper::employees;
}

vector<Admin> FileManager::getAllAdmins()
{
    FilesHelper::fetchAdmins();
    return FilesHelper::admins;
}

void FileManager::removeAllClients()
{
    FilesHelper::clearFile(CLIENTS_FILE, CLIENTS_LAST_ID_FILE);
}

void FileManager::removeAllEmployees()
{
    FilesHelper::clearFile(EMPLOYEES_FILE, EMPLOYEES_LAST_ID_FILE);
}

void FileManager::removeAllAdmins()
{
    FilesHelper::clearFile(ADMINS_FILE, ADMINS_LAST_ID_FILE);
}

void FileManager::updateClient(Client obj) ///logic
{
    FilesHelper::fetchClients();

    for (int i = 0; i < FilesHelper::clients.size(); i++)
    {
        if (FilesHelper::clients[i].getId() == obj.getId())
        {
            FilesHelper::clients[i] = obj;
            break;
        }
    }
    ofstream out(CLIENTS_FILE);

    for (int i = 0; i < FilesHelper::clients.size(); i++)
    {
        Client c = FilesHelper::clients[i];

        out << c.getId() << FIELD_DELIMITER
            << c.getName() << FIELD_DELIMITER
            << c.getPassword() << FIELD_DELIMITER
            << fixed << setprecision(2) << c.getBalance() << endl;
    }
}

void FileManager::updateEmployee(Employee obj)
{
    FilesHelper::fetchEmployees();

    for (int i = 0; i < FilesHelper::employees.size(); i++)
    {
        if (FilesHelper::employees[i].getId() == obj.getId())
        {
            FilesHelper::employees[i] = obj;
            break;
        }
    }

    ofstream out(EMPLOYEES_FILE);

    for (int i = 0; i < FilesHelper::employees.size(); i++)
    {
        Employee e = FilesHelper::employees[i];

        out << e.getId() << FIELD_DELIMITER
            << e.getName() << FIELD_DELIMITER
            << e.getPassword() << FIELD_DELIMITER
            << fixed << setprecision(2) << e.getSalary() << endl;
    }
}

void FileManager::updateAdmin(Admin obj)
{
    FilesHelper::fetchAdmins();

    for (int i = 0; i < FilesHelper::admins.size(); i++)
    {
        if (FilesHelper::admins[i].getId() == obj.getId())
        {
            FilesHelper::admins[i] = obj;
            break;
        }
    }

    ofstream out(ADMINS_FILE);

    for (int i = 0; i < FilesHelper::admins.size(); i++)
    {
        Admin a = FilesHelper::admins[i];

        out << a.getId() << FIELD_DELIMITER
            << a.getName() << FIELD_DELIMITER
            << a.getPassword() << FIELD_DELIMITER
            << fixed << setprecision(2) << a.getSalary() << endl;
    }
}