#include "Employee.h"
#include <iostream>
#include "File Manager.h"
using namespace std;

vector<Employee> Employee::employees;

double Employee::getSalary() const {
    return salary;
}

void Employee::display() const {
    cout << "Employee ID: " << getId() << endl;
    cout << "Employee Name: " << getName() << endl;
    cout << "Employee Salary: " << salary << endl;
}

void Employee::addClient(Client& client) {
    FileManager fm;
 
    client.setId(Client::clients.empty() ? 1 : Client::clients.back().getId() + 1);
    fm.addClient(client);
    cout << "Client added with ID: " << client.getId() << endl;
}

Client* Employee::searchClient(int id) {
    for (size_t i = 0; i < Client::clients.size(); i++) {
        if (Client::clients[i].getId() == id)
            return &Client::clients[i];
    }
    return nullptr;
}

void Employee::listClient() {
    if (Client::clients.empty()) {
        cout << "No clients found" << endl;
        return;
    }
    for (size_t i = 0; i < Client::clients.size(); i++) {
        Client::clients[i].display();
        cout << "-------------------" << endl;
    }
}

void Employee::editClient(int id, string name, string password, double balance) {
    Client* found = searchClient(id);
    if (found == nullptr) {
        cout << "Client not found" << endl;
        return;
    }

    Client updated = *found;
    if (!updated.setName(name) || !updated.setPassword(password) || !updated.setBalance(balance)) {
        cout << "Invalid data, client was not updated" << endl;
        return;
    }

    *found = updated;       
    FileManager fm;
    fm.UpdateClient();          
    cout << "Client updated" << endl;
}