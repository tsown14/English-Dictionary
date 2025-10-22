#ifndef User_h
#define User_h

#include <iostream>
#include <string>
using namespace std;

class User {
protected:
    string username;
    string password;
    string fullname;
    string email;
public:
    User(const string&, const string&, const string&, const string&);
    User(const string&);
    ~User();
    string getUsername();
    string getPassword();
    string getFullname();
    string getEmail();
    void setUsername(const string&);
    void setFullname(const string&);
    void setEmail(const string&);
    void setPassword(const string&);
    virtual bool isAdmin();
    bool authenticate(const string&);
};

class RegularUser : public User {
public:
    RegularUser(const string&, const string&, const string&, const string&);
    ~RegularUser();
    bool isAdmin();
};

class Admin : public User {
public:
    Admin(const string&, const string&, const string&, const string&);
    ~Admin();
    bool isAdmin();
};

#endif