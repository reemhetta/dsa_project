//
// Created by salma on 12/15/2026.
//

#ifndef DSA_PROJECT_adminLIST_H
#define DSA_PROJECT_adminLIST_H
#include <string>
#include "admin.h"
using namespace std;

class AdminList
{
private:
    class Node
    {
    public:
        admin data;
        Node* next;

        Node(const admin& a) : data(a), next(0) {}
    };

    Node* head;
    int nextadminID;
    admin* currentadmin;

    friend class FileManager; // to make it access the nextadminID etc

public:
    AdminList();
    ~AdminList();
    AdminList(const AdminList&) = delete;
    AdminList& operator=(const AdminList&) = delete; // delete makes the function forbidden to call directly

    void addadmin(const string& username, const string& password);
    bool loginadmin(const string& username, const string& password);
    void logoutadmin();

    admin* getCurrentadmin() const;
    bool isEmpty() const;
    void displayadmins() const;
};

#endif //DSA_PROJECT_adminLIST_H
