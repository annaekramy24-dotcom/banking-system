
#pragma once
#include "Employee.h"

class EmployeeManager {
public:
    static void printEmployeeMenu();
    static void newClient(Employee* employee);
    static void listAllClients(Employee* employee);
    static void searchForClient(Employee* employee);
    static void editClientInfo(Employee* employee);
};
