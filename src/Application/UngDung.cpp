#include "Ungdung.h"
#include <fstream>
#include <conio.h>
#include <vector>
#include <sstream>

bool validateUsername(const string& username) {
    if(username.size() < 8) {
        return false;
    }
    for(char c : username) {
        if(!isalnum(c)) {
            return false;
        }
    }
    return true;
}

bool validatePassword(const string& password) {
    if(password == "" || password.size() < 8) {
        return false;
    }
    int c1 = 0, c2 = 0;
    for(char c : password) {
        if(isalpha(c)) c1 = 1;
        else if(isdigit(c)) c2 = 1;
        else {
            return false;
        }
    }
    if(c1 == 0 || c2 == 0) {
        return false;
    }
    return true;
}

UngDung::UngDung(const string& DictFileName, const string& UsersFileName): tudien(DictFileName), currentUser(nullptr) {
    ui.loadFont({
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "arial.ttf"
    });
    if(!loadUsers(UsersFileName)) cout << "Khong the mo file du lieu users!\n";
    else cout << "Khoi tao thanh cong!\n";
}

UngDung::~UngDung() {
    ofstream fo("C:/Users/sonph/OneDrive/Desktop/PBL2/data/Users_Data.txt");
    for(auto [key, user_ptr] : users) {
        if(user_ptr->isAdmin()) fo << "Admin-";
        else fo << "User-";
        fo << user_ptr->getUsername() << '-' << user_ptr->getPassword() << '-' << user_ptr->getFullname() << '-' << user_ptr->getEmail() << '-';
        const auto& history = user_ptr->getLichSuTimKiem();
        auto it = history.begin();
        if(!history.empty()) {
            while(1) {
                fo << *it;
                if(++it == history.end()) {
                    break;
                }
                fo << ",";
            }
        } 
        fo << "-";
        const auto& favorites = user_ptr->getFavorites();
        auto fit = favorites.begin();
        if(!favorites.empty()) {
            while(1){
                fo << *fit;
                if(++fit == favorites.end()) break;
                fo << ",";
            }
        }
        fo << "\n";
        delete user_ptr;
    }
    fo.close();
}

bool UngDung::loadUsers(const string& UsersFileName) {
    ifstream fi(UsersFileName);
    if(!fi) return false;
    string line;
    while(getline(fi, line)) {
        vector<string> parts;
        string part;
        stringstream ss(line);
        while(getline(ss, part, '-')) parts.push_back(part);
        User* u = nullptr;
        string username = parts[1];
        string password = parts[2];
        string fullname = parts[3];
        string email = parts[4];
        if(parts[0] == "Admin") u = new Admin(username, password, fullname, email);
        else if(parts[0] == "User") u = new RegularUser(username, password, fullname, email);

        if(parts.size() >= 6 && !parts[5].empty()) {
            vector<string> words;
            string tu;
            stringstream ss1(parts[5]);
            while(getline(ss1, tu, ',')) words.push_back(tu);
            for(int i = words.size() - 1; i >= 0; i--) {
                u->themvaoLichSu(words[i]);
            }
        }

        if(parts.size() >= 7 && !parts[6].empty()){
            list<string> favs;
            string tu;
            stringstream ss2(parts[6]);
            while(getline(ss2, tu, ',')) {
                if(!tu.empty()) favs.push_back(tu);
            }
            u->setFavorites(favs);
        }

        users[u->getUsername()] = u;
    }
    fi.close();
    return true;
}

bool UngDung::signup(const string& username, const string& password,const string& fullname, const string &email){
    if(!validateUsername(username)){
        return false;
    }
    if(users.find(username) != users.end()){
        return false;
    }
    if(!validatePassword(password)){
        return false;
    }
    
    User* newUser = new RegularUser(username, password, fullname, email);
    users[username] = newUser;
    
    return true;
}

void UngDung::handleRegister(const string& u, const string& p,const string& fn, const string& em) {
    bool success = signup(u, p, fn, em);
    
    if(!success) {
        if(!validateUsername(u)) {
            ui.setRegisterMessage("Username phải ít nhất 8 ký tự và chỉ chứa chữ/số!", true);
        } 
        else if(users.find(u) != users.end()) {
            ui.setRegisterMessage("Tên đăng nhập đã tồn tại!", true);
        } 
        else if(!validatePassword(p)) {
            ui.setRegisterMessage("Mật khẩu phải ít nhất 8 ký tự, có cả chữ và số!", true);
        }
    } 
    else {
        ui.setRegisterMessage("Đăng ký thành công! Vui lòng đăng nhập.", false);
    }
}

bool UngDung::handleLogin(const string& u, const string& p) {
    auto it = users.find(u);
    if(it != users.end() && it->second->authenticate(p)) {
        currentUser = it->second;
        ui.setDictCurrentUser(it->second);
        ui.setLoginMessage("Đăng nhập thành công", false);
        ui.setAuthenticated(true);
        return true;
    } else {
        ui.setLoginMessage("Đăng nhập thất bại. Kiểm tra username và mật khẩu.", true);
        return false;
    }
}

bool UngDung::signin() {
    string pendingUser, pendingPass;
    bool submitted = false;
    bool registerRequested = false;
    string registerUser, registerPass, registerFullname, registerEmail;

    // Callback đăng nhập
    ui.onLogin = [&](const string& u, const string& p) {
        pendingUser = u;
        pendingPass = p;
        submitted = true;
    };
    
    // Callback đăng ký
    ui.onRegister = [&](const string& u, const string& p, const string& fn, const string& em) {
        registerUser = u;
        registerPass = p;
        registerFullname = fn;
        registerEmail = em;
        registerRequested = true;
    };

    if(!window.isOpen()) window.create(VideoMode(1280, 800), "Đăng nhập");
    window.setFramerateLimit(60);
    ui.setLoginMessage("", false);

    while(window.isOpen()) {
        Event e;
        while(window.pollEvent(e)) {
            if(e.type == Event::Closed) {
                window.close();
                return false;
            }
            ui.event(e, window);
        }

        float dt = 1.f / 60.f;
        Vector2i mp = Mouse::getPosition(window);
        ui.update(Vector2f((float)mp.x, (float)mp.y), dt);

        window.clear(Color(30,30,30));
        ui.draw(window);
        window.display();

        if(registerRequested) {
            handleRegister(registerUser, registerPass, registerFullname, registerEmail);
            registerRequested = false;
        }

        // Xử lý đăng nhập
        if(submitted) {
            if(handleLogin(pendingUser, pendingPass)) {
                window.close();
                ui.clearLoginInfo();
                return true;
            }
            else {
                ui.setLoginMessage("Đăng nhập thất bại. Kiểm tra username và mật khẩu.", true);
            }
            submitted = false;
        }
    }
    return false;
}

vector<string> UngDung::quanlyTraTu(int pos, const string& input) {
    Word* currentWord = nullptr;
    vector<string> listWords = tudien.CapNhatDanhSachTu(input, pos, currentWord);
    return listWords;
}

void UngDung::setupGameCallbacks() {
    ui.onGameSelected = [this](int gameIndex) {
    };
}

void UngDung::quanlyHanhDongUser() {
    if(!window.isOpen()) {
        window.create(VideoMode(1280, 800), "Từ Điển - Người dùng");
        window.setFramerateLimit(60);
    }

    ui.setAuthenticated(true);
    
    // callback gợi ý từ
    ui.onSuggest = [this](int pos, const string& input) {
        return this->quanlyTraTu(pos, input);
    };

    ui.setHist(currentUser->getLichSuTimKiem());

    // callback clear lịch sử
    ui.onClearHist = [this]() {
        currentUser->clearLichSu();
        ui.setHist(currentUser->getLichSuTimKiem());
    };

    vector<string> favList;
    for(const auto& w : currentUser->getFavorites()) favList.push_back(w);
    ui.setFavs(favList);

    // callback thêm từ yêu thích
    ui.setAddFavoriteCallback([this](const string& word) {
        if(currentUser->isFavorite(word)) {
            ui.showSuccessMessage("Từ này đã có trong yêu thích!");
        }
        else {
            currentUser->addFavorite(word);
            ui.showSuccessMessage("Đã thêm vào yêu thích!");

            vector<string> favList;
            for(const auto& w : currentUser->getFavorites()) favList.push_back(w);
            ui.setFavs(favList);
        }
    });
    
    setupGameCallbacks();
    
    ui.runUser(window, tudien, currentUser);
    currentUser = nullptr;
}

void UngDung::quanlyHanhDongAdmin() {
    if(!window.isOpen()) {
        window.create(VideoMode(1280, 800), "Từ Điển - Admin");
        window.setFramerateLimit(60);
    }

    ui.setAuthenticated(true);

    // callback gợi ý từ
    ui.onSuggest = [this](int pos, const string& input) {
        return this->quanlyTraTu(pos, input);
    };

    ui.setHist(currentUser->getLichSuTimKiem());

    // callback clear lịch sử
    ui.onClearHist = [this]() {
        currentUser->clearLichSu();
        ui.setHist(currentUser->getLichSuTimKiem());
    };

    vector<string> favList;
    for(const auto& w : currentUser->getFavorites()) favList.push_back(w);
    ui.setFavs(favList);

    // callback thêm từ yêu thích
    ui.setAddFavoriteCallback([this](const string& word) {
        if(currentUser->isFavorite(word)) {
            ui.showSuccessMessage("Từ này đã có trong yêu thích!");
        }
        else {
            currentUser->addFavorite(word);
            ui.showSuccessMessage("Đã thêm vào yêu thích!");

            vector<string> favList;
            for(const auto& w : currentUser->getFavorites()) favList.push_back(w);
            ui.setFavs(favList);
        }
    });

    setupGameCallbacks();
    
    ui.runAdmin(window, tudien, currentUser);
    currentUser = nullptr;
}

void UngDung::run() {
    while(1) {
        bool signin_success = signin();

        if(signin_success) {
            cout << "\n[TEST RESULT] Dang nhap thanh cong!\n";
            if(currentUser != nullptr) {
                if(currentUser->isAdmin()) {
                    cout << "Nguoi dung hien tai: " << currentUser->getUsername() << " (Admin)\n";
                    quanlyHanhDongAdmin();
                }
                else {
                    cout << "Nguoi dung hien tai: " << currentUser->getUsername() << " (User)\n";
                    quanlyHanhDongUser();
                }
            }
        } 
        else {
            cout << "\n[ERROR] Dang nhap KHONG thanh cong hoac da thoat.\n";
            break;
        }
        
        ui.setDictCurrentUser(nullptr);
        currentUser = nullptr;
        ui.setAuthenticated(false);

        if(ui.getShouldLogout() == false) break;
    }
    
    cout << "Ket thuc chuong trinh.\n";
}