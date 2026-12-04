#include "File Manager.h"
#include "FilesHelper.h"
using namespace std;


void FileManager::addClient(Client obj) {
    Client::clients.push_back(obj);
    FilesHelper::saveClient(obj);                                           
}

void FileManager::addEmployee(Employee obj) {
    Employee::employees.push_back(obj);
    FilesHelper::saveEmployee(EMPLOYEES_FILE, EMPLOYEES_LAST_ID_FILE, obj); 
}

void FileManager::addAdmin(Admin obj) {
    Admin::admins.push_back(obj);
    FilesHelper::saveEmployee(ADMINS_FILE, ADMINS_LAST_ID_FILE, obj);       
}


vector<Client> FileManager::getAllClients() { return Client::clients; }
vector<Employee> FileManager::getAllEmployees() { return Employee::employees; }
vector<Admin> FileManager::getAllAdmins() { return Admin::admins; }


vector<Client> FileManager::fetchAllClients() {
    FilesHelper::fetchClients();
    return Client::clients;
}

vector<Employee> FileManager::fetchAllEmployees() {
    FilesHelper::fetchEmployees();
    return Employee::employees;
}

vector<Admin> FileManager::fetchAllAdmins() {
    FilesHelper::fetchAdmins();
    return Admin::admins;
}


void FileManager::removeAllClients() {
    FilesHelper::clearFile(CLIENTS_FILE, CLIENTS_LAST_ID_FILE);
}

void FileManager::removeAllEmployees() {
    FilesHelper::clearFile(EMPLOYEES_FILE, EMPLOYEES_LAST_ID_FILE);
}

void FileManager::removeAllAdmins() {
    FilesHelper::clearFile(ADMINS_FILE, ADMINS_LAST_ID_FILE);
}

void FileManager::UpdateClient() {
    FilesHelper::clearFile(CLIENTS_FILE, CLIENTS_LAST_ID_FILE);
    for (size_t i = 0; i < Client::clients.size(); i++)
        FilesHelper::saveClient(Client::clients[i]);
}

void FileManager::UpdateEmployee() {
    FilesHelper::clearFile(EMPLOYEES_FILE, EMPLOYEES_LAST_ID_FILE);
    for (size_t i = 0; i < Employee::employees.size(); i++)
        FilesHelper::saveEmployee(EMPLOYEES_FILE, EMPLOYEES_LAST_ID_FILE, Employee::employees[i]);
}

void FileManager::UpdateAdmin() {
    FilesHelper::clearFile(ADMINS_FILE, ADMINS_LAST_ID_FILE);
    for (size_t i = 0; i < Admin::admins.size(); i++)
        FilesHelper::saveEmployee(ADMINS_FILE, ADMINS_LAST_ID_FILE, Admin::admins[i]);
}