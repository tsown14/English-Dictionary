#ifndef User_h
#define User_h

#include <string>
#include <list>
#include <vector>
#include <sstream>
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
    virtual ~User();
    string getUsername();
    string getPassword();
    string getFullname();
    string getEmail();
    const list<string>& getLichSuTimKiem();
    const list<string>& getFavorites() const;
    void setUsername(const string&);
    void setFullname(const string&);
    void setEmail(const string&);
    void setPassword(const string&);
    void setFavorites(const list<string>&);
    virtual bool isAdmin();
    bool authenticate(const string&);
    void themvaoLichSu(const string&);
    void clearLichSu();
    void themvaoYeuThich(const string&);
    void xoakhoiYeuThich(const string&);
    bool isFavorite(const string&) const;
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