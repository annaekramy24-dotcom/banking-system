#include "ClientManager.h"
#include <iostream>
#include <limits>
#include "File Manager.h"
using namespace std;


static Client* findClient(int id) {
    for (size_t i = 0; i < Client::clients.size(); i++) {
        if (Client::clients[i].getId() == id)
            return &Client::clients[i];
    }
    return nullptr;
}

static void skipRestOfLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}


static bool readNumber(double& value) {
    if (cin >> value) {
        skipRestOfLine();
        return true;
    }
    cin.clear();
    skipRestOfLine();
    return false;
}



void ClientManager::printClientMenu() {
    cout << "\n===== Client Menu =====" << endl;
    cout << "1. Deposit" << endl;
    cout << "2. Withdraw" << endl;
    cout << "3. Transfer to another client" << endl;
    cout << "4. Check balance" << endl;
    cout << "5. Display my information" << endl;
    cout << "6. Update password" << endl;
    cout << "7. Logout" << endl;
}

void ClientManager::updatePassword(Person* person) {
    string newPassword;
    cout << "Password must be 8-20 characters with no spaces." << endl;
    cout << "Enter new password: ";
    getline(cin, newPassword);

    if (person->setPassword(newPassword))
        cout << "Password updated" << endl;
    else
        cout << "Invalid password, it was not changed" << endl;
}

Client* ClientManager::login(int id, string password) {
    Client* client = findClient(id);
    if (client != nullptr && client->getPassword() == password)
        return client;
    return nullptr;
}

bool ClientManager::clientOptions(Client* client) {
    FileManager fm;
    int id = client->getId();   
    printClientMenu();
    cout << "Enter your choice: ";

    int choice;
    if (!(cin >> choice)) {
        if (cin.eof())
            return false;      
        cin.clear();
        skipRestOfLine();
        cout << "Invalid choice" << endl;
        return true;
    }
    skipRestOfLine();

    double amount;

    switch (choice) {
    case 1:
        cout << "Enter amount to deposit: ";
        if (!readNumber(amount)) {
            cout << "Invalid amount" << endl;
            break;
        }
        client->deposit(amount);
        fm.UpdateClient();
        break;

    case 2:
        cout << "Enter amount to withdraw: ";
        if (!readNumber(amount)) {
            cout << "Invalid amount" << endl;
            break;
        }
        client->withdraw(amount);
        fm.UpdateClient();
        break;

    case 3: {
        double recipientId;
        cout << "Enter the recipient's ID: ";
        if (!readNumber(recipientId)) {
            cout << "Invalid ID" << endl;
            break;
        }
        Client* recipient = findClient((int)recipientId);
        if (recipient == nullptr) {
            cout << "Client not found" << endl;
            break;
        }
        if (recipient->getId() == id) {
            cout << "You cannot transfer to yourself" << endl;
            break;
        }
        cout << "Enter amount to transfer: ";
        if (!readNumber(amount)) {
            cout << "Invalid amount" << endl;
            break;
        }
        client->transferTo(amount, *recipient);
        fm.UpdateClient();
        break;
    }

    case 4:
        client->checkBalance();
        break;

    case 5:
        client->display();
        break;

    case 6:
        updatePassword(client);
        fm.UpdateClient();
        break;

    case 7:
        return false;

    default:
        cout << "Invalid choice" << endl;
        break;
    }

    return true;
}