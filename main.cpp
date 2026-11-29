#include <iostream>
#include "Admin.h"
#include "File Manager.h"
#include "FilesHelper.h"
using namespace std;

int main() {
    FileManager fm;


    fm.removeAllClients();
    fm.removeAllEmployees();
    fm.removeAllAdmins();

    Admin admin;
    admin.setId(FilesHelper::getLast(ADMINS_LAST_ID_FILE) + 1);
    admin.setName("Admin One");
    admin.setPassword("admin@123");
    admin.setSalary(9000);
    fm.addAdmin(admin);


    Employee emp;
    emp.setName("Mona Samir");
    emp.setPassword("mona&pass1");   
    emp.setSalary(6000);
    admin.addEmployee(emp);

  
    Client c1, c2;
    c1.setName("Ahmed Ali");  c1.setPassword("pass@1234"); c1.setBalance(5000);
    c2.setName("Sara Hassan"); c2.setPassword("secret#99"); c2.setBalance(2000);
    emp.addClient(c1);
    emp.addClient(c2);

    cout << "\n--- All clients ---" << endl;
    emp.listClient();

    cout << "\n--- Edit client 1 (admin) ---" << endl;
    admin.editClient(1, "Ahmed Hassan", "newpass123", 8000);
    admin.editClient(1, "A", "newpass123", 8000);    // invalid name
    admin.editClient(99, "Nobody", "newpass123", 8000); // not found

    cout << "\n--- Transfer 1000 from client 1 to client 2, then save ---" << endl;
    Client* a = emp.searchClient(1);
    Client* b = emp.searchClient(2);
    if (a && b) {
        a->transferTo(1000, *b);
        fm.updateClient(*a);
        fm.updateClient(*b);
    }
    delete a;
    delete b;
    emp.listClient();

    cout << "\n--- Employees (admin) ---" << endl;
    admin.editEmployee(1, "Mona Samir Ali", "monapass123", 7000);
    admin.listEmployee();

    return 0;
}