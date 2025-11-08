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

UngDung::UngDung(const string& DictFileName, const string& UsersFileName):tudien(DictFileName), currentUser(nullptr) {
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
    ofstream fo("C:/Users/TUF/Desktop/PBL2/data/Users_Data.txt");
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
                    fo << "\n";
                    break;
                }
                fo << ",";
            }
        } 
        else fo << "\n";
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

        if(parts.size() == 6) {
            vector<string> words;
            string tu;
            stringstream ss1(parts[5]);
            while(getline(ss1, tu, ',')) words.push_back(tu);
            for(int i = words.size() - 1; i >= 0; i--) {
                u->themvaoLichSu(words[i]);
            }
        }

        users[u->getUsername()] = u;
    }
    fi.close();
    return true;
}

bool UngDung::signin() {
    ui.loadFont({
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "arial.ttf"
    });
    string pendingUser, pendingPass;
    bool submitted = false;

    ui.onLogin = [&](const string& u, const string& p) {
        pendingUser = u;
        pendingPass = p;
        submitted = true;
    };

    if(!window.isOpen()) window.create(VideoMode(1280, 800), "Đăng nhập");
    window.setFramerateLimit(60);

    // Xóa message cũ nếu có
    ui.setLoginMessage("", false);

    while (window.isOpen()) {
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

        if(submitted) {
            submitted = false;
            auto it = users.find(pendingUser);
            if(it != users.end() && it->second->authenticate(pendingPass)) {
                currentUser = it->second;
                ui.setLoginMessage("Đăng nhập thành công", false);
                ui.setAuthenticated(true);
                window.close();
                return true;
            } else {
                ui.setLoginMessage("Đăng nhập thất bại. Kiểm tra username và mật khẩu.", true);
            }
        }
    }
    return false;
}

// bool UngDung::signup() {
//     ui.loadFont({
//         "C:/Windows/Fonts/arial.ttf",
//         "C:/Windows/Fonts/segoeui.ttf",
//         "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
//         "/System/Library/Fonts/Supplemental/Arial.ttf",
//         "arial.ttf"
//     });
//     string msg = "";
//     RenderWindow regWin(VideoMode(700, 420), "Đăng ký", Style::Titlebar | Style::Close);
//     regWin.setFramerateLimit(60);

//     while (regWin.isOpen()) {
//         auto [code, username, password, fullname, email] = ui.signupUI(regWin, msg);
//         if (code == 0) { 
//             regWin.close(); 
//             return false; 
//         }
//         if (code == 2) { 
//             regWin.close(); 
//             return signin(); 
//         }
//         if (code == 1) {
//             if (!validateUsername(username)) {
//                 msg = "Username không hợp lệ: cần tối thiểu 8 ký tự, chỉ chứa chữ và số.";
//                 continue;
//             }
//             if (!validatePassword(password)) {
//                 msg = "Password không hợp lệ: cần tối thiểu 8 ký tự, chỉ chứa chữ và số.";
//                 continue;
//             }
//             if (users.find(username) != users.end()) {
//                 msg = "Username đã tồn tại. Vui lòng chọn tên khác.";
//                 continue;
//             }
//             User* u = new RegularUser(username, password, fullname, email);
//             users[username] = u;
//             currentUser = u;
//             regWin.close();
//             return true;
//         }
//     }
//     return false;
// }

vector<string> UngDung::quanlyTraTu(int pos, const string& input ) {
    Word* currentWord = nullptr;
    vector<string> listWords = tudien.CapNhatDanhSachTu(input, pos, currentWord);
    while(listWords.size() < 10) listWords.push_back("");
    return listWords;
}

void UngDung::quanlyThemTuMoi() {
    if (!currentUser->isAdmin()) {
        cout << "Lỗi quyền: Chỉ Admin mới có thể thêm từ.\n";
        return;
    }
    
    string tu, loai, phienam, nghia, vidu;
    cout << "THÊM TỪ MỚI\n";
    cout << "Nhập từ: "; getline(cin, tu);
    if(tu == "") {
        cout << "Lỗi: Từ rỗng.\n";
        return;
    }
    for(int i = 0; i < tu.size(); i++) tu[i] = tolower(tu[i]);
    for(int i = 0; i < tu.size(); i++) {
        if(!isalpha(tu[i])) {
            cout << "Lỗi: Từ chỉ được chứa chữ cái.\n";
            return;
        }
    }
    cout << "Nhập loại từ: "; getline(cin, loai);
    cout << "Nhập phiên âm: "; getline(cin, phienam);
    cout << "Nhập nghĩa: "; getline(cin, nghia);
    cout << "Nhập ví dụ: "; getline(cin, vidu);

    if(tudien.ThemTuMoi(tu, loai, phienam, nghia, vidu)) {
        cout << "Đã thêm từ '" + tu + "' thành công.\n";
        cout << "Số từ trong từ điển: " << tudien.getSoLuongTu() << "\n";
    }
    else {
        cout << "Lỗi: Đã tồn tại từ trong từ điển.\n";
    }
}

void UngDung::quanlyXoaTu() {
    if (!currentUser->isAdmin()) {
        cout << "Lỗi quyền: Chỉ Admin mới có thể thêm từ.\n";
        return;
    }

    cout << "XÓA TỪ\n";
    string tu;
    cout << "Nhập từ cần xóa: "; getline(cin, tu);
    if(tu == "") {
        cout << "Từ rỗng.\n";
        return;
    }
    cout << "Xoá từ " << tu << "(y/n)?";
    char c = _getch();
    if (c != 'y' && c != 'Y') return;
    if(tudien.XoaTu(tu)) {
        cout << "Đã xóa thành công !";
        cout << "Số từ trong từ điển: " << tudien.getSoLuongTu() << "\n";
    }
    else {
        cout << "Lỗi: Không tồn tại từ trong từ điển.\n";
    }
}

void UngDung::quanlySuaTu() {
    if (!currentUser->isAdmin()) {
        cout << "Lỗi quyền: Chỉ Admin mới có thể thêm từ.\n";
        return;
    }

    cout << "SỬA TỪ\n";
    string tu, loai, phienam, nghia, vidu;
    cout << "Nhập từ cần sửa: "; getline(cin, tu);
    if(tu == "") {
        cout << "Lỗi: Từ rỗng.\n";
        return;
    }
    Word* p = tudien.TimKiem(tu);
    if(p == nullptr) {
        cout << "Lỗi: Không tồn tại từ trong tử điển.\n";
        return;
    }
    cout << "Loại từ (" << p->getLoai() << "): ";
    getline(cin, loai);
    cout << "Phiên âm (" << p->getPhienam() << "): ";
    getline(cin, phienam);
    cout << "Nghĩa (" << p->getNghia() << "): ";
    getline(cin, nghia);
    cout << "Ví dụ (" << p->getVidu() << "): ";
    getline(cin, vidu);
    if(tudien.SuaTu(tu, loai, phienam, nghia, vidu)) {
        cout << "Đã sửa thành công.\n";
    }
}

bool validateNewPassword(const string& newPassword, const string& confirmPassword) {
    if(newPassword == confirmPassword) return true;
    cout << "Lỗi: Mật khẩu mới không chính xác.\n";
    return false;
}

void UngDung::quanlyDoiMatKhau() {
    cout << "ĐỔI MẬT KHẨU\n";
    string oldPassword, newPassword, confirmPassword;
    cout << "Nhập mật khẩu cũ: "; getline(cin, oldPassword);
    do {
        cout << "Nhập mật khẩu mới: "; getline(cin, newPassword);
    } while(!validatePassword(newPassword));
    
    do {
        cout << "Xác nhận mật khẩu mới: "; getline(cin, confirmPassword);
    } while(!validateNewPassword(newPassword, confirmPassword));
    
    if(currentUser->changePassword(oldPassword, newPassword)) {
        cout << "Đổi mật khẩu thành công.\n";
    }
    else cout << "Lỗi: Mật khẩu cũ không chính xác.\n";
}

void UngDung::quanlyHanhDongUser() {
    if(!window.isOpen()) window.create(VideoMode(1280, 800), "Từ Điển - Người dùng");
    ui.loadFont({
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "arial.ttf"
    });

    ui.setAuthenticated(true);
    ui.onSuggest = [this](int pos, const string& input) {
        return this->quanlyTraTu(pos, input);
    };
    ui.setHist(currentUser->getLichSuTimKiem());
    ui.runUser(window, tudien, currentUser);
    currentUser = nullptr;
}

void UngDung::quanlyHanhDongAdmin() {
    if (!window.isOpen()) window.create(VideoMode(1280, 800), "Từ Điển - Admin");
    ui.loadFont({
        "C:/Windows/Fonts/arial.ttf",
        "C:/Windows/Fonts/segoeui.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/System/Library/Fonts/Supplemental/Arial.ttf",
        "arial.ttf"
    });

    ui.setAuthenticated(true);
    ui.onSuggest = [this](int pos, const string& input) {
        return this->quanlyTraTu(pos, input);
    };
    ui.setHist(currentUser->getLichSuTimKiem());

    // Đăng ký callback admin — UI sẽ gọi khi F1..F4 nhấn
    ui.onAdminAdd = [this]() {
        if(window.isOpen()) window.close();
        quanlyThemTuMoi();
        // sau khi thao tác console xong, window sẽ được tái tạo khi quay lại
    };
    ui.onAdminDelete = [this]() {
        if(window.isOpen()) window.close();
        quanlyXoaTu();
    };
    ui.onAdminEdit = [this]() {
        if(window.isOpen()) window.close();
        quanlySuaTu();
    };
    ui.onAdminChangePassword = [this]() {
        if(window.isOpen()) window.close();
        quanlyDoiMatKhau();
    };

    ui.runAdmin(window, tudien, currentUser);

    currentUser = nullptr;
}

void UngDung::run() {
    bool signin_success = signin();

    if (signin_success) {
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
        cout << "\n[TEST RESULT] Dang nhap KHONG thanh cong hoac da thoat.\n";
    }
    
    cout << "Ket thuc chuong trinh test signin.\n";
    currentUser = nullptr;
}