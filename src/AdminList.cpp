//
// Created by salma on 12/15/2026.
//

#include "AdminList.h"

AdminList::AdminList() : head(0), nextadminID(1), currentadmin(0) {}
AdminList::~AdminList() {
    while (head != 0) {
        Node*temp= head;
        head = head->next;
        delete temp;
    }
}

bool AdminList::addadmin(const string& username, const string& password) {
    if (username == "" || password == "") {
        cout << "Admin not added: username and password cannot be empty.\n";
        return false;
    }

    if (username.find('|') != string::npos || password.find('|') != string::npos) {
        cout << "Admin not added: username and password cannot contain '|'.\n";
        return false;
    }

    // reject a username that already exists
    Node* current = head;
    while (current != 0) {
        if (current->data.getUsername() == username) {
            cout << "Admin not added: username already exists.\n";
            return false;
        }
        current = current->next;
    }

    Node* added = new Node(admin(nextadminID, username, password));
    nextadminID++;

    if (head == 0) {
        head = added;
    }
    else {
        current = head;
        while (current->next != 0) {
            current = current->next;
        }
        current->next = added;
    }
    return true;
}

bool AdminList::loginadmin(const string& username, const string& password) {
    if (currentadmin != 0) {
        cout << "An admin is already logged in. Log out first.\n";
        return false;
    }

    Node* current = head;
    while (current != 0) {
        if (current->data.checkLogin(username, password)) {
            currentadmin = &current->data;
            cout << "Login successful!\n";
            return true;
        }
        current = current->next;
    }

    cout << "Wrong username or password!\n";
    return false;
}

void AdminList::logoutadmin()
{
    if (currentadmin == 0)
    {
        cout << "No admin is logged in.\n";
        return;
    }

    currentadmin = 0;
    cout << "Logged out successfully.\n";
}
admin* AdminList::getCurrentadmin() const
{
    return currentadmin;
}

bool AdminList::isEmpty() const {
    return head==0;
}

void AdminList:: displayadmins() const {
    Node*current = head;
    while (current!=0) {
        current->data.display();
        cout<< "-------\n";
        current= current->next;
    }
}
