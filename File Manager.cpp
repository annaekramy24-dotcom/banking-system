#include "File Manager.h"
#include "FilesHelper.h"
using namespace std;

// ---- add ----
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
    vector<Client> all = Client::clients;
    Client::clients.clear();
    removeAllClients();                
    for (size_t i = 0; i < all.size(); i++)
        addClient(all[i]);
}

void FileManager::UpdateEmployee() {
    vector<Employee> all = Employee::employees;
    Employee::employees.clear();
    removeAllEmployees();              
    for (size_t i = 0; i < all.size(); i++)
        addEmployee(all[i]);
}

void FileManager::UpdateAdmin() {
    vector<Admin> all = Admin::admins;
    Admin::admins.clear();
    removeAllAdmins();                
    for (size_t i = 0; i < all.size(); i++)
        addAdmin(all[i]);
}