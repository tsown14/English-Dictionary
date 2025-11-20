#ifndef Ungdung_h
#define Ungdung_h

#include "../Model/User.h"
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
    bool signup(const string&, const string&,const string&, const string&);    

    void quanlyHanhDongUser();
    void quanlyHanhDongAdmin();
    vector<string> quanlyTraTu(int pos, const string& input);
    void handleRegister(const string& u, const string& p,const string&, const string&);
    bool handleLogin(const string&, const string&);

    void setupGameCallbacks();  
public:
    UngDung(const string&, const string&);
    ~UngDung();
    void run();
};

#endif