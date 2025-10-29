#ifndef Ungdung_h
#define Ungdung_h

#include "User.h"
#include "../Model/Word.h"
#include "../Model/Dictionary.h"
#include <map>

class UngDung {
private:
    Dictionary tudien;
    map<string, User*> users;
    User* currentUser;
    
    bool loadUsers(const string&);
    bool signin();
    bool signup();    

    void quanlyHanhDongUser();
    void quanlyHanhDongAdmin();

    void quanlyTraTu();
    void quanlyThemTuMoi();
    void quanlyXoaTu();
    void quanlySuaTu();
    void quanlyDoiMatKhau();
public:
    UngDung(const string&, const string&);
    ~UngDung();
    void run();
};

#endif