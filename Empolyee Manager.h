
#pragma once
#include "Employee.h"

class EmployeeManager {
public:
    void printEmployeeMenu();
    void newClient(Employee* employee);
    void listAllClients(Employee* employee);
    void searchForClient(Employee* employee);
    void editClientInfo(Employee* employee);
};
