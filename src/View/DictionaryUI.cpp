// DictionaryUI.cpp
#include "DictionaryUI.h"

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
    txt.push_back(ch);
    t.setString(txt);
}

void Input::del() {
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
    anim = 0;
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

// ============ MENU ============
Menu::Menu(const Font& font) : f(font), fade(0) {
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
        {"Tra Từ", "Tìm kiếm và tra cứu từ vựng\ntiếng Anh nhanh chóng", Color(79,70,229), 80,220},
        {"Chủ Đề", "Học từ vựng theo chủ đề\nvà lĩnh vực cụ thể", Color(236,72,153), 460,220},
        {"Trò Chơi", "Luyện tập từ vựng qua\ncác trò chơi thú vị", Color(34,197,94), 840,220},
        {"Yêu Thích", "Quản lý các từ đã lưu\nvào danh sách yêu thích", Color(251,146,60), 80,460},
        {"Lịch Sử", "Xem lại các từ đã\ntìm kiếm gần đây", Color(168,85,247), 460,460},
        {"Cài Đặt", "Tùy chỉnh các cài đặt\ncho ứng dụng", Color(100,116,139), 840,460}
    };
    
    for(auto& d : data) cards.emplace_back(f, d.t, d.d, d.c, d.x, d.y);
}

void Menu::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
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

void Menu::update(Vector2f m, float dt) {
    fade = min(1.f, fade + dt * 2);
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
    
    for(auto& c : cards) c.draw(rt);
    for(auto& p : parts) p.draw(rt);
}

// ============ DICT ============
Dict::Dict(const Font& font) 
    : f(font), 
      inp(f, "Nhập từ tiếng Anh cần tra...", 50,160,800,65),
      sb(f, "🔍 Tìm Kiếm", 880,160,300,65, Theme::ACCENT, Theme::HOVER),
      bb(f, "← Quay Lại", 50,50,160,55, Theme::LIGHT, Color(148,163,184)),
      res(f, 50,250,1180,500),
      st(f, 50,760) {
    title.setFont(f);
    title.setString(toUTF8("Từ Điển Tiếng Anh"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(230,58);
}

void Dict::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::TextEntered) {
        uint32_t u = e.text.unicode;
        if(u >= 32 && u < 127) inp.add((char)u);
    }
    
    if(e.type == Event::KeyPressed) {
        if(e.key.code == Keyboard::BackSpace) inp.del();
        if(e.key.code == Keyboard::Enter) search();
        if(e.key.code == Keyboard::Escape && onBack) onBack();
    }
    
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        if(sb.click(p)) { sb.press(); search(); }
        if(bb.click(p)) { bb.press(); if(onBack) onBack(); }
        inp.setFocus(inp.click(p));
    }
}

void Dict::update(Vector2f m, float dt) {
    inp.update(dt);
    sb.update(m, dt);
    bb.update(m, dt);
    res.update(dt);
    st.update(dt);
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
    res.draw(rt);
    st.draw(rt);
}

void Dict::search() {
    string txt = inp.get();
    if(txt.empty()) { res.hide(); return; }
    if(onSearch) onSearch(txt);
}

void Dict::showResult(const string& ww, const string& pp, const string& dd, const string& ee) {
    res.show(ww, pp, dd, ee);
    st.success("Tìm thấy kết quả");
}

void Dict::showNotFound(const string& ww, const string& ss) {
    res.show("Không Tìm Thấy", "", 
        "Từ '" + ww + "' không có trong từ điển.\nVui lòng kiểm tra chính tả hoặc thử từ khác.",
        ss);
    st.error("Không tìm thấy");
}

void Dict::clearResult() { 
    res.hide(); 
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
      cb(f, "Xóa Lịch Sử", 1070,50,160,55, Theme::ERROR, Color(220,38,38)) {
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
        if(bb.click(p)) { bb.press(); if(onBack) onBack(); }
        if(cb.click(p)) { cb.press(); if(onClear) onClear(); }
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

// ============ SETT ============
Sett::Sett(const Font& font)
    : f(font), bb(f, "← Quay Lại", 50,50,160,55, Theme::LIGHT, Color(148,163,184)) {
    title.setFont(f);
    title.setString(toUTF8("Cài Đặt"));
    title.setCharacterSize(42);
    title.setFillColor(Theme::ACCENT);
    title.setStyle(Text::Bold);
    title.setPosition(230,58);
    
    panel.setPosition(50,150);
    panel.setSize({1180,600});
    panel.setFillColor(Color::White);
    panel.setOutlineThickness(2);
    panel.setOutlineColor(Theme::BORDER);
    
    vector<string> settings = {
        "Âm thanh: Bật",
        "Hiển thị phiên âm: Bật",
        "Font size: 20px",
        "Theme: Light Mode",
        "Ngôn ngữ: Tiếng Việt"
    };
    
    float y = 200;
    for(const auto& s : settings) {
        Text label;
        label.setFont(f);
        label.setString(toUTF8(s));
        label.setCharacterSize(22);
        label.setFillColor(Theme::TEXT);
        label.setPosition(100, y);
        labels.push_back(label);
        y += 60;
    }
}

void Sett::event(const Event& e, RenderWindow& w) {
    if(e.type == Event::MouseButtonPressed && e.mouseButton.button == Mouse::Left) {
        auto p = w.mapPixelToCoords({e.mouseButton.x, e.mouseButton.y});
        if(bb.click(p)) { bb.press(); if(onBack) onBack(); }
    }
    if(e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
        if(onBack) onBack();
    }
}

void Sett::update(Vector2f m, float dt) {
    bb.update(m, dt);
}

void Sett::draw(RenderTarget& rt) {
    RectangleShape bg({1280,800}); 
    bg.setFillColor(Theme::BG); 
    rt.draw(bg);
    rt.draw(title);
    bb.draw(rt);
    rt.draw(panel);
    for(auto& label : labels) rt.draw(label);
}

// ============ MAIN UI ============
DictionaryUI::DictionaryUI() : scr(MENU) {}

bool DictionaryUI::loadFont(const vector<string>& paths) {
    for(const auto& p : paths) {
        if(f.loadFromFile(p)) {
            menu = make_unique<Menu>(f);
            dict = make_unique<Dict>(f);
            fav = make_unique<Fav>(f);
            hist = make_unique<Hist>(f);
            sett = make_unique<Sett>(f);
            
            menu->onClick = [this](int idx) {
                switch(idx) {
                    case 0: scr = DICT; dict->clearResult(); break;
                    case 1: break;
                    case 2: break;
                    case 3: scr = FAV; break;
                    case 4: scr = HIST; break;
                    case 5: scr = SETT; break;
                }
            };
            
            dict->onBack = [this]() { scr = MENU; };
            dict->onSearch = [this](const string& w) { if(onSearch) onSearch(w); };
            
            fav->onBack = [this]() { scr = MENU; };
            hist->onBack = [this]() { scr = MENU; };
            hist->onClear = [this]() { if(onClearHist) onClearHist(); };
            sett->onBack = [this]() { scr = MENU; };
            
            return true;
        }
    }
    return false;
}

void DictionaryUI::event(const Event& e, RenderWindow& w) {
    switch(scr) {
        case MENU: menu->event(e, w); break;
        case DICT: dict->event(e, w); break;
        case FAV: fav->event(e, w); break;
        case HIST: hist->event(e, w); break;
        case SETT: sett->event(e, w); break;
    }
}

void DictionaryUI::update(Vector2f m, float dt) {
    switch(scr) {
        case MENU: menu->update(m, dt); break;
        case DICT: dict->update(m, dt); break;
        case FAV: fav->update(m, dt); break;
        case HIST: hist->update(m, dt); break;
        case SETT: sett->update(m, dt); break;
    }
}

void DictionaryUI::draw(RenderTarget& rt) {
    switch(scr) {
        case MENU: menu->draw(rt); break;
        case DICT: dict->draw(rt); break;
        case FAV: fav->draw(rt); break;
        case HIST: hist->draw(rt); break;
        case SETT: sett->draw(rt); break;
        
    }
}

void DictionaryUI::showResult(const string& w, const string& p, const string& d, const string& e) {
    dict->showResult(w, p, d, e);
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