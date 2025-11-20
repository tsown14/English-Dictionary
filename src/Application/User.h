#ifndef User_h
#define User_h

#include <iostream>
#include <string>
#include <list>
using namespace std;

class User {
protected:
    string username;
    string password;
    string fullname;
    string email;
    list<string> lichsuTimKiem;
    list<string> favoriteWords;
public:
    User(const string&, const string&, const string&, const string&);
    User(const string&);
    ~User();
    string getUsername();
    string getPassword();
    string getFullname();
    string getEmail();
    const list<string>& getLichSuTimKiem();
    void setUsername(const string&);
    void setFullname(const string&);
    void setEmail(const string&);
    void setPassword(const string&);
    virtual bool isAdmin();
    bool authenticate(const string&);
    virtual void HienThiThongTin();
    void themvaoLichSu(const string&);
    void hienthiLichSu();
    void clearLichSu();
    void addFavorite(const string&);
    void removeFavorite(const string&);
    bool isFavorite(const string&) const;
    const list<string>& getFavorites() const;
    void setFavorites(const list<string>&);
};

class RegularUser : public User {
public:
    RegularUser(const string&, const string&, const string&, const string&);
    ~RegularUser();
    bool isAdmin();
    void HienThiThongTin();
};

class Admin : public User {
public:
    Admin(const string&, const string&, const string&, const string&);
    ~Admin();
    bool isAdmin();
    void HienThiThongTin();
};

#endif