// DictionaryUI.cpp
#include "DictionaryUI.h"
#include "../Model/Dictionary.h"
#include "../Application/User.h"
#include <math.h>

namespace Theme {
    Color BG{245,247,250}, ACCENT{79,70,229}, HOVER{99,102,241}, TEXT{30,41,59},
          LIGHT{100,116,139}, BORDER{226,232,240}, SUCCESS{34,197,94}, ERROR{239,68,68};
}

string toLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](auto c){ return tolower(c); });
    return s;
}

String toUTF8(const string& s) {
    return String::fromUtf8(s.begin(), s.end());
}

float easeOut(float t) {
    return 1 - pow(1 - t, 3);
}

// ============ PARTICLE ============
Particle::Particle(float x, float y, Color c) : pos(x,y), life(1), size(3), col(c) {
    float a = (rand() % 360) * 3.14159f / 180.f;
    float sp = 50 + rand() % 50;
    vel = {cos(a) * sp, sin(a) * sp};
}

void Particle::update(float dt) {
    pos += vel * dt;
    vel.y += 200 * dt;
    life -= dt;
}

void Particle::draw(RenderTarget& rt) {
    if(life <= 0) return;
    CircleShape c(size);
    c.setPosition(pos);
    auto tmp = col;
    tmp.a = life * 255;
    c.setFillColor(tmp);
    rt.draw(c);
}

bool Particle::isDead() { 
    return life <= 0; 
}

// ============ CARD ============
Card::Card(const Font& f, const string& title, const string& desc, Color c, float x, float y)
    : hov(0), targ(0), y0(y), c0(c) {
    sh.setPosition(x+4, y+4);
    sh.setSize({340,200});
    sh.setFillColor(Color(0,0,0,20));
    
    r.setPosition(x,y);
    r.setSize({340,200});
    r.setFillColor(Color::White);
    r.setOutlineThickness(2);
    r.setOutlineColor(Theme::BORDER);
    
    ico.setRadius(28);
    ico.setFillColor(c);
    ico.setPosition(x+26, y+26);
    
    t1.setFont(f);
    t1.setString(toUTF8(title));
    t1.setCharacterSize(24);
    t1.setFillColor(Theme::TEXT);
    t1.setStyle(Text::Bold);
    t1.setPosition(x+25, y+100);
    
    t2.setFont(f);
    t2.setString(toUTF8(desc));
    t2.setCharacterSize(14);
    t2.setFillColor(Theme::LIGHT);
    t2.setPosition(x+25, y+138);
    t2.setLineSpacing(1.4f);
}

void Card::update(Vector2f m, float dt) {
    bool h = r.getGlobalBounds().contains(m);
    targ = h ? 1.f : 0.f;
    hov += (targ - hov) * 8 * dt;
    
    float dy = -hov * 8;
    auto p = r.getPosition();
    p.y = y0 + dy;
    r.setPosition(p);
    sh.setPosition(p.x+4, p.y+4+hov*2);
    ico.setPosition(p.x+26, p.y+26);
    t1.setPosition(p.x+25, p.y+100);
    t2.setPosition(p.x+25, p.y+138);
    
    r.setFillColor(Color(255,255,255, 255-hov*10));
    r.setOutlineColor(h ? Theme::ACCENT : Theme::BORDER);
    sh.setFillColor(Color(0,0,0, 20+hov*20));
}

void Card::draw(RenderTarget& rt) {
    rt.draw(sh);
    rt.draw(r);
    RectangleShape glow({340,200});
    glow.setPosition(r.getPosition());
    auto gc = c0;
    gc.a = hov * 30;
    glow.setFillColor(gc);
    rt.draw(glow);
    rt.draw(ico);
    rt.draw(t1);
    rt.draw(t2);
}

bool Card::click(Vector2f p) {
    return r.getGlobalBounds().contains(p);
}

Vector2f Card::center() {
    auto b = r.getGlobalBounds();
    return {b.left + b.width/2, b.top + b.height/2};
}

// ============ BUTTON ============
Btn::Btn(const Font& f, const string& s, float x, float y, float w, float h, Color n, Color hv)
    : nc(n), hc(hv), hov(0), clk(0) {
    sh.setPosition(x+2, y+2);
    sh.setSize({w,h});
    sh.setFillColor(Color(0,0,0,30));
    
    r.setPosition(x,y);
    r.setSize({w,h});
    r.setFillColor(n);
    
    t.setFont(f);
    t.setString(toUTF8(s));
    t.setCharacterSize(20);
    t.setFillColor(Color::White);
    t.setStyle(Text::Bold);
    
    auto b = t.getLocalBounds();
    t.setPosition(x+(w-b.width)/2-b.left, y+(h-b.height)/2-b.top-2);
}

void Btn::update(Vector2f m, float dt) {
    bool h = r.getGlobalBounds().contains(m);
    float tar = h ? 1.f : 0.f;
    hov += (tar - hov) * 10 * dt;
    clk = max(0.f, clk - dt * 3);
    
    r.setFillColor(Color(
        nc.r + (hc.r - nc.r) * hov,
        nc.g + (hc.g - nc.g) * hov,
        nc.b + (hc.b - nc.b) * hov
    ));
    
    float sc = 1 - clk * 0.05f;
    r.setScale(sc, sc);
    t.setScale(sc, sc);
}

void Btn::draw(RenderTarget& rt) {
    rt.draw(sh);
    rt.draw(r);
    rt.draw(t);
}

bool Btn::click(Vector2f p) {
    return r.getGlobalBounds().contains(p);
}

void Btn::press() {
    clk = 1;
}

// ============ INPUT ============
Input::Input(const Font& f, const string& p, float x, float y, float w, float h)
    : foc(0), blink(0), focus(false) {
    sh.setPosition(x+2, y+2);
    sh.setSize({w,h});
    sh.setFillColor(Color(0,0,0,20));
    
    box.setPosition(x,y);
    box.setSize({w,h});
    box.setFillColor(Color::White);
    box.setOutlineThickness(2);
    box.setOutlineColor(Theme::BORDER);
    
    t.setFont(f);
    t.setCharacterSize(22);
    t.setFillColor(Theme::TEXT);
    t.setPosition(x+20, y+16);
    
    ph.setFont(f);
    ph.setString(toUTF8(p));
    ph.setCharacterSize(22);
    ph.setFillColor(Color(148,163,184));
    ph.setPosition(x+20, y+16);
    
    cur.setSize({2,28});
    cur.setFillColor(Theme::ACCENT);
}

void Input::update(float dt) {
    float tar = focus ? 1.f : 0.f;
    foc += (tar - foc) * 10 * dt;
    blink += dt;
    if(blink > 1) blink = 0;
    
    box.setOutlineColor(Color(
        Theme::BORDER.r + (Theme::ACCENT.r - Theme::BORDER.r) * foc,
        Theme::BORDER.g + (Theme::ACCENT.g - Theme::BORDER.g) * foc,
        Theme::BORDER.b + (Theme::ACCENT.b - Theme::BORDER.b) * foc
    ));
    box.setOutlineThickness(2 + foc);
}

void Input::draw(RenderTarget& rt) {
    rt.draw(sh);
    rt.draw(box);
    rt.draw(txt.empty() ? ph : t);
    
    if(focus && blink < 0.5f) {
        auto p = t.getPosition();
        auto b = t.getGlobalBounds();
        cur.setPosition(b.left + b.width + 2, p.y + 4);
        rt.draw(cur);
    }
}

void Input::add(char ch) {
    if(!focus) return;  
    txt.push_back(ch);
    t.setString(txt);
}

void Input::del() {
    if(!focus) return; 
    if(!txt.empty()) {
        txt.pop_back();
        t.setString(txt);
    }
}

void Input::setFocus(bool f) { 
    focus = f; 
}

bool Input::click(Vector2f p) { 
    return box.getGlobalBounds().contains(p); 
}

string Input::get() { 
    return txt; 
}

void Input::clear() { 
    txt.clear(); 
    t.setString(""); 
}

void Input::setText(const string& s) {
    txt = s;
    t.setString(toUTF8(txt));
}

// ============ RESULT ============
Result::Result(const Font& f, float x, float y, float ww, float h)
    : anim(0), vis(false) {
    sh.setPosition(x+4, y+4);
    sh.setSize({ww,h});
    sh.setFillColor(Color(0,0,0,25));
    
    box.setPosition(x,y);
    box.setSize({ww,h});
    box.setFillColor(Color::White);
    
    w.setFont(f);
    w.setCharacterSize(36);
    w.setFillColor(Theme::ACCENT);
    w.setStyle(Text::Bold);
    
    p.setFont(f);
    p.setCharacterSize(16);
    p.setFillColor(Color(147,51,234));
    p.setStyle(Text::Bold);
    
    d.setFont(f);
    d.setCharacterSize(20);
    d.setFillColor(Theme::TEXT);
    d.setLineSpacing(1.6f);
    
    e.setFont(f);
    e.setCharacterSize(18);
    e.setFillColor(Theme::LIGHT);
    e.setStyle(Text::Italic);
    e.setLineSpacing(1.5f);
}

void Result::show(const string& word, const string& phonetic, const string& def, const string& ex) {
    w.setString(toUTF8(word));
    p.setString(toUTF8(phonetic));
    d.setString(toUTF8(def));
    e.setString(toUTF8(ex));
    vis = true;
    anim = 1.0f;
}

void Result::hide() { 
    vis = false; 
    anim = 0; 
}

void Result::update(float dt) {
    if(vis && anim < 1) anim = min(1.f, anim + dt * 3);
}

void Result::draw(RenderTarget& rt) {
    if(!vis || anim <= 0) return;
    
    float ea = easeOut(anim);
    rt.draw(sh);
    rt.draw(box);
    
    auto bp = box.getPosition();
    
    w.setPosition(bp.x+40, bp.y+40+50*(1-ea));
    auto c1 = w.getFillColor(); 
    c1.a = ea*255; 
    w.setFillColor(c1);
    rt.draw(w);
    
    if(!p.getString().isEmpty()) {
        p.setPosition(bp.x+40, bp.y+90+50*(1-ea));
        auto c2 = p.getFillColor(); 
        c2.a = ea*255; 
        p.setFillColor(c2);
        rt.draw(p);
    }
    
    d.setPosition(bp.x+40, bp.y+130+50*(1-ea));
    auto c3 = d.getFillColor(); 
    c3.a = ea*255; 
    d.setFillColor(c3);
    rt.draw(d);
    
    e.setPosition(bp.x+40, bp.y+250+50*(1-ea));
    auto c4 = e.getFillColor(); 
    c4.a = ea*255; 
    e.setFillColor(c4);
    rt.draw(e);
}

// ============ STATUS ============
Status::Status(const Font& f, float x, float y) : tm(0) {
    t.setFont(f);
    t.setCharacterSize(16);
    t.setPosition(x,y);
}

void Status::success(const string& m) {
    t.setString(toUTF8("✓ " + m));
    t.setFillColor(Theme::SUCCESS);
    tm = 2;
}

void Status::error(const string& m) {
    t.setString(toUTF8("✗ " + m));
    t.setFillColor(Theme::ERROR);
    tm = 2;
}

void Status::update(float dt) {
    if(tm > 0) tm = max(0.f, tm - dt);
}

void Status::draw(RenderTarget& rt) {
    if(tm > 0) {
        auto c = t.getFillColor();
        c.a = min(1.f, tm) * 255;
        t.setFillColor(c);
        rt.draw(t);
    }
}

// ============ LOGIN SCREEN ============
LoginScreen::LoginScreen(const Font& font) : f(font), status(f, 450, 685) {
    title.setFont(f);
    title.setString("Welcome Back");
    title.setCharacterSize(48);
    title.setFillColor(Color::White);
    title.setPosition(580, 180);
    
    userLabel.setFont(f);
    userLabel.setString("Username");
    userLabel.setCharacterSize(16);
    userLabel.setFillColor(Color(203, 213, 225));
    userLabel.setPosition(440, 310);
    
    passLabel.setFont(f);
    passLabel.setString("Password");
    passLabel.setCharacterSize(16);
    passLabel.setFillColor(Color(203, 213, 225));
    passLabel.setPosition(440, 410);

    userBox.setSize({400, 50});
    userBox.setPosition(440, 340);
    userBox.setFillColor(Color(30, 41, 59));
    userBox.setOutlineThickness(2);
    userBox.setOutlineColor(Color(51, 65, 85));
    
    passBox.setSize({400, 50});
    passBox.setPosition(440, 440);
    passBox.setFillColor(Color(30, 41, 59));
    passBox.setOutlineThickness(2);
    passBox.setOutlineColor(Color(51, 65, 85));

    // Login button
    loginBtn.setSize({400, 55});
    loginBtn.setPosition(440, 530);
    loginBtn.setFillColor(Color(99, 102, 241));

    loginText.setFont(f);
    loginText.setString("Sign In");
    loginText.setCharacterSize(20);
    loginText.setFillColor(Color::White);
    loginText.setStyle(Text::Bold);
    loginText.setPosition(610, 546);
    
    // OR text - THÊM MỚI
    orText.setFont(f);
    orText.setString("or");
    orText.setCharacterSize(14);
    orText.setFillColor(Color(148, 163, 184));
    orText.setPosition(630, 600);
    
    // Register button - THÊM MỚI
    registerBtn.setSize({400, 50});
    registerBtn.setPosition(440, 625);
    registerBtn.setFillColor(Color(30, 41, 59));
    registerBtn.setOutlineThickness(2);
    registerBtn.setOutlineColor(Color(99, 102, 241));

    registerText.setFont(f);
    registerText.setString(toUTF8("Đăng ký tài khoản mới"));
    registerText.setCharacterSize(18);
    registerText.setFillColor(Color(99, 102, 241));
    registerText.setStyle(Text::Bold);
    registerText.setPosition(540, 640);
    
    typingUser = typingPass = false;
    success = false;
}

void LoginScreen::event(const Event& e, RenderWindow& w) {
    if (e.type == Event::MouseButtonPressed) {
        Vector2f m = w.mapPixelToCoords(Mouse::getPosition(w));
        
        bool wasTypingUser = typingUser;
        bool wasTypingPass = typingPass;
        
        typingUser = userBox.getGlobalBounds().contains(m);
        typingPass = passBox.getGlobalBounds().contains(m);
        
        if(typingUser != wasTypingUser) {
            userBox.setOutlineColor(typingUser ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        if(typingPass != wasTypingPass) {
            passBox.setOutlineColor(typingPass ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        
        if(loginBtn.getGlobalBounds().contains(m)) {
            if(onLogin) onLogin(username, password);
        }
        
        if(registerBtn.getGlobalBounds().contains(m)) {
            if(onRegister) {
                clearInfo();
                onRegister();
            }
        }
    } 
    else if (e.type == Event::TextEntered) {
        if(typingUser) {
            if(e.text.unicode == '\b' && !username.empty())
                username.pop_back();
            else if(e.text.unicode >= 32 && e.text.unicode <= 126)
                username += static_cast<char>(e.text.unicode);
        } 
        else if(typingPass) {
            if(e.text.unicode == '\b' && !password.empty())
                password.pop_back();
            else if(e.text.unicode >= 32 && e.text.unicode <= 126)
                password += static_cast<char>(e.text.unicode);
        }
    }
    else if(e.type == Event::KeyPressed && e.key.code == Keyboard::Enter) {
        if(onLogin) onLogin(username, password);
    }
}

void LoginScreen::update(Vector2f, float dt) {
    status.update(dt);
}

void LoginScreen::draw(RenderTarget& rt) {
    RectangleShape bg({1280, 800});
    bg.setFillColor(Color(15, 23, 42));
    rt.draw(bg);
    
    RectangleShape panel({500, 560});
    panel.setPosition(390, 160);
    panel.setFillColor(Color(30, 41, 59));
    panel.setOutlineThickness(1);
    panel.setOutlineColor(Color(51, 65, 85));
    rt.draw(panel);
    
    CircleShape deco1(120);
    deco1.setPosition(-60, -60);
    deco1.setFillColor(Color(99, 102, 241, 20));
    rt.draw(deco1);
    
    CircleShape deco2(150);
    deco2.setPosition(1150, 650);
    deco2.setFillColor(Color(236, 72, 153, 15));
    rt.draw(deco2);
    
    Text welcomeText;
    welcomeText.setFont(f);
    welcomeText.setString("Welcome Back");
    welcomeText.setCharacterSize(42);
    welcomeText.setFillColor(Color::White);
    welcomeText.setStyle(Text::Bold);
    welcomeText.setPosition(490, 200);
    rt.draw(welcomeText);
    
    Text subtitleText;
    subtitleText.setFont(f);
    subtitleText.setString(toUTF8("Vui lòng đăng nhập để tiếp tục"));
    subtitleText.setCharacterSize(16);
    subtitleText.setFillColor(Color(148, 163, 184));
    subtitleText.setPosition(530, 250);
    rt.draw(subtitleText);
    
    rt.draw(userLabel);
    rt.draw(passLabel);
    rt.draw(userBox);
    rt.draw(passBox);
    rt.draw(loginBtn);
    rt.draw(loginText);

    rt.draw(orText);
    
    rt.draw(registerBtn);
    rt.draw(registerText);

    Text userTxt(username, f, 18);
    userTxt.setFillColor(Color::White);
    userTxt.setPosition(460, 352);
    rt.draw(userTxt);
    
    string masked(password.size(), '*');
    Text passTxt(masked, f, 18);
    passTxt.setFillColor(Color::White);
    passTxt.setPosition(460, 452);
    rt.draw(passTxt);
    
    status.draw(rt);
}

bool LoginScreen::isSuccess() const {
    return success;
}

void LoginScreen::setMessage(const string& m, bool error) {
    if(error) status.error(m);
    else status.success(m);
}

void LoginScreen::clearInfo() {
    username = "";
    password = "";
}

RegisterScreen::RegisterScreen(const Font& font) : f(font), status(f, 450, 673) {
    // Username
    userLabel.setFont(f);
    userLabel.setString("Username");
    userLabel.setCharacterSize(16);
    userLabel.setFillColor(Color(203, 213, 225));
    userLabel.setPosition(440, 160);
    
    userBox.setSize({400, 50});
    userBox.setPosition(440, 185);
    userBox.setFillColor(Color(30, 41, 59));
    userBox.setOutlineThickness(2);
    userBox.setOutlineColor(Color(51, 65, 85));
    
    // Password
    passLabel.setFont(f);
    passLabel.setString("Password");
    passLabel.setCharacterSize(16);
    passLabel.setFillColor(Color(203, 213, 225));
    passLabel.setPosition(440, 250);
    
    passBox.setSize({400, 50});
    passBox.setPosition(440, 275);
    passBox.setFillColor(Color(30, 41, 59));
    passBox.setOutlineThickness(2);
    passBox.setOutlineColor(Color(51, 65, 85));
    
    // Fullname
    fullnameLabel.setFont(f);
    fullnameLabel.setString(toUTF8("Họ và tên"));
    fullnameLabel.setCharacterSize(16);
    fullnameLabel.setFillColor(Color(203, 213, 225));
    fullnameLabel.setPosition(440, 340);
    
    fullnameBox.setSize({400, 50});
    fullnameBox.setPosition(440, 365);
    fullnameBox.setFillColor(Color(30, 41, 59));
    fullnameBox.setOutlineThickness(2);
    fullnameBox.setOutlineColor(Color(51, 65, 85));
    
    // Email
    emailLabel.setFont(f);
    emailLabel.setString("Email");
    emailLabel.setCharacterSize(16);
    emailLabel.setFillColor(Color(203, 213, 225));
    emailLabel.setPosition(440, 430);
    
    emailBox.setSize({400, 50});
    emailBox.setPosition(440, 455);
    emailBox.setFillColor(Color(30, 41, 59));
    emailBox.setOutlineThickness(2);
    emailBox.setOutlineColor(Color(51, 65, 85));
    
    // Confirm password
    confirmLabel.setFont(f);
    confirmLabel.setString(toUTF8("Xác nhận mật khẩu"));
    confirmLabel.setCharacterSize(16);
    confirmLabel.setFillColor(Color(203, 213, 225));
    confirmLabel.setPosition(440, 520);
    
    confirmBox.setSize({400, 50});
    confirmBox.setPosition(440, 545);
    confirmBox.setFillColor(Color(30, 41, 59));
    confirmBox.setOutlineThickness(2);
    confirmBox.setOutlineColor(Color(51, 65, 85));

    // Register button
    registerBtn.setSize({400, 55});
    registerBtn.setPosition(440, 615);
    registerBtn.setFillColor(Color(34, 197, 94));

    registerText.setFont(f);
    registerText.setString(toUTF8("Đăng ký"));
    registerText.setCharacterSize(20);
    registerText.setFillColor(Color::White);
    registerText.setStyle(Text::Bold);
    registerText.setPosition(600, 630);
    
    // Back button
    backBtn.setSize({400, 45});
    backBtn.setPosition(440, 700);
    backBtn.setFillColor(Color(51, 65, 85));

    backText.setFont(f);
    backText.setString(toUTF8("← Quay lại"));
    backText.setCharacterSize(18);
    backText.setFillColor(Color::White);
    backText.setPosition(590, 711);
    
    typingUser = typingPass = typingFullname = typingEmail = typingConfirm = false;
}

void RegisterScreen::event(const Event& e, RenderWindow& w) {
    if (e.type == Event::MouseButtonPressed) {
        Vector2f m = w.mapPixelToCoords(Mouse::getPosition(w));
        
        bool wasTypingUser = typingUser;
        bool wasTypingPass = typingPass;
        bool wasTypingFullname = typingFullname;
        bool wasTypingEmail = typingEmail;
        bool wasTypingConfirm = typingConfirm;
        
        typingUser = userBox.getGlobalBounds().contains(m);
        typingPass = passBox.getGlobalBounds().contains(m);
        typingFullname = fullnameBox.getGlobalBounds().contains(m);
        typingEmail = emailBox.getGlobalBounds().contains(m);
        typingConfirm = confirmBox.getGlobalBounds().contains(m);
        
        if(typingUser != wasTypingUser) {
            userBox.setOutlineColor(typingUser ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        if(typingPass != wasTypingPass) {
            passBox.setOutlineColor(typingPass ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        if(typingFullname != wasTypingFullname) {
            fullnameBox.setOutlineColor(typingFullname ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        if(typingEmail != wasTypingEmail) {
            emailBox.setOutlineColor(typingEmail ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        if(typingConfirm != wasTypingConfirm) {
            confirmBox.setOutlineColor(typingConfirm ? Color(99, 102, 241) : Color(51, 65, 85));
        }
        
        if(registerBtn.getGlobalBounds().contains(m)) {
            if(password != confirmPass) {
                status.error("Mật khẩu xác nhận không khớp!");
                return;
            }
            if(username.empty() || password.empty() || fullname.empty() || email.empty()) {
                status.error("Vui lòng điền đầy đủ thông tin!");
                return;
            }
            if(onRegister) onRegister(username, password, fullname, email);
        }
        
        if(backBtn.getGlobalBounds().contains(m)) {
            if(onBack) onBack();
        }
    }
    else if (e.type == Event::TextEntered) {
        if(typingUser) {
            if(e.text.unicode == '\b' && !username.empty())
                username.pop_back();
            else if(e.text.unicode >= 32 && e.text.unicode <= 126)
                username += static_cast<char>(e.text.unicode);
        } 
        else if(typingPass) {
            if(e.text.unicode == '\b' && !password.empty())
                password.pop_back();
            else if(e.text.unicode >= 32 && e.text.unicode <= 126)
                password += static_cast<char>(e.text.unicode);
        }
        else if(typingFullname) {
            if(e.text.unicode == '\b' && !fullname.empty()) {
                fullname.pop_back();
            }
            else if(e.text.unicode >= 32 && e.text.unicode <= 126) {
                fullname += static_cast<char>(e.text.unicode);
            }
        }
        else if(typingEmail) {
            if(e.text.unicode == '\b' && !email.empty())
                email.pop_back();
            else if(e.text.unicode >= 32 && e.text.unicode <= 126)
                email += static_cast<char>(e.text.unicode);
        }
        else if(typingConfirm) {
            if(e.text.unicode == '\b' && !confirmPass.empty())
                confirmPass.pop_back();
            else if(e.text.unicode >= 32 && e.text.unicode <= 126)
                confirmPass += static_cast<char>(e.text.unicode);
        }
    }
    else if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
        if(onBack) onBack();
    }
}

void RegisterScreen::update(Vector2f, float dt) {
    status.update(dt);
}

void RegisterScreen::draw(RenderTarget& rt) {
    RectangleShape bg({1280, 800});
    bg.setFillColor(Color(15, 23, 42));
    rt.draw(bg);
    
    RectangleShape panel({500, 700});
    panel.setPosition(390, 60);
    panel.setFillColor(Color(30, 41, 59));
    panel.setOutlineThickness(1);
    panel.setOutlineColor(Color(51, 65, 85));
    rt.draw(panel);
    
    CircleShape deco1(120);
    deco1.setPosition(-60, -60);
    deco1.setFillColor(Color(34, 197, 94, 20));
    rt.draw(deco1);
    
    CircleShape deco2(150);
    deco2.setPosition(1150, 650);
    deco2.setFillColor(Color(99, 102, 241, 15));
    rt.draw(deco2);
    
    Text titleText;
    titleText.setFont(f);
    titleText.setString(toUTF8("Tạo Tài Khoản"));
    titleText.setCharacterSize(38);
    titleText.setFillColor(Color::White);
    titleText.setStyle(Text::Bold);
    titleText.setPosition(510, 80);
    rt.draw(titleText);
    
    Text subtitleText;
    subtitleText.setFont(f);
    subtitleText.setString(toUTF8("Đăng ký để bắt đầu học từ vựng"));
    subtitleText.setCharacterSize(16);
    subtitleText.setFillColor(Color(148, 163, 184));
    subtitleText.setPosition(525, 130);
    rt.draw(subtitleText);
    
    rt.draw(userLabel);
    rt.draw(passLabel);
    rt.draw(fullnameLabel);
    rt.draw(emailLabel);
    rt.draw(confirmLabel);
    rt.draw(userBox);
    rt.draw(passBox);
    rt.draw(fullnameBox);
    rt.draw(emailBox);
    rt.draw(confirmBox);
    rt.draw(registerBtn);
    rt.draw(registerText);
    rt.draw(backBtn);
    rt.draw(backText);

    Text userTxt(username, f, 18);
    userTxt.setFillColor(Color::White);
    userTxt.setPosition(460, 205);
    rt.draw(userTxt);
    
    string maskedPass(password.size(), '*');
    Text passTxt(maskedPass, f, 18);
    passTxt.setFillColor(Color::White);
    passTxt.setPosition(460, 295);
    rt.draw(passTxt);
    
    Text fullnameTxt(toUTF8(fullname), f, 18);
    fullnameTxt.setFillColor(Color::White);
    fullnameTxt.setPosition(460, 385);
    rt.draw(fullnameTxt);
    
    Text emailTxt(email, f, 18);
    emailTxt.setFillColor(Color::White);
    emailTxt.setPosition(460, 475);
    rt.draw(emailTxt);
    
    string maskedConfirm(confirmPass.size(), '*');
    Text confirmTxt(maskedConfirm, f, 18);
    confirmTxt.setFillColor(Color::White);
    confirmTxt.setPosition(460, 565);
    rt.draw(confirmTxt);
    
    status.draw(rt);
}

void RegisterScreen::setMessage(const string& m, bool error) {
    if(error) status.error(m);
    else status.success(m);
}

void RegisterScreen::clearRegisterInfo() {
    username.clear();
    password.clear();
    fullname.clear();
    email.clear();
    confirmPass.clear();
}


// ============ MENU (4 CARDS) ============
Menu::Menu(const Font& font): f(font), fade(0), bb(f, "Đăng xuất", 50, 700, 160, 50, Theme::LIGHT, Color(148,163,184)) {
    t1.setFont(f);
    t1.setString(toUTF8("Từ Điển Tiếng Anh"));
    t1.setCharacterSize(56);
    t1.setFillColor(Theme::ACCENT);
    t1.setStyle(Text::Bold);
    t1.setPosition(80,60);
    
    t2.setFont(f);
    t2.setString(toUTF8("Học tiếng Anh hiện đại và hiệu quả"));
    t2.setCharacterSize(22);
    t2.setFillColor(Theme::LIGHT);
    t2.setPosition(80,130);
    t2.setLineSpacing(1.5f);

    struct D { string t,d; Color c; float x,y; };
    vector<D> data = {
    {"Tra Từ", "Tìm kiếm và tra cứu từ vựng\ntiếng Anh nhanh chóng", 
     Color(79,70,229), 140,220},
    {"Trò Chơi", "Luyện tập từ vựng qua\ncác trò chơi thú vị", 
     Color(34,197,94), 520,220},
    {"Yêu Thích", "Quản lý các từ đã lưu\nvào danh sách yêu thích", 
     Color(251,146,60), 140,460},
    {"Lịch Sử", "Xem lại các từ đã\ntìm kiếm gần đây", 
     Color(168,85,247), 520,460}
    };
    
    for(auto& d : data) cards.emplace_back(f, d.t, d.d, d.c, d.x, d.y);
}

void Menu::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        if(bb.click(p)) {
            bb.press();
            if(onBack) {
                onBack();
            }
        } 
        else {
            for(size_t i = 0; i < cards.size(); i++) {
                if(cards[i].click(p)) {
                    auto c = cards[i].center();
                    for(int j = 0; j < 20; j++) parts.emplace_back(c.x, c.y, Theme::ACCENT);
                    if(onClick) onClick(i);
                    break;
                }
            }
        }
    }
}

void Menu::update(Vector2f m, float dt) {
    fade = min(1.f, fade + dt * 2);
    bb.update(m, dt);
    for(auto& c : cards) c.update(m, dt);
    for(auto& p : parts) p.update(dt);
    parts.erase(remove_if(parts.begin(), parts.end(), [](auto& p){ return p.isDead(); }), parts.end());
}

void Menu::draw(RenderTarget& rt) {
    RectangleShape bg({1280,800});
    auto bgc = Theme::BG; 
    bgc.a = fade * 255; 
    bg.setFillColor(bgc);
    rt.draw(bg);
    
    auto c1 = t1.getFillColor(); 
    c1.a = fade * 255; 
    t1.setFillColor(c1); 
    rt.draw(t1);
    auto c2 = t2.getFillColor(); 
    c2.a = fade * 255; 
    t2.setFillColor(c2); 
    rt.draw(t2);

    bb.draw(rt);
    
    for(auto& c : cards) c.draw(rt);
    for(auto& p : parts) p.draw(rt);
}

// ============ GAME SCREEN ============
GameScreen::GameScreen(const Font& font): f(font), bb(f, "← Quay Lại", 50,50,160,55, Theme::LIGHT, Color(148,163,184)) {
    title.setFont(f);
    title.setString(toUTF8("Chọn Trò Chơi"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(230,58);
    
    struct D { string t,d; Color c; float x,y; };
    vector<D> data = {
        {"Sắp Xếp Chữ", "Sắp xếp các chữ cái\nđể tạo thành từ đúng", 
        Color(236,72,153), 140,220},
        {"Nối Từ", "Nối từ bắt đầu bằng\nchữ cái cuối của từ trước", 
        Color(34,197,94), 520,220},
        {"Spelling Bee", "Tạo từ từ 7 chữ cái\nchứa chữ cái trung tâm", 
        Color(251,146,60), 330,460}
    };
    
    for(auto& d : data) gameCards.emplace_back(f, d.t, d.d, d.c, d.x, d.y);
}

void GameScreen::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        if(bb.click(p)) { 
            bb.press(); 
            if(onBack) onBack(); 
            return;
        }
        for(size_t i = 0; i < gameCards.size(); i++) {
            if(gameCards[i].click(p)) {
                auto c = gameCards[i].center();
                for(int j = 0; j < 20; j++) parts.emplace_back(c.x, c.y, Theme::SUCCESS);
                if(onSelectGame) onSelectGame(i);
                break;
            }
        }
    }
    
    if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
        if(onBack) onBack();
    }
}

void GameScreen::update(Vector2f m, float dt) {
    bb.update(m, dt);
    for(auto& c : gameCards) c.update(m, dt);
    for(auto& p : parts) p.update(dt);
    parts.erase(remove_if(parts.begin(), parts.end(), [](auto& p){ return p.isDead(); }), parts.end());
}

void GameScreen::draw(RenderTarget& rt) {
    RectangleShape bg({1280,800}); 
    bg.setFillColor(Theme::BG); 
    rt.draw(bg);
    
    rt.draw(title);
    bb.draw(rt);
    
    for(auto& c : gameCards) c.draw(rt);
    for(auto& p : parts) p.draw(rt);
}

// ============ DICT ============
Dict::Dict(const Font& font)
    : f(font), 
      currentUser(nullptr),
      inp(f, "Nhập từ tiếng Anh cần tra...", 50, 140, 800, 60),
      sb(f, "🔍 Tìm Kiếm", 880, 140, 300, 60, Theme::ACCENT, Theme::HOVER),
      bb(f, "← Quay Lại", 50, 50, 160, 50, Theme::LIGHT, Color(148,163,184)),

      editBtn(f, "✎ Sửa", 880, 220, 140, 50, Color(34,197,94), Color(22,163,74)),
      delBtn(f, "✗ Xóa", 1040, 220, 140, 50, Color(239,68,68), Color(220,38,38)),
      addBtn(f, "+ Thêm", 880, 280, 300, 50, Color(79,70,229), Color(99,102,241)),
      
      res(f, 50, 207, 800, 373),
      st(f, 50, 590),

      showEditPanel(false),
      showAddPanel(false),
      // Edit
      editPhoneticInput(f, "Phiên âm", 370, 280, 630, 45),
      editTypeInput(f, "Loại từ", 370, 340, 630, 45),
      editMeaningInput(f, "Nghĩa", 370, 400, 630, 45),
      editExampleInput(f, "Ví dụ", 370, 460, 630, 45),
      saveEditBtn(f, "💾 Lưu", 370, 530, 150, 45, Theme::SUCCESS, Color(22,163,74)),
      cancelEditBtn(f, "✗ Hủy", 550, 530, 150, 45, Theme::ERROR, Color(220,38,38)),
      // Add
      addWordInput(f, "Từ mới", 370, 230, 630, 45),
      addPhoneticInput(f, "Phiên âm", 370, 290, 630, 45),
      addTypeInput(f, "Loại từ", 370, 350, 630, 45),
      addMeaningInput(f, "Nghĩa", 370, 410, 630, 45),
      addExampleInput(f, "Ví dụ", 370, 470, 630, 45),
      saveAddBtn(f, "💾 Thêm", 370, 540, 150, 45, Theme::SUCCESS, Color(22,163,74)),
      cancelAddBtn(f, "✗ Hủy", 550, 540, 150, 45, Theme::ERROR, Color(220,38,38))
{
    title.setFont(f);
    title.setString(toUTF8("Từ Điển Tiếng Anh"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(250, 50);
    
    isChanged = false;
    sugIndex = -1;
    suggestions.assign(10, string());
    suggestionText.clear();
    for(int i = 0; i < 10; ++i) {
        Text tt;
        tt.setFont(f);
        tt.setCharacterSize(20);
        tt.setFillColor(Theme::TEXT);
        tt.setPosition(70.f, 380.f + i * 30.f);
        suggestionText.push_back(tt);
    }
    
    editPanel.setSize({700, 420});
    editPanel.setPosition(350, 200);
    editPanel.setFillColor(Color::White);
    editPanel.setOutlineThickness(3);
    editPanel.setOutlineColor(Theme::ACCENT);

    editPanelTitle.setFont(f);
    editPanelTitle.setString(toUTF8("Chỉnh Sửa Từ"));
    editPanelTitle.setCharacterSize(32);
    editPanelTitle.setFillColor(Theme::ACCENT);
    editPanelTitle.setStyle(Text::Bold);
    editPanelTitle.setPosition(550, 210);

    addPanel.setSize({700, 460});
    addPanel.setPosition(350, 150);
    addPanel.setFillColor(Color::White);
    addPanel.setOutlineThickness(3);
    addPanel.setOutlineColor(Theme::ACCENT);

    addPanelTitle.setFont(f);
    addPanelTitle.setString(toUTF8("Thêm Từ Mới"));
    addPanelTitle.setCharacterSize(32);
    addPanelTitle.setFillColor(Theme::ACCENT);
    addPanelTitle.setStyle(Text::Bold);
    addPanelTitle.setPosition(560, 160);  
}



void Dict::event(const Event& e, RenderWindow& w) {
    // Edit Events
    if(showEditPanel) {
        if(e.type == Event::TextEntered) {
            uint32_t u = e.text.unicode;
            if(u >= 32 && u < 127) {
                if(editPhoneticInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) editPhoneticInput.add((char)u);
                else if(editTypeInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) editTypeInput.add((char)u);
                else if(editMeaningInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) editMeaningInput.add((char)u);
                else if(editExampleInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) editExampleInput.add((char)u);
            }
        }
        
        if(e.type == Event::KeyPressed && e.key.code == Keyboard::BackSpace) {
            if(editPhoneticInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                editPhoneticInput.del();
            else if(editTypeInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                editTypeInput.del();
            else if(editMeaningInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                editMeaningInput.del();
            else if(editExampleInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                editExampleInput.del();
        }
        
        if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
            auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
            
            editPhoneticInput.setFocus(editPhoneticInput.click(p));
            editTypeInput.setFocus(editTypeInput.click(p));
            editMeaningInput.setFocus(editMeaningInput.click(p));
            editExampleInput.setFocus(editExampleInput.click(p));
            
            if(saveEditBtn.click(p)) {
                saveEditBtn.press();
                if(onEdit && !lastShownWord.empty()) {
                    bool success = onEdit(lastShownWord, editTypeInput.get(), editPhoneticInput.get(), editMeaningInput.get(), editExampleInput.get());
                    if(success) {
                        st.success("Đã sửa từ thành công!");
                        showEditPanel = false;
                        resetEditPanel();
                        search();
                    }
                    else {
                        st.error("Lỗi khi sửa từ!");
                    }
                }
            }
            
            if(cancelEditBtn.click(p)) {
                cancelEditBtn.press();
                showEditPanel = false;
            }

            if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
                showEditPanel = false;
                resetEditPanel();
            }
        }
        return;
    }
    
    // Add Events
    if(showAddPanel) {
        if(e.type == Event::TextEntered) {
            uint32_t u = e.text.unicode;
            if(u >= 32 && u < 127) {
                if(addWordInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                addWordInput.add((char)u);
                else if(addPhoneticInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) addPhoneticInput.add((char)u);
                else if(addTypeInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) addTypeInput.add((char)u);
                else if(addMeaningInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) addMeaningInput.add((char)u);
                else if(addExampleInput.click(w.mapPixelToCoords(Mouse::getPosition(w)))) addExampleInput.add((char)u);
            }
        }
        
        if(e.type == Event::KeyPressed && e.key.code == Keyboard::BackSpace) {
            if(addWordInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                addWordInput.del();
            else if(addPhoneticInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                addPhoneticInput.del();
            else if(addTypeInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                addTypeInput.del();
            else if(addMeaningInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                addMeaningInput.del();
            else if(addExampleInput.click(w.mapPixelToCoords(Mouse::getPosition(w))))
                addExampleInput.del();
        }
        
        if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
            auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
            
            addWordInput.setFocus(addWordInput.click(p));
            addPhoneticInput.setFocus(addPhoneticInput.click(p));
            addTypeInput.setFocus(addTypeInput.click(p));
            addMeaningInput.setFocus(addMeaningInput.click(p));
            addExampleInput.setFocus(addExampleInput.click(p));
            
            if(saveAddBtn.click(p)) {
                saveAddBtn.press();
                string word = addWordInput.get();
                if(onAdd && !word.empty()) {
                    bool success = onAdd(word, addTypeInput.get(), addPhoneticInput.get(), addMeaningInput.get(), addExampleInput.get());
                    if(success) {
                        st.success("Đã thêm từ thành công!");
                        showAddPanel = false;
                        resetAddPanel();
                    }
                    else {
                        st.error("Từ đã tồn tại!");
                    }
                }
            }
            
            if(cancelAddBtn.click(p)) {
                cancelAddBtn.press();
                showAddPanel = false;
                resetAddPanel();
            }
        }
        if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
            showAddPanel = false;
            resetAddPanel();
        }
        return;
    }
    
    if(e.type == Event::TextEntered) {
        uint32_t u = e.text.unicode;
        if(u >= 32 && u < 127) {
            inp.add((char)u);
            isChanged = true;
        }
    }
    
    if(e.type == Event::KeyPressed) {
        if(e.key.code == Keyboard::BackSpace) {
            inp.del();
            isChanged = true;
        }
        if(e.key.code == Keyboard::Enter) {
            isChanged = false;
            search();
        }
        if(e.key.code == Keyboard::Escape && onBack) {
            onBack();
        }
        if(e.key.code == Keyboard::Up) {
            if(suggestions.size() > 0 && sugIndex > 0) {
                sugIndex--;
                if(!suggestions[sugIndex].empty()) {
                    inp.setText(suggestions[sugIndex]);
                }
            }
            isChanged = false;
        }
        if(e.key.code == Keyboard::Down) {
            if(suggestions.size() > 0 && sugIndex < (int)suggestions.size()-1) {
                sugIndex++;
                if(!suggestions[sugIndex].empty()) {
                    inp.setText(suggestions[sugIndex]);
                }
            }
            isChanged = false;
        }
    }
    
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        // Search button
        if(sb.click(p)) {
            isChanged = false;
            sb.press();
            search();
        }

        // Back button
        if(bb.click(p)) {
            bb.press(); 
            if(onBack) {
                inp.clear();
                suggestions.assign(10, string());
                for(int i = 0; i < 10; ++i) suggestionText[i].setString("");
                sugIndex = -1;
                onBack();
            }
        }
        
        // Edit button
        if(editBtn.click(p) && !lastShownWord.empty()) {
            if(!currentUser->isAdmin()) {
                st.error("Lỗi: User không được phép sửa từ.");
            }
            else {
                editBtn.press();
                showEditPanel = true;
            }
        }
        
        // Delete button
        if(delBtn.click(p) && !lastShownWord.empty()) {
            if(!currentUser->isAdmin()) {
                st.error("Lỗi: User không được phép xóa từ.");
            }
            else {
                delBtn.press();
                if(onDelete) {
                    bool success = onDelete(lastShownWord);
                    if(success) {
                        st.success("Đã xóa từ thành công!");
                        res.hide();
                        lastShownWord.clear();
                    }
                    else {
                        st.error("Lỗi khi xóa từ!");
                    }
                }
            }
        }
        
        // Add button
        if(addBtn.click(p)) {
            if(!currentUser->isAdmin()) {
                st.error("Lỗi: User không được phép thêm từ.");
            }
            else {
                addBtn.press();
                showAddPanel = true;
            }
        }
        
        inp.setFocus(inp.click(p));
    }
}

void Dict::update(Vector2f m, float dt) {
    if(showEditPanel) {
        editPhoneticInput.update(dt);
        editTypeInput.update(dt);
        editMeaningInput.update(dt);
        editExampleInput.update(dt);
        saveEditBtn.update(m, dt);
        cancelEditBtn.update(m, dt);
        st.update(dt);
        return;
    }
    
    if(showAddPanel) {
        addWordInput.update(dt);
        addPhoneticInput.update(dt);
        addTypeInput.update(dt);
        addMeaningInput.update(dt);
        addExampleInput.update(dt);
        saveAddBtn.update(m, dt);
        cancelAddBtn.update(m, dt);
        st.update(dt);
        return;
    }
    
    inp.update(dt);
    sb.update(m, dt);
    bb.update(m, dt);
    editBtn.update(m, dt);
    delBtn.update(m, dt);
    addBtn.update(m, dt);
    res.update(dt);
    st.update(dt);

    string cur = inp.get();
    if(isChanged == true) {
        res.hide();
        lastShownWord.clear();
        if(cur.empty()) {
            suggestions.assign(10, string());
            for(int i = 0; i < 10; ++i) suggestionText[i].setString("");
            sugIndex = -1;
            return;
        }
        if(onSuggest) {
            auto reslist = onSuggest(0, cur);
            suggestions.clear();
            for(size_t i = 0; i < reslist.size() && i < 10; ++i) suggestions.push_back(reslist[i]);
            for(int i = 0; i < 10; ++i) {
                if(i > (int)suggestions.size() - 1) break;
                suggestionText[i].setString(toUTF8(suggestions[i]));
                suggestionText[i].setPosition(70.f, 210.f + i * 32.f);
            }
            sugIndex = -1;
        }
    }
}

void Dict::draw(RenderTarget& rt) {
    RectangleShape bg({1280,800}); 
    bg.setFillColor(Theme::BG); 
    rt.draw(bg);
    
    for(int i = 0; i < 3; i++) {
        CircleShape deco(80 + i*40);
        deco.setPosition(1100 + i*50, 600 + i*30);
        auto c = Theme::ACCENT; 
        c.a = 10 - i*3; 
        deco.setFillColor(c); 
        rt.draw(deco);
    }
    
    rt.draw(title);
    bb.draw(rt);
    inp.draw(rt);
    sb.draw(rt);

    int count = 0;
    for(string w : suggestions) {
        if(!w.empty()) count++;
    }
    RectangleShape sugBox({800.f, count* 32.f});
    sugBox.setPosition(50.f, 204.f);
    sugBox.setFillColor(Color(255,255,255,200));
    sugBox.setOutlineThickness(1);
    sugBox.setOutlineColor(Theme::BORDER);
    rt.draw(sugBox);

    for(int i = 0; i < 10; ++i) {
        if(i > (int)suggestions.size() - 1) break;
        if(i == sugIndex && !suggestions[i].empty()) {
            RectangleShape hl({780.f, 28.f});
            hl.setPosition(60.f, 207.f + i * 32.f);
            Color hc = Theme::ACCENT;
            hc.a = 25;
            hl.setFillColor(hc);
            rt.draw(hl);
            suggestionText[i].setFillColor(Theme::ACCENT);
        } 
        else {
            suggestionText[i].setFillColor(Theme::TEXT);
        }
        rt.draw(suggestionText[i]);
    }
    
    editBtn.draw(rt);
    delBtn.draw(rt);
    addBtn.draw(rt);
    st.draw(rt);
    res.draw(rt);
    
    if(showEditPanel) {
        RectangleShape overlay({1280, 800});
        overlay.setFillColor(Color(0, 0, 0, 150));
        rt.draw(overlay);
        
        rt.draw(editPanel);
        rt.draw(editPanelTitle);
        
        editPhoneticInput.draw(rt);
        editTypeInput.draw(rt);
        editMeaningInput.draw(rt);
        editExampleInput.draw(rt);
        
        saveEditBtn.draw(rt);
        cancelEditBtn.draw(rt);
        st.draw(rt);
    }

    if(showAddPanel) {
        RectangleShape overlay({1280, 800});
        overlay.setFillColor(Color(0, 0, 0, 150));
        rt.draw(overlay);
        
        rt.draw(addPanel);
        rt.draw(addPanelTitle);
        
        addWordInput.draw(rt);
        addPhoneticInput.draw(rt);
        addTypeInput.draw(rt);
        addMeaningInput.draw(rt);
        addExampleInput.draw(rt);
        
        saveAddBtn.draw(rt);
        cancelAddBtn.draw(rt);
        st.draw(rt);
    }
}

void Dict::search() {
    string txt = inp.get();
    if(txt.empty()) { 
        res.hide();
        return; 
    }
    if(onSearch) onSearch(txt);
}

void Dict::showResult(const string& ww, const string& pp, const string& dd, const string& ee) {
    res.show(ww, pp, dd, ee);
    st.success("Tìm thấy kết quả");
    lastShownWord = ww;
    
    editPhoneticInput.setText(pp);
    editTypeInput.setText("");
    editMeaningInput.setText(dd);
    editExampleInput.setText(ee);
}

void Dict::showNotFound(const string& ww, const string& ss) {
    res.show("Không Tìm Thấy", "", 
        "Từ '" + ww + "' không có trong từ điển.\nVui lòng kiểm tra chính tả hoặc thử từ khác.",
        ss);
    st.error("Không tìm thấy");
    lastShownWord.clear();
}

void Dict::clearResult() { 
    res.hide(); 
    lastShownWord.clear();
}

User* Dict::getCurrentUser() {
    return currentUser;
}

void Dict::setCurrentUser(User* u) {
    currentUser = u;
}

void Dict::resetEditPanel() {
    editPhoneticInput.clear();
    editPhoneticInput.setFocus(false);
    editTypeInput.clear();
    editTypeInput.setFocus(false);
    editMeaningInput.clear();
    editMeaningInput.setFocus(false);
    editExampleInput.clear();
    editExampleInput.setFocus(false);
}

void Dict::resetAddPanel() {
    addWordInput.clear();
    addWordInput.setFocus(false);
    addPhoneticInput.clear();
    addPhoneticInput.setFocus(false);
    addTypeInput.clear();
    addTypeInput.setFocus(false);
    addMeaningInput.clear();
    addMeaningInput.setFocus(false);
    addExampleInput.clear();
    addExampleInput.setFocus(false);
}

// ============ FAV ============
Fav::Fav(const Font& font) 
    : f(font), bb(f, "← Quay Lại", 50,50,160,55, Theme::LIGHT, Color(148,163,184)) {
    title.setFont(f);
    title.setString(toUTF8("Từ Yêu Thích"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(230,58);
    
    box.setPosition(50,150);
    box.setSize({1180,600});
    box.setFillColor(Color::White);
    box.setOutlineThickness(2);
    box.setOutlineColor(Theme::BORDER);
}

void Fav::setWords(const vector<string>& words) {
    items.clear();
    float y = 180;
    for(const auto& w : words) {
        if(y > 700) break;
        Text item;
        item.setFont(f);
        item.setString(toUTF8("♥ " + w));
        item.setCharacterSize(20);
        item.setFillColor(Theme::TEXT);
        item.setPosition(80, y);
        items.push_back(item);
        y += 40;
    }
}

void Fav::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        if(bb.click(p)) { bb.press(); if(onBack) onBack(); }
    }
    if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
        if(onBack) onBack();
    }
}

void Fav::update(Vector2f m, float dt) {
    bb.update(m, dt);
}

void Fav::draw(RenderTarget& rt) {
    RectangleShape bg({1280,800}); 
    bg.setFillColor(Theme::BG); 
    rt.draw(bg);
    rt.draw(title);
    bb.draw(rt);
    rt.draw(box);
    for(auto& item : items) rt.draw(item);
}

// ============ HIST ============
Hist::Hist(const Font& font)
    : f(font), 
      bb(f, "← Quay Lại", 50,50,160,55, Theme::LIGHT, Color(148,163,184)),
      cb(f, "Xóa Lịch Sử", 1070,50,160,55, Theme::ERROR, Color(220,38,38)) 
{
    title.setFont(f);
    title.setString(toUTF8("Lịch Sử Tra Cứu"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(230,58);
    
    box.setPosition(50,150);
    box.setSize({1180,600});
    box.setFillColor(Color::White);
    box.setOutlineThickness(2);
    box.setOutlineColor(Theme::BORDER);
}

void Hist::setWords(const vector<string>& words) {
    items.clear();
    float y = 180;
    for(const auto& w : words) {
        if(y > 700) break;
        Text item;
        item.setFont(f);
        item.setString(toUTF8("• " + w));
        item.setCharacterSize(20);
        item.setFillColor(Theme::TEXT);
        item.setPosition(80, y);
        items.push_back(item);
        y += 40;
    }
}

void Hist::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        if(bb.click(p)) {
            bb.press();
            if(onBack) onBack();
        }
        if(cb.click(p)) {
            cb.press();
            if(onClear) onClear();
        }
    }
    if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
        if(onBack) onBack();
    }
}

void Hist::update(Vector2f m, float dt) {
    bb.update(m, dt);
    cb.update(m, dt);
}

void Hist::draw(RenderTarget& rt) {
    RectangleShape bg({1280,800}); 
    bg.setFillColor(Theme::BG); 
    rt.draw(bg);
    rt.draw(title);
    bb.draw(rt);
    cb.draw(rt);
    rt.draw(box);
    for(auto& item : items) rt.draw(item);
}

// ============ MAIN UI ============
DictionaryUI::DictionaryUI(): loggedIn(false), showingRegister(false), scr(MENU) {
    bool fontLoaded = loadFont({
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "arial.ttf"
    });
    
    if(!fontLoaded) {
        cout << "Không thể load font!\n";
    }
    
    login = make_unique<LoginScreen>(f);
    registerScreen = make_unique<RegisterScreen>(f);
    
    login->onLogin = [this](const string& u, const string& p) {
        if(onLogin) onLogin(u,p);
    };
    
    login->onRegister = [this]() {
        showingRegister = true;
        registerScreen->clearRegisterInfo();
    };
    
    registerScreen->onRegister = [this](const string& u, const string& p, const string& fn, const string& em) {
        if (onRegister) onRegister(u, p, fn, em);
    };
    
    registerScreen->onBack = [this]() {
        showingRegister = false;
    };
    
    menu = make_unique<Menu>(f);
    dict = make_unique<Dict>(f);
    game = make_unique<GameScreen>(f);
    fav  = make_unique<Fav>(f);
    hist = make_unique<Hist>(f);
    scramble = make_unique<WordScrambleScreen>(f);
    chain = make_unique<WordChainScreen>(f);
    bee = make_unique<SpellingBeeScreen>(f);
}

bool DictionaryUI::loadFont(const vector<string>& paths) {
    for(const auto& p : paths) {
        if(f.loadFromFile(p)) {
            menu = make_unique<Menu>(f);
            dict = make_unique<Dict>(f);
            game = make_unique<GameScreen>(f);
            fav = make_unique<Fav>(f);
            hist = make_unique<Hist>(f);
            scramble = make_unique<WordScrambleScreen>(f);
            chain = make_unique<WordChainScreen>(f);
            bee = make_unique<SpellingBeeScreen>(f);
            
            menu->onClick = [this](int idx) {
                switch(idx) {
                    case 0: scr = DICT; dict->clearResult(); break;
                    case 1: scr = GAME; break;
                    case 2: scr = FAV; break;
                    case 3: scr = HIST; break;
                }
            };
            
            dict->onBack = [this]() { 
                scr = MENU; 
            };
            dict->onSearch = [this](const string& w) { 
                if(onSearch) onSearch(w); 
            };
            
            game->onBack = [this]() { 
                scr = MENU; 
            };
            game->onSelectGame = [this](int idx) {
                switch(idx) {
                    case 0: 
                        scr = GAME_SCRAMBLE;
                        if(onGetRandomWords) {
                            scramble->init(onGetRandomWords());
                        }
                        break;
                    case 1:
                        scr = GAME_CHAIN;
                        chain->init("elephant"); 
                        break;
                    case 2:
                        scr = GAME_BEE;
                        bee->init();
                        break;
                }
            };
            
            scramble->onBack = [this]() {
                scr = GAME;
            };
            
            chain->onBack = [this]() {
                scr = GAME;
            };
            chain->onValidate = [this](const string& word) -> bool {
                return true;
            };
            
            bee->onBack = [this]() {
                scr = GAME;
            };
            bee->onValidate = [this](const string& word) -> bool {
                return true;
            };
            
            fav->onBack = [this]() { 
                scr = MENU; 
            };
            hist->onBack = [this]() { 
                scr = MENU; 
            };
            hist->onClear = [this]() { 
                if(onClearHist) onClearHist(); 
            };
            
            return true;
        }
    }
    return false;
}

void DictionaryUI::event(const Event& e, RenderWindow& w) {
     if(!loggedIn) {
        if(showingRegister) {
            registerScreen->event(e, w);
        }
        else {
            login->event(e, w);
        }
        return;
    }
    switch(scr) {
        case MENU: menu->event(e, w); break;
        case DICT: dict->event(e, w); break;
        case GAME: game->event(e, w); break;
        case FAV: fav->event(e, w); break;
        case HIST: hist->event(e, w); break;
        case GAME_SCRAMBLE: scramble->event(e, w); break;
        case GAME_CHAIN: chain->event(e, w); break;
        case GAME_BEE: bee->event(e, w); break;
    }
}

void DictionaryUI::update(Vector2f m, float dt) {
    if(!loggedIn) {
        if(showingRegister) {
            registerScreen->update(m, dt); // Sửa ở đây
        }
        else {
            login->update(m, dt);
        }
        return;
    }
    switch(scr) {
        case MENU: menu->update(m, dt); break;
        case DICT: dict->update(m, dt); break;
        case GAME: game->update(m, dt); break;  
        case FAV: fav->update(m, dt); break;
        case HIST: hist->update(m, dt); break;
        case GAME_SCRAMBLE: scramble->update(m, dt); break;
        case GAME_CHAIN: chain->update(m, dt); break;
        case GAME_BEE: bee->update(m, dt); break;
    }
}

void DictionaryUI::draw(RenderTarget& rt) {
    if(!loggedIn) {
        if(showingRegister) {
            registerScreen->draw(rt);
        }
        else {
            login->draw(rt);
        }
        return;
    }
    switch(scr) {
        case MENU: menu->draw(rt); break;
        case DICT: dict->draw(rt); break;
        case GAME: game->draw(rt); break; 
        case FAV: fav->draw(rt); break;
        case HIST: hist->draw(rt); break;
        case GAME_SCRAMBLE: scramble->draw(rt); break;
        case GAME_CHAIN: chain->draw(rt); break;
        case GAME_BEE: bee->draw(rt); break;
    }
}

void DictionaryUI::setRegisterMessage(const string& msg, bool error) {
    if (registerScreen) registerScreen->setMessage(msg, error);
}

void DictionaryUI::showResult(const string& w, const string& p, const string& d, const string& e) {
    scr = DICT;
    dict->showResult(w, p, d, e);
    cout << "Found word: " << w << " phienam=" << p << "\n";
}

void DictionaryUI::showNotFound(const string& w, const string& s) {
    dict->showNotFound(w, s);
}

void DictionaryUI::setFavs(const vector<string>& words) {
    fav->setWords(words);
}

void DictionaryUI::setHist(const vector<string>& words) {
    hist->setWords(words);
}

void DictionaryUI::setHist(const list<string>& words) {
    vector<string> v;
    v.reserve(words.size());
    for(const auto& s : words) v.push_back(s);
    hist->setWords(v);
}

void DictionaryUI::toMenu() { 
    scr = MENU; 
}

void DictionaryUI::toDict() { 
    scr = DICT; 
    dict->clearResult(); 
}

DictionaryUI::Screen DictionaryUI::getScreen() { 
    return scr; 
}

void DictionaryUI::setLoginMessage(const string& msg, bool error) {
    if(login) login->setMessage(msg, error);
}

void DictionaryUI::clearLoginInfo() {
    if(login) login->clearInfo();
}

bool DictionaryUI::getShouldLogout() {
    return shouldLogout;
}

void DictionaryUI::setAuthenticated(bool v) { 
    loggedIn = v; 
}

bool DictionaryUI::isAuthenticated() const { 
    return loggedIn; 
}

void DictionaryUI::setDictCurrentUser(User* u) {
    dict->setCurrentUser(u);
}

void DictionaryUI::runUser(RenderWindow& window, Dictionary& dict, User* currentUser) {
    shouldLogout = false;

    if(this->dict) {
        this->dict->onSuggest = [this](int pos, const string& s) {
            if(onSuggest) return onSuggest(pos, s);
            return vector<string>();
        };
        this->dict->onDelete = [&dict, this](const string& word) {
            bool success = dict.XoaTu(word);
            if(success) {
                this->dict->clearResult();
            }
            return success;
        };
        
        this->dict->onEdit = [&dict](const string& word, const string& type, const string& phonetic, const string& meaning, const string& example) {
            return dict.SuaTu(word, type, phonetic, meaning, example);
        };
        
        this->dict->onAdd = [&dict](string word, const string& type, const string& phonetic, const string& meaning, const string& example) {
            return dict.ThemTuMoi(word, type, phonetic, meaning, example);
        };
    }

    if(this->menu) {
        this->menu->onBack = [this]() {
            this->shouldLogout = true;
        };
    }
    
    // Games callback
    if(chain) {
        chain->onValidate = [&dict](const string& word) -> bool {
            return dict.TimKiem(word) != nullptr;
        };
    }
    
    if(bee) {
        bee->onValidate = [&dict](const string& word) -> bool {
            return dict.TimKiem(word) != nullptr;
        };
    }
    
    onGetRandomWords = [&dict]() -> vector<string> {
        vector<string> words;
        for(int i = 0; i < 10; i++) {
            words.push_back(dict.ChonTuNgauNhien());
        }
        return words;
    };
    
    setHist(currentUser->getLichSuTimKiem());

    auto prevOnSearch = onSearch;
    onSearch = [this, &dict, currentUser, prevOnSearch](const string& q) {
        Word* p = dict.TimKiem(q);
        if(p) {
            showResult(p->getTu(), p->getPhienam(), p->getNghia(), p->getVidu());
            currentUser->themvaoLichSu(q);
            setHist(currentUser->getLichSuTimKiem());
        } 
        else {
            showNotFound(q, "Vui lòng kiểm tra chính tả hoặc thử từ khác.");
        }
        if(prevOnSearch) prevOnSearch(q);
    };

    Clock clk;
    while(window.isOpen()) {
        Event e;
        while(window.pollEvent(e)) {
            if(e.type == Event::Closed) return;
            if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
                return;
            }
            if(shouldLogout == true) {
                return;
            }
            event(e, window);
        }

        float dt = clk.restart().asSeconds();
        Vector2i mp = Mouse::getPosition(window);
        update(Vector2f((float)mp.x, (float)mp.y), dt);

        window.clear(Color::White);
        draw(window);
        window.display();
    }
}

void DictionaryUI::runAdmin(RenderWindow& window, Dictionary& dict, User* currentUser) {
    shouldLogout = false;

    if(this->dict) {
        this->dict->onSuggest = [this](int pos, const string& s) {
            if(onSuggest) return onSuggest(pos, s);
            return vector<string>();
        };

        this->dict->onDelete = [&dict, this](const string& word) {
            bool success = dict.XoaTu(word);
            if(success) {
                this->dict->clearResult();
            }
            return success;
        };
        
        this->dict->onEdit = [&dict](const string& word, const string& type, const string& phonetic, const string& meaning, const string& example) {
            return dict.SuaTu(word, type, phonetic, meaning, example);
        };
        
        this->dict->onAdd = [&dict](string word, const string& type, const string& phonetic, const string& meaning, const string& example) {
            return dict.ThemTuMoi(word, type, phonetic, meaning, example);
        };
    }

    if(this->menu) {
        this->menu->onBack = [this]() {
            this->shouldLogout = true;
        };
    }
    
    // Games callback
    if(chain) {
        chain->onValidate = [&dict](const string& word) -> bool {
            return dict.TimKiem(word) != nullptr;
        };
    }
    
    if(bee) {
        bee->onValidate = [&dict](const string& word) -> bool {
            return dict.TimKiem(word) != nullptr;
        };
    }
    
    onGetRandomWords = [&dict]() -> vector<string> {
        vector<string> words;
        for(int i = 0; i < 10; i++) {
            words.push_back(dict.ChonTuNgauNhien());
        }
        return words;
    };
    
    setHist(currentUser->getLichSuTimKiem());

    auto prevOnSearch = onSearch;
    onSearch = [this, &dict, currentUser, prevOnSearch](const string& q) {
        Word* p = dict.TimKiem(q);
        if(p) {
            showResult(p->getTu(), p->getPhienam(), p->getNghia(), p->getVidu());
            if(currentUser) {
                currentUser->themvaoLichSu(q);
                setHist(currentUser->getLichSuTimKiem());
            }
        } 
        else {
            showNotFound(q, "Vui lòng kiểm tra chính tả hoặc thử từ khác.");
        }
        if(prevOnSearch) prevOnSearch(q);
    };

    Clock clk;
    while(window.isOpen()) {
        Event e;
        while(window.pollEvent(e)) {
            if(e.type == Event::Closed) return;
            if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
                return;
            }
            if(shouldLogout == true) {
                return;
            }
            event(e, window);
        }

        float dt = clk.restart().asSeconds();
        Vector2i mp = Mouse::getPosition(window);
        update(Vector2f((float)mp.x, (float)mp.y), dt);

        window.clear(Color::White);
        draw(window);
        window.display();
    }
}

WordScrambleScreen::WordScrambleScreen(const Font& font) 
    : f(font),
      inp(f, "Nhập từ đúng...", 340, 400, 600, 60),
      submitBtn(f, "Trả Lời", 395, 490, 180, 55, Theme::ACCENT, Theme::HOVER),
      hintBtn(f, "Gợi Ý", 595, 490, 140, 55, Theme::SUCCESS, Color(22,163,74)),
      skipBtn(f, "Bỏ Qua", 755, 490, 140, 55, Theme::LIGHT, Color(148,163,184)),
      bb(f, "← Menu Game", 50, 50, 180, 55, Theme::LIGHT, Color(148,163,184)),
      st(f, 640, 580),
      score(0), wordIndex(0), gameOver(false) {
    
    title.setFont(f);
    title.setString(toUTF8("Sắp Xếp Chữ"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(490, 58);
    
    scoreText.setFont(f);
    scoreText.setCharacterSize(28);
    scoreText.setFillColor(Theme::TEXT);
    scoreText.setStyle(Text::Bold);
    scoreText.setPosition(1050, 58);
    
    scrambledText.setFont(f);
    scrambledText.setCharacterSize(56);
    scrambledText.setFillColor(Theme::ACCENT);
    scrambledText.setStyle(Text::Bold);
    
    hintText.setFont(f);
    hintText.setCharacterSize(20);
    hintText.setFillColor(Theme::LIGHT);
}

void WordScrambleScreen::init(const vector<string>& wordList) {
    words = wordList;
    score = 0;
    wordIndex = 0;
    gameOver = false;
    loadNewWord();
}

void WordScrambleScreen::loadNewWord() {
    if(wordIndex >= words.size()) {
        gameOver = true;
        return;
    }
    currentWord = words[wordIndex++];
    scrambleWord();
    inp.clear();
    hintText.setString("");
}

void WordScrambleScreen::scrambleWord() {
    scrambled = currentWord;
    for(int i = 0; i < 20; i++) {
        int a = rand() % scrambled.size();
        int b = rand() % scrambled.size();
        swap(scrambled[a], scrambled[b]);
    }
    scrambledText.setString(toUTF8(scrambled));
    auto b = scrambledText.getLocalBounds();
    scrambledText.setPosition(640 - b.width/2, 250);
}

void WordScrambleScreen::checkAnswer() {
    string answer = toLower(inp.get());
    if(answer == currentWord) {
        score += 10;
        st.success("Chính xác! +10 điểm");
        loadNewWord();
    }
    else {
        st.error("Sai rồi! Thử lại nhé");
    }
}

void WordScrambleScreen::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::TextEntered && !gameOver) {
        uint32_t u = e.text.unicode;
        if(u >= 32 && u < 127) inp.add((char)u);
    }
    
    if(e.type == Event::KeyPressed) {
        if(e.key.code == Keyboard::BackSpace && !gameOver) inp.del();
        if(e.key.code == Keyboard::Enter && !gameOver) checkAnswer();
        if(e.key.code == Keyboard::Escape) { if(onBack) onBack(); }
    }
    
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        
        if(bb.click(p)) { 
            bb.press();
            if(onBack) onBack();
        }
        
        if(!gameOver) {
            inp.setFocus(inp.click(p));
            
            if(submitBtn.click(p)) {
                submitBtn.press();
                checkAnswer();
            }
            
            if(hintBtn.click(p)) {
                hintBtn.press();
                if(currentWord.length() > 0) {
                    hintText.setString(toUTF8("Gợi ý: Bắt đầu bằng '" + string(1, currentWord[0]) + "'"));
                    auto b = hintText.getLocalBounds();
                    hintText.setPosition(640 - b.width/2, 360);
                }
            }
            
            if(skipBtn.click(p)) {
                skipBtn.press();
                st.error("Đáp án: " + currentWord);
                loadNewWord();
            }
        }
    }
}

void WordScrambleScreen::update(Vector2f m, float dt) {
    bb.update(m, dt);
    if(!gameOver) {
        inp.update(dt);
        submitBtn.update(m, dt);
        hintBtn.update(m, dt);
        skipBtn.update(m, dt);
    }
    st.update(dt);
    scoreText.setString(toUTF8("Điểm: " + to_string(score)));
}

void WordScrambleScreen::draw(RenderTarget& rt) {
    RectangleShape bg({1280, 800});
    bg.setFillColor(Theme::BG);
    rt.draw(bg);
    
    rt.draw(title);
    rt.draw(scoreText);
    bb.draw(rt);
    
    if(gameOver) {
        Text gameOverText;
        gameOverText.setFont(f);
        gameOverText.setString(toUTF8("Trò chơi kết thúc!\nĐiểm số: " + to_string(score)));
        gameOverText.setCharacterSize(48);
        gameOverText.setFillColor(Theme::ACCENT);
        gameOverText.setStyle(Text::Bold);
        auto b = gameOverText.getLocalBounds();
        gameOverText.setPosition(640 - b.width/2, 300);
        rt.draw(gameOverText);
    }
    else {
        RectangleShape wordBox({700, 120});
        wordBox.setPosition(290, 230);
        wordBox.setFillColor(Color::White);
        wordBox.setOutlineThickness(3);
        wordBox.setOutlineColor(Theme::ACCENT);
        rt.draw(wordBox);
        
        rt.draw(scrambledText);
        rt.draw(hintText);
        inp.draw(rt);
        submitBtn.draw(rt);
        hintBtn.draw(rt);
        skipBtn.draw(rt);
    }
    
    st.draw(rt);
}

WordChainScreen::WordChainScreen(const Font& font)
    : f(font),
      inp(f, "Nhập từ tiếp theo...", 290, 400, 700, 60),
      submitBtn(f, "Gửi", 540, 490, 200, 55, Theme::ACCENT, Theme::HOVER),
      bb(f, "← Menu Game", 50, 50, 180, 55, Theme::LIGHT, Color(148,163,184)),
      st(f, 640, 580),
      score(0), requiredFirstChar(' ') {
    
    title.setFont(f);
    title.setString(toUTF8("Nối Từ"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(560, 70);
    
    scoreText.setFont(f);
    scoreText.setCharacterSize(28);
    scoreText.setFillColor(Theme::TEXT);
    scoreText.setStyle(Text::Bold);
    scoreText.setPosition(1050, 58);
    
    lastWordText.setFont(f);
    lastWordText.setCharacterSize(48);
    lastWordText.setFillColor(Theme::ACCENT);
    lastWordText.setStyle(Text::Bold);
    
    instructionText.setFont(f);
    instructionText.setCharacterSize(22);
    instructionText.setFillColor(Theme::LIGHT);
}

void WordChainScreen::init(const string& startWord) {
    lastWord = startWord;
    usedWords.clear();
    usedWords.push_back(lastWord);
    chainHistory.clear();
    score = 0;
    requiredFirstChar = lastWord.back();
    
    lastWordText.setString(toUTF8(lastWord));
    auto b = lastWordText.getLocalBounds();
    lastWordText.setPosition(640 - b.width/2, 220);
    
    instructionText.setString(toUTF8("Nhập từ bắt đầu bằng '" + string(1, requiredFirstChar) + "'"));
    auto b2 = instructionText.getLocalBounds();
    instructionText.setPosition(640 - b2.width/2, 305);
}

void WordChainScreen::checkWord(const string& word) {
    string lower = toLower(word);
    
    if(lower.empty()) {
        st.error("Vui lòng nhập từ");
        return;
    }
    
    if(lower[0] != requiredFirstChar) {
        st.error("Từ phải bắt đầu bằng '" + string(1, requiredFirstChar) + "'");
        return;
    }
    
    if(find(usedWords.begin(), usedWords.end(), lower) != usedWords.end()) {
        st.error("Từ đã được sử dụng!");
        return;
    }
    
    if(onValidate && !onValidate(lower)) {
        st.error("Từ không có trong từ điển");
        return;
    }
    
    usedWords.push_back(lower);
    lastWord = lower;
    requiredFirstChar = lastWord.back();
    score += 10;
    
    st.success("Chính xác! +10 điểm");
    
    lastWordText.setString(toUTF8(lastWord));
    auto b = lastWordText.getLocalBounds();
    lastWordText.setPosition(640 - b.width/2, 220);
    
    instructionText.setString(toUTF8("Nhập từ bắt đầu bằng '" + string(1, requiredFirstChar) + "'"));
    auto b2 = instructionText.getLocalBounds();
    instructionText.setPosition(640 - b2.width/2, 300);
    
    inp.clear();
}

void WordChainScreen::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::TextEntered) {
        uint32_t u = e.text.unicode;
        if(u >= 32 && u < 127) inp.add((char)u);
    }
    
    if(e.type == Event::KeyPressed) {
        if(e.key.code == Keyboard::BackSpace) inp.del();
        if(e.key.code == Keyboard::Enter) checkWord(inp.get());
        if(e.key.code == Keyboard::Escape) {
            if(onBack) onBack();
        }
    }
    
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        
        if(bb.click(p)) {
            bb.press();
            if(onBack) onBack();
        }
        
        inp.setFocus(inp.click(p));
        
        if(submitBtn.click(p)) {
            submitBtn.press();
            checkWord(inp.get());
        }
    }
}

void WordChainScreen::update(Vector2f m, float dt) {
    bb.update(m, dt);
    inp.update(dt);
    submitBtn.update(m, dt);
    st.update(dt);
    scoreText.setString(toUTF8("Điểm: " + to_string(score)));
}

void WordChainScreen::draw(RenderTarget& rt) {
    RectangleShape bg({1280, 800});
    bg.setFillColor(Theme::BG);
    rt.draw(bg);
    
    rt.draw(title);
    rt.draw(scoreText);
    bb.draw(rt);
    
    RectangleShape wordBox({600, 100});
    wordBox.setPosition(340, 200);
    wordBox.setFillColor(Color::White);
    wordBox.setOutlineThickness(3);
    wordBox.setOutlineColor(Theme::ACCENT);
    rt.draw(wordBox);
    
    rt.draw(lastWordText);
    rt.draw(instructionText);
    inp.draw(rt);
    submitBtn.draw(rt);
    st.draw(rt);
    
    RectangleShape histBox({1180, 150});
    histBox.setPosition(50, 600);
    histBox.setFillColor(Color(255, 255, 255, 150));
    histBox.setOutlineThickness(2);
    histBox.setOutlineColor(Theme::BORDER);
    rt.draw(histBox);
    
    Text histTitle(toUTF8("Chuỗi từ:"), f, 18);
    histTitle.setFillColor(Theme::TEXT);
    histTitle.setPosition(70, 615);
    rt.draw(histTitle);
    
    string chain = "";
    for(size_t i = 0; i < usedWords.size(); i++) {
        chain += usedWords[i];
        if(i < usedWords.size() - 1) chain += " → ";
    }
    Text histText(toUTF8(chain), f, 16);
    histText.setFillColor(Theme::LIGHT);
    histText.setPosition(70, 650);
    rt.draw(histText);
}

SpellingBeeScreen::SpellingBeeScreen(const Font& font)
    : f(font),
      inp(f, "Nhập từ từ các chữ cái...", 290, 500, 700, 60),
      submitBtn(f, "Gửi", 450, 590, 180, 55, Theme::ACCENT, Theme::HOVER),
      shuffleBtn(f, "Xáo Trộn", 650, 590, 180, 55, Theme::SUCCESS, Color(22,163,74)),
      bb(f, "← Menu Game", 50, 50, 180, 55, Theme::LIGHT, Color(148,163,184)),
      st(f, 640, 680),
      score(0) {
    
    title.setFont(f);
    title.setString(toUTF8("Spelling Bee"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(490, 58);
    
    scoreText.setFont(f);
    scoreText.setCharacterSize(28);
    scoreText.setFillColor(Theme::TEXT);
    scoreText.setStyle(Text::Bold);
    scoreText.setPosition(1050, 58);
    
    instructionText.setFont(f);
    instructionText.setString(toUTF8("Tạo từ từ 7 chữ cái. Phải chứa chữ cái màu vàng ở giữa!"));
    instructionText.setCharacterSize(18);
    instructionText.setFillColor(Theme::LIGHT);
    auto b = instructionText.getLocalBounds();
    instructionText.setPosition(640 - b.width/2, 140);
    
    centerCircle.setRadius(50);
    centerCircle.setFillColor(Color(251, 191, 36));
    centerCircle.setOutlineThickness(3);
    centerCircle.setOutlineColor(Theme::ACCENT);
    centerCircle.setPosition(590, 280);
    
    for(int i = 0; i < 6; i++) {
        CircleShape c(45);
        c.setFillColor(Color::White);
        c.setOutlineThickness(3);
        c.setOutlineColor(Theme::BORDER);
        float angle = i * 60.0f * 3.14159f / 180.0f;
        float x = 640 + cos(angle) * 120 - 45;
        float y = 330 + sin(angle) * 120 - 45;
        c.setPosition(x, y);
        outerCircles.push_back(c);
    }
}

void SpellingBeeScreen::init() {
    score = 0;
    foundWords.clear();
    generateLetters();
    inp.clear();
}

void SpellingBeeScreen::generateLetters() {
    struct LetterSet {
        char center;
        string outer;
    };
    vector<LetterSet> sets = {
        {'a', "rnestl"},  
        {'e', "rdanot"},
        {'i', "ngtrsh"}, 
        {'o', "rndstw"},
        {'a', "mlrtpy"}, 
        {'e', "lcrtns"}, 
        {'i', "mlktpn"},
        {'o', "clrstm"},  
        {'a', "bcdegr"},  
        {'e', "hlmnps"}, 
        {'i', "cdflst"},
        {'o', "bfglnt"}, 
        {'u', "dgmnrt"},
        {'a', "chknps"}, 
        {'e', "bdfgkw"},  
        {'i', "bgmnvw"},  
    };
    
    if(rand() % 3 == 0){
        const string vowels = "aeiou";
        const string common = "rstlndeahiom"; 
        
        char centerVowel = vowels[rand() % vowels.length()];
        string outerRandom = "";
        
        for(int i = 0; i < 3 + rand() % 2; i++) {
            char c = common[rand() % common.length()];
            if(c != centerVowel && outerRandom.find(c) == string::npos) {
                outerRandom += c;
            }
        }
        
        for(int i = 0; i < 1 + rand() % 2; i++) {
            char v = vowels[rand() % vowels.length()];
            if(v != centerVowel && outerRandom.find(v) == string::npos) {
                outerRandom += v;
            }
        }
        
        while(outerRandom.length() < 6) {
            char c = common[rand() % common.length()];
            if(c != centerVowel && outerRandom.find(c) == string::npos) {
                outerRandom += c;
            }
        }
        
        sets.push_back({centerVowel, outerRandom.substr(0, 6)});
    }
    
    int idx = rand() % sets.size();
    centerLetter = sets[idx].center;
    
    outerLetters.clear();
    for(char c : sets[idx].outer) {
        outerLetters.push_back(c);
    }
    
    letters.clear();
    
    // Center letter
    Text ct;
    ct.setFont(f);
    ct.setString(string(1, toupper(centerLetter)));
    ct.setCharacterSize(40);
    ct.setFillColor(Theme::TEXT);
    ct.setStyle(Text::Bold);
    auto b = ct.getLocalBounds();
    ct.setPosition(640 - b.width/2, 330 - b.height/2 - 5);
    letters.push_back(ct);
    
    // Outer letters
    for(int i = 0; i < 6; i++) {
        Text t;
        t.setFont(f);
        t.setString(string(1, toupper(outerLetters[i])));
        t.setCharacterSize(36);
        t.setFillColor(Theme::TEXT);
        t.setStyle(Text::Bold);
        float angle = i * 60.0f * 3.14159f / 180.0f;
        float x = 640 + cos(angle) * 120;
        float y = 330 + sin(angle) * 120;
        auto lb = t.getLocalBounds();
        t.setPosition(x - lb.width/2, y - lb.height/2 - 5);
        letters.push_back(t);
    }
}

void SpellingBeeScreen::shuffleOuter() {
    generateLetters();
    for(int i = 0; i < 10; i++) {
        int a = rand() % 6;
        int b = rand() % 6;
        swap(outerLetters[a], outerLetters[b]);
    }
    
    for(int i = 0; i < 6; i++) {
        letters[i+1].setString(string(1, toupper(outerLetters[i])));
    }
}

void SpellingBeeScreen::checkWord(const string& word) {
    string lower = toLower(word);
    
    if(lower.length() < 1) {
        st.error("Từ phải có ít nhất 1 chữ cái");
        return;
    }
    
    if(lower.find(centerLetter) == string::npos) {
        st.error("Từ phải chứa chữ cái trung tâm '" + string(1, centerLetter) + "'");
        return;
    }
    
    string available = string(1, centerLetter);
    for(char c : outerLetters) available += c;
    
    for(char c : lower) {
        if(available.find(c) == string::npos) {
            st.error("Chỉ được dùng các chữ cái đã cho");
            return;
        }
    }
    
    // Check if already found
    for(auto& t : foundWords) {
        if(t.getString() == toUTF8(lower)) {
            st.error("Từ đã tìm thấy rồi");
            return;
        }
    }
    
    if(onValidate && !onValidate(lower)) {
        st.error("Từ không có trong từ điển");
        return;
    }
    
    int points = lower.length();
    score += points;
    st.success("Đúng! +" + to_string(points) + " điểm");
    
    Text t(toUTF8(lower), f, 18);
    t.setFillColor(Theme::TEXT);
    foundWords.push_back(t);
    
    inp.clear();
}

void SpellingBeeScreen::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::TextEntered) {
        uint32_t u = e.text.unicode;
        if(u >= 32 && u < 127) inp.add((char)u);
    }
    
    if(e.type == Event::KeyPressed) {
        if(e.key.code == Keyboard::BackSpace) inp.del();
        if(e.key.code == Keyboard::Enter) checkWord(inp.get());
        if(e.key.code == Keyboard::Escape) {
            if(onBack) onBack();
        }
    }
    
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        
        if(bb.click(p)) {
            bb.press();
            if(onBack) onBack();
        }
        
        inp.setFocus(inp.click(p));
        
        if(submitBtn.click(p)) {
            submitBtn.press();
            checkWord(inp.get());
        }
        
        if(shuffleBtn.click(p)) {
            shuffleBtn.press();
            shuffleOuter();
        }
    }
}

void SpellingBeeScreen::update(Vector2f m, float dt) {
    bb.update(m, dt);
    inp.update(dt);
    submitBtn.update(m, dt);
    shuffleBtn.update(m, dt);
    st.update(dt);
    scoreText.setString(toUTF8("Điểm: " + to_string(score)));
}

void SpellingBeeScreen::draw(RenderTarget& rt) {
    RectangleShape bg({1280, 800});
    bg.setFillColor(Theme::BG);
    rt.draw(bg);
    
    rt.draw(title);
    rt.draw(scoreText);
    rt.draw(instructionText);
    bb.draw(rt);
    
    rt.draw(centerCircle);
    for(auto& c : outerCircles) rt.draw(c);
    for(auto& l : letters) rt.draw(l);
    
    inp.draw(rt);
    submitBtn.draw(rt);
    shuffleBtn.draw(rt);
    st.draw(rt);
    
    // Show found words
    RectangleShape foundBox({250, 400});
    foundBox.setPosition(30, 180);
    foundBox.setFillColor(Color(255, 255, 255, 200));
    foundBox.setOutlineThickness(2);
    foundBox.setOutlineColor(Theme::BORDER);
    rt.draw(foundBox);
    
    Text foundTitle(toUTF8("Đã tìm thấy:"), f, 20);
    foundTitle.setFillColor(Theme::TEXT);
    foundTitle.setStyle(Text::Bold);
    foundTitle.setPosition(50, 195);
    rt.draw(foundTitle);
    
    float y = 230;
    for(auto& w : foundWords) {
        if(y > 550) break;
        w.setPosition(50, y);
        rt.draw(w);
        y += 25;
    }
}