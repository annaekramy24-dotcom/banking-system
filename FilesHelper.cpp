#include "FilesHelper.h"
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include "Parser.h"
using namespace std;

static void appendLine(const string& fileName, int id, const string& name,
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

void FilesHelper::saveLast(string fileName, int id) {
    ofstream out(fileName.c_str());
    out << id;
}

int FilesHelper::getLast(string fileName) {
    ifstream in(fileName.c_str());
    int id = 0;

    if (!(in >> id))
        id = 0;

    in.close();
    return id;
}

void FilesHelper::saveClient(Client c) {
    appendLine(CLIENTS_FILE, c.getId(), c.getName(), c.getPassword(), c.getBalance());
    saveLast(CLIENTS_LAST_ID_FILE, c.getId());
}

void FilesHelper::saveEmployee(string fileName, string lastIdFile, Employee e) {
    appendLine(fileName, e.getId(), e.getName(), e.getPassword(), e.getSalary());
    saveLast(lastIdFile, e.getId());
}

void FilesHelper::fetchClients() {
    Client::clients.clear();
    ifstream in(CLIENTS_FILE.c_str());
    string line;
    while (readLine(in, line)) {
        try {
            Client::clients.push_back(Parser::parseToClient(line));
        } catch (const invalid_argument& e) {
            cerr << "Skipped bad line in " << CLIENTS_FILE << ": " << e.what() << endl;
        }
    }
}

void FilesHelper::fetchEmployees() {
    Employee::employees.clear();
    ifstream in(EMPLOYEES_FILE.c_str());
    string line;
    while (readLine(in, line)) {
        try {
            Employee::employees.push_back(Parser::parseToEmployee(line));
        } catch (const invalid_argument& e) {
            cerr << "Skipped bad line in " << EMPLOYEES_FILE << ": " << e.what() << endl;
        }
    }
}

void FilesHelper::fetchAdmins() {
    Admin::admins.clear();
    ifstream in(ADMINS_FILE.c_str());
    string line;
    while (readLine(in, line)) {
        try {
            Admin::admins.push_back(Parser::parseToAdmin(line));
        } catch (const invalid_argument& e) {
            cerr << "Skipped bad line in " << ADMINS_FILE << ": " << e.what() << endl;
        }
    }
}

void FilesHelper::clearFile(string fileName, string lastIdFile) {
    ofstream out(fileName.c_str(), ios::trunc);
    saveLast(lastIdFile, 0);

    if (fileName == CLIENTS_FILE)
        clients.clear();

    else if (fileName == EMPLOYEES_FILE)
        employees.clear();

    else if (fileName == ADMINS_FILE)
        admins.clear();
}
