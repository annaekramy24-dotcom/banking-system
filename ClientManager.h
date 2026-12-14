
#pragma once
#include <string>
#include "Person.h"
#include "Client.h"
using namespace std;
 
class ClientManager {
public:
    static void printClientMenu();
 

    static void updatePassword(Person* person);

    static Client* login(int id, string password);
 
    static bool clientOptions(Client* client);
};
 