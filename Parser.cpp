#include "Parser.h"
#include <stdexcept>
using namespace std;

vector<string> Parser::split(string line) { //string stream
    vector<string> parts;
    string current;
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == FIELD_DELIMITER) {
            parts.push_back(current);
            current.clear();
        } else {
            current += line[i];
        }
    }
    parts.push_back(current);
    return parts;
}


static string joinPassword(const vector<string>& parts) {
    string password = parts[2];
    for (size_t i = 3; i + 1 < parts.size(); i++)
        password += FIELD_DELIMITER + parts[i];
    return password;
}

Client Parser::parseToClient(string line) {
    vector<string> parts = split(line);
    if (parts.size() < 4)
        throw invalid_argument("Invalid client line: " + line);

    int id;
    double balance;
    try {
        id = stoi(p[0]);
        value = stod(p[3]);
    } catch (...) {
        id = 0;
        value = 0.0;
        return false;
    }

    name = p[1];
    password = p[2];
    return true;
}

Client Parser::parseToClient(string line) {
    Client c;
    int id = 0;
    string name, password;
    double balance = 0.0;

    if (!unpack(line, id, name, password, balance))
        return c;

    c.setId(id);
    if (!c.setName(parts[1]) || !c.setPassword(joinPassword(parts)) || !c.setBalance(balance))
        throw invalid_argument("Invalid client data: " + line);
    return c;
}

Employee Parser::parseToEmployee(string line) {
    vector<string> parts = split(line);
    if (parts.size() < 4)
        throw invalid_argument("Invalid employee line: " + line);

    int id;
    double salary;
    try {
        id = stoi(parts[0]);
        salary = stod(parts[parts.size() - 1]);
    } catch (...) {
        throw invalid_argument("Invalid employee line: " + line);
    }
    if (id <= 0)
        throw invalid_argument("Invalid employee id: " + line);

    Employee e;
    e.setId(id);
    if (!e.setName(parts[1]) || !e.setPassword(joinPassword(parts)) || !e.setSalary(salary))
        throw invalid_argument("Invalid employee data: " + line);
    return e;
}

Admin Parser::parseToAdmin(string line) {
    vector<string> parts = split(line);
    if (parts.size() < 4)
        throw invalid_argument("Invalid admin line: " + line);

    int id;
    double salary;
    try {
        id = stoi(parts[0]);
        salary = stod(parts[parts.size() - 1]);
    } catch (...) {
        throw invalid_argument("Invalid admin line: " + line);
    }
    if (id <= 0)
        throw invalid_argument("Invalid admin id: " + line);

    Admin a;
    a.setId(id);
    if (!a.setName(parts[1]) || !a.setPassword(joinPassword(parts)) || !a.setSalary(salary))
        throw invalid_argument("Invalid admin data: " + line);
    return a;
}