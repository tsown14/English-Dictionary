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

class Particle {
    Vector2f pos, vel;
    float life, size;
    Color col;
public:
    Particle(float, float, Color);
    void update(float);
    void draw(RenderTarget&);
    bool isDead();
};

class Card {
    RectangleShape r, sh;
    CircleShape ico;
    Text t1, t2;
    float hov, targ, y0;
    Color c0;
public:
    Card(const Font&, const string&, const string&, Color, float, float);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    bool click(Vector2f);
    Vector2f center();
};

class Btn {
    RectangleShape r, sh;
    Text t;
    Color nc, hc;
    float hov, clk;
public:
    Btn(const Font&, const string&, float, float, float, float, Color, Color);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    bool click(Vector2f);
    void press();
};

class Input {
    RectangleShape box, sh, cur;
    Text t, ph;
    string txt;
    float foc, blink;
    bool focus;
public:
    Input(const Font&, const string&, float, float, float, float);
    void update(float);
    void draw(RenderTarget&);
    void add(char);
    void del();
    void setFocus(bool);
    bool click(Vector2f);
    string get();
    void clear();
    void setText(const string&);
};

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

class Status {
    Text t;
    float tm;
public:
    Status(const Font&, float, float);
    void success(const string&);
    void error(const string&);
    void update(float);
    void draw(RenderTarget&);
};

class LoginScreen {
    const Font& f;
    RectangleShape panel, userBox, passBox, loginBtn;
    Text title, userLabel, passLabel, loginText, msg;
    string username, password;
    bool typingUser, typingPass, success;
    Status status;
public:
    LoginScreen(const Font&);
    void event(const Event&, RenderWindow&);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    bool isSuccess() const;
    void setMessage(const string&, bool);
    void clearInfo();
    function<void(const string&, const string&)> onLogin;
};

class Menu {
    const Font& f;
    Text t1, t2;
    vector<Card> cards;
    vector<Particle> parts;
    Btn bb;
    float fade;
public:
    Menu(const Font&);
    void event(const Event&, RenderWindow&);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    function<void(int)> onClick;
    function<void()> onBack;
};

class Dict {
    const Font& f;
    Text title;
    Input inp;
    Btn sb, bb;
    Result res;
    Status st;
    Btn editBtn, delBtn, addBtn;
    vector<Text> suggestionText;
    vector<string> suggestions;
    int sugIndex;
    string prevInput;
    string lastShownWord;
    // Edit Panel
    bool showEditPanel;
    RectangleShape editOverlay;
    RectangleShape editPanel;
    Text editPanelTitle;
    Input editPhoneticInput, editTypeInput, editMeaningInput, editExampleInput;
    Btn saveEditBtn, cancelEditBtn;
    bool isChanged;

    // Add Panel
    bool showAddPanel;
    RectangleShape addOverlay;
    RectangleShape addPanel;
    Text addPanelTitle;
    Input addWordInput, addPhoneticInput, addTypeInput, addMeaningInput, addExampleInput;
    Btn saveAddBtn, cancelAddBtn;
    
    void search();
    void handleEditPanelEvent(const Event& e, RenderWindow& w);  // THÊM
    void handleAddPanelEvent(const Event& e, RenderWindow& w);   // THÊM
    void openEditPanel();   // THÊM
    void closeEditPanel();  // THÊM
    void openAddPanel();    // THÊM
    void closeAddPanel();   // THÊM
    void saveEdit();        // THÊM
    void saveAdd();         // THÊM
public:
    function<void()> onBack;
    function<void(const string&)> onSearch;
    function<vector<string>(int, const string&)> onSuggest;
    function<bool(const string&, const string&, const string&, const string&, const string&)> onEdit;
    function<bool(const string&)> onDelete;
    function<bool(const string&, const string&, const string&, const string&, const string&)> onAdd;

    Dict(const Font& font);
    void event(const Event& e, RenderWindow& w);
    void update(Vector2f m, float dt);
    void draw(RenderTarget& rt);
    void showResult(const string& w, const string& p, const string& d, const string& e);
    void showNotFound(const string& w, const string& s);
    void clearResult();
    void resetEditPanel();
    void resetAddPanel();
};

class Fav {
    const Font& f;
    Text title;
    Btn bb;
    RectangleShape box;
    vector<Text> items;
public:
    Fav(const Font&);
    void setWords(const vector<string>&);
    void event(const Event&, RenderWindow&);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    function<void()> onBack;
};

class Hist {
    const Font& f;
    Text title;
    Btn bb, cb;
    RectangleShape box;
    vector<Text> items;
public:
    Hist(const Font&);
    void setWords(const vector<string>&);
    void event(const Event&, RenderWindow&);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    function<void()> onBack;
    function<void()> onClear;
};

class Sett {
    const Font& f;
    Text title;
    Btn bb;
    RectangleShape panel;
    vector<Text> labels;
public:
    Sett(const Font&);
    void event(const Event&, RenderWindow&);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    function<void()> onBack;
};

class DictionaryUI {
public:
    enum Screen { MENU, DICT, FAV, HIST, SETT };
private:
    Font f;
    unique_ptr<LoginScreen> login;
    unique_ptr<Menu> menu;
    unique_ptr<Dict> dict;
    unique_ptr<Fav> fav;
    unique_ptr<Hist> hist;
    unique_ptr<Sett> sett;
    Screen scr;
    bool loggedIn;
    bool shouldLogout;
    
public:
    function<void(const string&)> onSearch;
    function<void()> onClearHist;
    function<vector<string>(int, const string&)> onSuggest;
    // function<void()> onAdminAdd;
    // function<void()> onAdminDelete;
    // function<void()> onAdminEdit;
    // function<void()> onAdminChangePassword;
    function<void(const string&, const string&)> onLogin;
    
    DictionaryUI();
    bool loadFont(const vector<string>&);
    void event(const Event&, RenderWindow&);
    void update(Vector2f, float);
    void draw(RenderTarget&);
    void showResult(const string&, const string&, const string&, const string&);
    void showNotFound(const string&, const string&);
    void setFavs(const vector<string>&);
    void setHist(const vector<string>&);
    void setHist(const list<string>&);
    void toMenu();
    void toDict();
    Screen getScreen();
    void setLoginMessage(const string&, bool);
    void clearLoginInfo();
    bool getShouldLogout();
    void setAuthenticated(bool);
    bool isAuthenticated() const;
    void runUser(RenderWindow&, class Dictionary&, class User*);
    void runAdmin(RenderWindow&, class Dictionary&, class User*);
};

#endif