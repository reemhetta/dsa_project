//
// Created by salma on 12/15/2026.
//

#ifndef DSA_PROJECT_USER_H
#define DSA_PROJECT_USER_H
#include <iostream>
#include <string>
using namespace std;

class user {
protected:
    string username;
    string password;

public:
    user();
    user(string user, string pass);
    virtual ~user() {}

    string getUsername() const;
    string getPassword() const;
    void setPassword(const string& p);

    // true if both username and password match
    bool checkLogin(const string& user, const string& pass) const;

    virtual void display() const=0;
};



#endif //DSA_PROJECT_USER_H
