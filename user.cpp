//
// Created by salma on 12/15/2026.
//

#include "user.h"
user::user() : username(""), password("") {}

user::user(string user, string pass) : username(user), password(pass) {}

string user::getUsername() const { return username; }
string user::getPassword() const { return password; }

void user::setPassword(const string& p) { password = p; }

bool user::checkLogin(const string& user, const string& pass) const
{
    return username == user && password == pass;
}

void user::display() const
{
    cout << "Username: " << username << endl;
}