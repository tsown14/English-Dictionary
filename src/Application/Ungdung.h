#ifndef Ungdung_h
#define Ungdung_h

#include "User.h"
#include "../Model/Word.h"
#include "../Model/Dictionary.h"
#include <SFML/Graphics.hpp>
#include "../View/DictionaryUI.h"
#include <map>
using namespace sf;

class UngDung {
private:
    Dictionary tudien;
    map<string, User*> users;
    User* currentUser;

    DictionaryUI ui;
    RenderWindow window;
    
    bool loadUsers(const string&);
    bool signin();
    bool signup();    

    void quanlyHanhDongUser();
    void quanlyHanhDongAdmin();

    vector<string> quanlyTraTu(int pos, const string& input);
    void quanlyThemTuMoi();
    void quanlyXoaTu();
    void quanlySuaTu();
    void quanlyDoiMatKhau();
    string quanlyChonTuNgauNhien();
public:
    UngDung(const string&, const string&);
    ~UngDung();
    void run();
};

#endif