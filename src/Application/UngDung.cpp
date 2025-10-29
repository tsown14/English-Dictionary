#include "Ungdung.h"
#include <fstream>
#include <conio.h>
#include <vector>
#include <sstream>

bool validateUsername(const string& username) {
    if(username.size() < 8) {
        cout << "Không đủ độ dài quy định.\n";
        return false;
    }
    for(char c : username) {
        if(!isalnum(c)) {
            cout << "Username chỉ được chứa chữ cái và chữ số.\n";
            return false;
        }
    }
    return true;
}

bool validatePassword(const string& password) {
    if(password == "" || password.size() < 8) {
        cout << "Lỗi: Không đủ độ dài quy định.\n";
        return false;
    }
    int c1 = 0, c2 = 0;
    for(char c : password) {
        if(isalpha(c)) c1 = 1;
        else if(isdigit(c)) c2 = 1;
        else {
            cout << "Lỗi: Password chỉ được chứa chữ cái và chữ số.\n";
            return false;
        }
    }
    if(c1 == 0 || c2 == 0) {
        cout << "Lỗi: Password phải chứa cả chữ cái và chữ số.\n";
        return false;
    }
    return true;
}

UngDung::UngDung(const string& DictFileName, const string& UsersFileName):tudien(DictFileName), currentUser(nullptr) {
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
    string username, password;
    cout << "Username: "; getline(cin, username);
    cout << "Password: "; getline(cin, password);
    auto it = users.find(username);
    if (it != users.end() && it->second->authenticate(password)) {
        currentUser = it->second;
        return true;
    }
    cout << "Đăng nhập thất bại. Vui lòng kiểm tra tên đăng nhập/mật khẩu.\n";
    return false;
}

bool UngDung::signup() {
    string username, password, fullname, email;
    cout << "CHÚ Ý: USERNAME cần phải chứa ít nhất 8 ký tự và chỉ được chứa chữ cái và chữ số!\n";
    do {
        cout << "Username: "; getline(cin, username);
    } while(!validateUsername(username));
    cout << "CHÚ Ý: PASSWORD cần phải chứa ít nhất 8 ký tự và chỉ được chứa chữ cái và chữ số!\n";
    do {
        cout << "Password: "; getline(cin, password);
    } while(!validatePassword(password));
    cout << "Fullname: "; getline(cin, fullname); 
    cout << "Email: "; getline(cin, email); 
    auto it = users.find(username);
    if(it != users.end()) {
        cout << "Đã tồn tại username.\n";
        return false;
    }
    User* u = new RegularUser(username, password, fullname, email);
    users[username] = u;
    currentUser = u;
    return true;
}

void UngDung::quanlyTraTu() {
    Word* currentWord = nullptr;
    int pos = 0;
    string input = "";

    while(1) {
        vector<string> listWords = tudien.CapNhatDanhSachTu(input, pos, currentWord);
        if(listWords.size() == 0) cout << "Không có trong từ điển.\n";
        else {
            for(string word : listWords) {
                cout << word;
                if(word == currentWord->getTu()) cout << "*";
                cout << "\n";
            }
        }
        cout << "Nhập từ cần tra: " << input << "\n";
        int keycode = _getch();
        switch(keycode) {
        case 8: // Backspace
            if (input.size() > 0) {
                input.pop_back();
                pos = 0;
            }
            break;
        case 13: // Enter
            if(currentWord != nullptr) {
                tudien.HienThiTu(currentWord);
            }
            return;
        case 224: // Phím mũi tên
            switch (_getch()) {
            case 72: if(pos > 0) pos--; break; // Mũi tên lên
            case 80: if(currentWord != nullptr) pos++; break; // Mũi tên xuống
            }
            break;
        default:
            if(isalpha(keycode)) {
                char c = tolower(keycode);
                input.push_back(c);
                pos = 0;
            }
            break;
        }
    }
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
        cout << "Số từ trong từ điển: " << tudien.DemSoTu() << endl;
    }
    else {
        cout << "Lỗi: Đã tồn tại tử trong từ điển.\n";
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
        cout << "Số từ trong từ điển: " << tudien.DemSoTu() << endl;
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
    char choice;
    do {
        cout << "\n===== TỪ ĐIỂN ANH - VIỆT =====\n";
        cout << "1. Tra từ\n";
        cout << "2. Lịch sử tìm kiếm\n";
        cout << "3. Thông tin cá nhân\n";
        cout << "4. Đổi mật khẩu\n";
        cout << "0. Đăng xuất\n";
        cout << "=============================\n";
        choice = _getch();
        switch (choice) {
            case '1':
                quanlyTraTu();
                break;
            case '2':
                currentUser->hienthiLichSu();
                break;
            case '3':
                currentUser->HienThiThongTin();
                break;
            case '4':
                quanlyDoiMatKhau();
                break;
            case '0':
                currentUser = nullptr;
                cout << "Đăng xuất.\n";
                return;
            default:
                cout << "Lựa chọn không hợp lệ.\n";
                break;
        }
    } while (1);
}

void UngDung::quanlyHanhDongAdmin() {
    char choice;
    do {
        cout << "\n===== TỪ ĐIỂN ANH - VIỆT =====\n";
        cout << "1. Tra từ\n";
        cout << "2. Thêm từ\n";
        cout << "3. Xóa từ\n";
        cout << "4. Sửa từ\n";
        cout << "5. Lịch sử tìm kiếm\n";
        cout << "6. Thông tin cá nhân\n";
        cout << "7. Đổi mật khẩu\n";
        cout << "0. Đăng xuất\n";
        cout << "=============================\n";
        choice = _getch();
        switch (choice) {
            case '1': // Tìm kiếm
                quanlyTraTu();
                break;
            case '2': // Thêm từ
                quanlyThemTuMoi();
                break;
            case '3': // Xóa từ
                quanlyXoaTu();
                break;
            case '4': // Sửa từ
                quanlySuaTu();
                break;
            case '5':
                currentUser->hienthiLichSu();
                break;
            case '6':
                currentUser->HienThiThongTin();
                break;
            case '7':
                quanlyDoiMatKhau();
                break;
            case '0':
                currentUser = nullptr;
                cout << "Đăng xuất.\n";
                return;
            default:
                cout << "Lựa chọn không hợp lệ.\n";
                break;
        }
    } while(1);
}

void UngDung::run() {
    char choice;
    int check = 1;
    while(check) {
        cout << "\n===== TU DIEN ANH - VIET =====\n";
        cout << "1. Đăng nhập\n";
        cout << "2. Đăng ký\n";
        cout << "0. Đóng chương trình\n";
        choice = _getch();
        switch (choice) {
            case '1':
                if(signin()) {
                    if(currentUser->isAdmin()) quanlyHanhDongAdmin();
                    else quanlyHanhDongUser();
                }
                break;
            case '2':
                if(signup()) {
                    if(currentUser->isAdmin()) quanlyHanhDongAdmin();
                    else quanlyHanhDongUser();
                }
                break;
            case '0':
                check = 0;
                cout << "Đóng chương trình.\n";
                break;
        }
    }
}