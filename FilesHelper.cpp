#include "FilesHelper.h"   //calliing the headerfile that has the defintion of the class
#include <fstream>         //library that helps in reading and writing in files
#include <iomanip>         // 3lashan n7aded shakl el numbers
#include "Parser.h"        // calling the parser to convert the data from files into objects

using namespace std;
//defining the static vectors in fileshelper //3lashan newsal l FilesHelper::clients without making objects from fileshelper
//we used static because the vector belongs to the class itself not for every object made from the class
vector<Client> FilesHelper::clients;
vector<Employee> FilesHelper::employees;
vector<Admin> FilesHelper::admins;

//function to add new data in the last file
//we used static bec. the function inside the file without needing to call outside the cpp file
static void appendLine(const string& fileName, int id, const string& name,  //const string& : to read the name without changing it (refrence to the same string)
                       const string& password, double value) {
    ofstream out(fileName.c_str(), ios::app);

    out << id << FIELD_DELIMITER << name << FIELD_DELIMITER << password
        << FIELD_DELIMITER << fixed << setprecision(2) << value << endl;
}

static bool readLine(ifstream& in, string& line) {
    while (getline(in, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);

        if (!line.empty())
            return true;
    }

    return false;
}

// Person 1 methods

void FilesHelper::saveLast(string fileName, int id) {
    ofstream out(fileName.c_str());
    out << id;
}

int FilesHelper::getLast(string fileName) {
    ifstream in(fileName.c_str());

    int id = 0;

    if (in >> id)
        return id;

    return 0;
}

void FilesHelper::saveClient(Client c) {
    appendLine(CLIENTS_FILE, c.getId(), c.getName(),
               c.getPassword(), c.getBalance());

    saveLast(CLIENTS_LAST_ID_FILE, c.getId());
}

void FilesHelper::saveEmployee(string fileName, string lastIdFile, Employee e) {
    appendLine(fileName, e.getId(), e.getName(),
               e.getPassword(), e.getSalary());

    saveLast(lastIdFile, e.getId());
}

//jana's methods

void FilesHelper::fetchClients() {
    clients.clear();

    ifstream in(CLIENTS_FILE.c_str());

    if (!in.is_open())
        return;

    string line;

    while (readLine(in, line)) {
        Client c = Parser::parseToClient(line);

        if (c.getId() != 0)
            clients.push_back(c);
    }

    in.close();
}

void FilesHelper::fetchEmployees() {
    employees.clear();

    ifstream in(EMPLOYEES_FILE.c_str());

    if (!in.is_open())
        return;

    string line;

    while (readLine(in, line)) {
        Employee e = Parser::parseToEmployee(line);

        if (e.getId() != 0)
            employees.push_back(e);
    }

    in.close();
}

void FilesHelper::fetchAdmins() {
    admins.clear();

    ifstream in(ADMINS_FILE.c_str());

    if (!in.is_open())
        return;

    string line;

    while (readLine(in, line)) {
        Admin a = Parser::parseToAdmin(line);

        if (a.getId() != 0)
            admins.push_back(a);
    }

    in.close();
}

void FilesHelper::clearFile(string fileName, string lastIdFile) {
    ofstream out(fileName.c_str(), ios::trunc);

    if (!out.is_open())
        return;

    out.close();

    saveLast(lastIdFile, 0);

    if (fileName == CLIENTS_FILE)
        clients.clear();

    else if (fileName == EMPLOYEES_FILE)
        employees.clear();

    else if (fileName == ADMINS_FILE)
        admins.clear();
}