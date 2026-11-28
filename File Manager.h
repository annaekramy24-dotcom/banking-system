#pragma once
#include <vector>
#include "DataSourceInterface.h"
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
using namespace std;

class FileManager : public DataSourceInterface
{
public:
    void addClient(Client obj) override;
    void addEmployee(Employee obj) override;
    void addAdmin(Admin obj) override;

    vector<Client> getAllClients() override;
    vector<Employee> getAllEmployees() override;
    vector<Admin> getAllAdmins() override;

    vector<Client> fetchAllClients() { return getAllClients(); }
    vector<Employee> fetchAllEmployees() { return getAllEmployees(); }
    vector<Admin> fetchAllAdmins() { return getAllAdmins(); }

    void removeAllClients() override;
    void removeAllEmployees() override;
    void removeAllAdmins() override;

    void updateClient(Client obj);
    void updateEmployee(Employee obj);
    void updateAdmin(Admin obj);
};
