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

void AdminList::addadmin(const string& username, const string& password) {
    Node* added = new Node(admin(nextadminID,username,password));
    nextadminID++;

    if (head==0){
        head = added;
    }
    else {
        Node*current = head;
        while (current->next !=0) {
            current = current->next;
        }
        current->next = added;
    }
}

bool AdminList::loginadmin(const string& username, const string& password) {
    Node* current=head;
    while (current!=0) {
        if (current->data.checkLogin(username,password)) {
            currentadmin = &current->data;
            return true;
        }
        current = current->next;
    }
    return false;
}

void AdminList::logoutadmin()
{
    currentadmin = 0;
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
