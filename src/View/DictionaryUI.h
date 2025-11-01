// DictionaryUI.h
#ifndef DICTIONARYUI_H
#define DICTIONARYUI_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <functional>
#include <memory>
#include <algorithm>
#include <cmath>
#include <list>

using namespace std;
using namespace sf;

namespace Theme {
    extern Color BG, ACCENT, HOVER, TEXT, LIGHT, BORDER, SUCCESS, ERROR;
}

string toLower(string s);
String toUTF8(const string& s);
float easeOut(float t);

// Particle effect
class Particle {
    Vector2f pos, vel;
    float life, size;
    Color col;
public:
    Particle(float x, float y, Color c);
    void update(float dt);
    void draw(RenderTarget& rt);
    bool isDead();
};

// Card component
class Card {
    RectangleShape r, sh;
    CircleShape ico;
    Text t1, t2;
    float hov, targ, y0;
    Color c0;
public:
    Card(const Font& f, const string& title, const string& desc, Color c, float x, float y);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
    bool click(Vector2f p);
    Vector2f center();
};

// Button component
class Btn {
    RectangleShape r, sh;
    Text t;
    Color nc, hc;
    float hov, clk;
public:
    Btn(const Font& f, const string& s, float x, float y, float w, float h, Color normal, Color hover);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
    bool click(Vector2f p);
    void press();
};

// Input field
class Input {
    RectangleShape box, sh, cur;
    Text t, ph;
    string txt;
    float foc, blink;
    bool focus;
public:
    Input(const Font& f, const string& p, float x, float y, float w, float h);
    void update(float dt);
    void draw(RenderTarget& rt);
    void add(char ch);
    void del();
    void setFocus(bool f);
    bool click(Vector2f p);
    string get();
    void set(const string& s);
    void clear();
};

// Result display
class Result {
    RectangleShape box, sh;
    Text w, p, d, e;
    float anim;
    bool vis;
public:
    Result(const Font& f, float x, float y, float w, float h);
    void show(const string& word, const string& phonetic, const string& def, const string& ex);
    void hide();
    void update(float dt);
    void draw(RenderTarget& rt);
};

// Status message
class Status {
    Text t;
    float tm;
public:
    Status(const Font& f, float x, float y);
    void success(const string& m);
    void error(const string& m);
    void update(float dt);
    void draw(RenderTarget& rt);
};

// Login screen
class LoginScreen {
    const Font& f;
    RectangleShape panel, userBox, passBox, loginBtn;
    Text title, userLabel, passLabel, loginText, msg;
    string username, password;
    bool typingUser, typingPass;
    bool success;
    Status status;
public:
    function<void(const string&, const string&)> onLogin;
    
    LoginScreen(const Font& font);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
    bool isSuccess() const;
    void setMessage(const string& m, bool error);
};

// Menu screen
class Menu {
    const Font& f;
    vector<Card> cards;
    vector<Particle> parts;
    Text t1, t2;
    float fade;
public:
    function<void(int)> onClick;
    Menu(const Font& font);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
};

// Dictionary screen
class Dict {
    const Font& f;
    Text title;
    Input inp;
    Btn sb, bb;
    Result res;
    Status st;
    void search();
    vector<string> suggestions;
    vector<Text> suggestionText;
    int sugIndex;
    string prevInput;
    string lastShownWord;
    string currentWord;
public:
    function<void()> onBack;
    function<void(const string&)> onSearch;
    function<vector<string>(int&, const string&)> onSuggest;
    Dict(const Font& font);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
    void showResult(const string& w, const string& p, const string& d, const string& e);
    void showNotFound(const string& w, const string& s);
    void clearResult();
};

// Favorites screen
class Fav {
    const Font& f;
    Text title;
    Btn bb;
    RectangleShape box;
    vector<Text> items;
public:
    function<void()> onBack;
    Fav(const Font& font);
    void setWords(const vector<string>& words);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
};

// History screen
class Hist {
    const Font& f;
    Text title;
    Btn bb, cb;
    RectangleShape box;
    vector<Text> items;
public:
    function<void()> onBack;
    function<void()> onClear;
    Hist(const Font& font);
    void setWords(const vector<string>& words);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
};

// Settings screen
class Sett {
    const Font& f;
    Text title;
    Btn bb;
    RectangleShape panel;
    vector<Text> labels;
public:
    function<void()> onBack;
    Sett(const Font& font);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
};

// Main UI class
class DictionaryUI {
public:
    enum Screen { MENU, DICT, FAV, HIST, SETT };
private:
    Font f;
    unique_ptr<LoginScreen> login;
    bool loggedIn;
    unique_ptr<Menu> menu;
    unique_ptr<Dict> dict;
    unique_ptr<Fav> fav;
    unique_ptr<Hist> hist;
    unique_ptr<Sett> sett;
    Screen scr;
public:
    function<void(const string&)> onSearch;
    function<void()> onClearHist;
    function<vector<string>(int&, const string&)> onSuggest;
    function<void()> onAdminAdd;
    function<void()> onAdminDelete;
    function<void()> onAdminEdit;
    function<void()> onAdminChangePassword;
    function<void(const string&, const string&)> onLogin;
    
    DictionaryUI();
    bool loadFont(const vector<string>& paths);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
    void showResult(const string& w, const string& p, const string& d, const string& e);
    void showNotFound(const string& w, const string& s);
    void setFavs(const vector<string>& words);
    void setHist(const vector<string>& words);
    void setHist(const list<string>& words);
    void toMenu();
    void toDict();
    Screen getScreen();
    void setLoginMessage(const string& msg, bool error = true);
    void setAuthenticated(bool v);
    bool isAuthenticated() const;
    void runUser(RenderWindow& window, class Dictionary& dict, class User* currentUser);
    void runAdmin(RenderWindow& window, class Dictionary& dict, class User* currentUser);
};

#endif