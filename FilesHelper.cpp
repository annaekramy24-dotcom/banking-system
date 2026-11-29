#include "FilesHelper.h"   //calliing the headerfile that has the defintion of the class
#include <fstream>         //library that helps in reading and writing in files
#include <iomanip>         // 3lashan n7aded shakl el numbers   (set precision)
#include "Parser.h"        // calling the parser to convert the data from files into objects

using namespace std;
//defining the static vectors in fileshelper //3lashan newsal l FilesHelper::clients without making objects from fileshelper
//we used static because the vector belongs to the class itself not for every object made from the class
vector<Client> FilesHelper::clients;
vector<Employee> FilesHelper::employees;
vector<Admin> FilesHelper::admins;

//function to add new data in the last file
//we used static bec. the function inside the file without needing to call outside the cpp file
static void appendLine(const string& fileName, int id, const string& name,  //const string& : to read the name without changing it (refrence to the same string without copying)
                       const string& password, double value) {
    ofstream out(fileName.c_str(), ios::app); //ofstream: to write in files  //out: name of stream file 
    //filename: esm el file that will be opened  // .c_str(): converts strings to c style strings
    //ios::app : writes in the last file
    if (!out.is_open())
        return;

    out << id << FIELD_DELIMITER << name << FIELD_DELIMITER << password  //writing the data in th file
        << FIELD_DELIMITER << fixed << setprecision(2) << value << endl;
    out.close();
}

//function to read line from file
static bool readLine(ifstream& in, string& line) {  //ifstream& in:takes the files stram by refrence to read from it without changing it
  // string& line : takes string by refrence and put it in the line we read
    while (getline(in, line)) {  //reads the file line by line
        if (!line.empty() && line[line.size() - 1] == '\r') // check if the line is empty (/r)
            line.erase(line.size() - 1);  //law el line msh fady return true

        if (!line.empty())
            return true;
    }

    return false;
}

void FilesHelper::saveLast(string fileName, int id) { // saves the last id in a lonely file
    ofstream out(fileName.c_str(), ios::trunc);   //opens a write file and clears tha past data
    if (!out.is_open())
        return;

    out << id;
    out.close();
}

int FilesHelper::getLast(string fileName) {  //to read the last saved id
    ifstream in(fileName.c_str()); //open the file using ifstream
    if (!in.is_open())
        return 0;

    int id = 0;

    if (!(in >> id))    //try to read the id from the file if done return true if no put zero
        id = 0;

    in.close();
    return id;
}

//saving a new client
void FilesHelper::saveClient(Client c) { //bneb3at el data bta3t el client using appendline function to add it in clients file
    appendLine(CLIENTS_FILE, c.getId(), c.getName(), c.getPassword(), c.getBalance());
    saveLast(CLIENTS_LAST_ID_FILE, c.getId()); //save the last id
}

void FilesHelper::saveEmployee(string fileName, string lastIdFile, Employee e) {  //same as the function before
    appendLine(fileName, e.getId(), e.getName(),
               e.getPassword(), e.getSalary());

    saveLast(lastIdFile, e.getId()); 
}

//janjona's methods

void FilesHelper::fetchClients() {   //function to read all clients and converts them to objects and stores them in vectors
    clients.clear();      //clear the vector before reading the data
//3lashan n prevent the repetition of the same client when calling the function more than one time
    ifstream in(CLIENTS_FILE.c_str());  // to read in the file

    if (!in.is_open())  // to check if the file is opened correctlly
        return;

    string line;  //we created a strin in the name of line to store every line we read from the file

    while (readLine(in, line)) { //while loop btfdal sha8ala tol ma readline returns true
      //1. reads a line 2.stores it in line  3.implements the code in while loop
        Client c = Parser::parseToClient(line); // take the line and send it to parser file
        //parser file takes the data and analyse it then converts into client object

        if (c.getId() != 0)  //check that the client is available id not = zero
            clients.push_back(c);  //pushes the object in the vector
    }

    in.close();  //closing the file
}

void FilesHelper::fetchEmployees() {  //same as the past function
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

void FilesHelper::fetchAdmins() {  //same as the past function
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

//function for clearing the data in the file and make the id zero
void FilesHelper::clearFile(string fileName, string lastIdFile) {    
    ofstream out(fileName.c_str(), ios::trunc); //opened using ofstream  //ios::trunc: deleting all the data in the file and zeroing the id

    if (!out.is_open())  //law el file mafat7sh y5rog bra el function
        return;

    out.close();

    saveLast(lastIdFile, 0);  // closing the file after deleting its contents

    if (fileName == CLIENTS_FILE)   //law file clients delete all clients from the vector
        clients.clear();

    else if (fileName == EMPLOYEES_FILE) //same as last line
        employees.clear();

    else if (fileName == ADMINS_FILE) //same as last line
        admins.clear();
}


//ifstream:read from files
//ofstream:write from files

//clear before reading : remove old data and prevent duplicate objects when fetching data again
// ios::app : To append new data at the end of the file without deleting existing data
// ios::trunc : To erase the existing file contents
// use ifstream& in readLine : To pass the same file stream by reference instead of making a copy
// FilesHelper handles file operations, while Parser converts the text data into objects