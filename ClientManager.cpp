#include "ClientManager.h"
#include "File Manager.h"
#include "Admin.h"
#include <iostream>
#include <vector>
#include <limits>

using namespace std;

// Display client menu
void ClientManager::printClientMenu()
{
    cout << "\n===== Client Menu =====\n";
    cout << "1. Display Information\n";
    cout << "2. Check Balance\n";
    cout << "3. Update Password\n";
    cout << "4. Deposit\n";
    cout << "5. Withdraw\n";
    cout << "6. Transfer\n";
    cout << "7. Logout\n";
}

// Login client
Client *ClientManager::login(int id, string password)
{
    FileManager fm;
    vector<Client> clients = fm.getAllClients();

    for (int i = 0; i < clients.size(); i++)
    {
        if (clients[i].getId() == id &&
            clients[i].getPassword() == password)
        {
            return new Client(clients[i]);
        }
    }

    return nullptr;
}

// Update password
void ClientManager::updatePassword(Person *person)
{
    if (person == nullptr)
        return;

    string oldPassword, newPassword;

    cout << "Enter old password: ";
    cin >> oldPassword;

    if (person->getPassword() != oldPassword)
    {
        cout << "Incorrect password!\n";
        return;
    }

    cout << "Enter new password: ";
    cin >> newPassword;

    if (person->setPassword(newPassword))
    {
        FileManager fm;

        Client *client = dynamic_cast<Client *>(person);
        Admin *admin = dynamic_cast<Admin *>(person);

        if (client != nullptr)
            fm.updateClient(*client);
        else if (admin != nullptr)
            fm.updateAdmin(*admin);

        cout << "Password updated successfully!\n";
    }
    else
    {
        cout << "Invalid password!\n";
    }
}

// Client options
bool ClientManager::clientOptions(Client *client)
{
    if (client == nullptr)
        return false;

    FileManager fm;

    printClientMenu();
    cout << "Enter your choice: ";

    int choice;

    if (!(cin >> choice))
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice!\n";
        return true;
    }

    switch (choice)
    {
    case 1:
        client->display();
        break;

    case 2:
        client->checkBalance();
        break;

    case 3:
        updatePassword(client);
        break;

    case 4:
    {
        double amount;
        cout << "Enter deposit amount: ";
        cin >> amount;

        client->deposit(amount);
        fm.updateClient(*client);
        break;
    }

    case 5:
    {
        double amount;
        cout << "Enter withdrawal amount: ";
        cin >> amount;

        client->withdraw(amount);
        fm.updateClient(*client);
        break;
    }

    case 6:
    {
        int recipientId;
        double amount;

        cout << "Enter recipient ID: ";
        cin >> recipientId;

        cout << "Enter transfer amount: ";
        cin >> amount;

        vector<Client> clients = fm.getAllClients();
        bool found = false;

        for (int i = 0; i < clients.size(); i++)
        {
            if (clients[i].getId() == recipientId &&
                recipientId != client->getId())
            {
                client->transferTo(amount, clients[i]);

                fm.updateClient(*client);
                fm.updateClient(clients[i]);

                found = true;
                break;
            }
        }

        if (!found)
            cout << "Recipient not found!\n";

        break;
    }

    case 7:
        cout << "Logging out...\n";
        return false;

    default:
        cout << "Invalid choice!\n";
        break;
    }

    return true;
}