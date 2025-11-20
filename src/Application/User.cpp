#include "User.h"
#include <vector>
#include <sstream>

User::User(const string& username, const string& password, const string& fullname, const string& email):username(username), password(password), fullname(fullname), email(email) {

}

User::User(const string& line) {
    username = "Unknown";
    password = "Unknown";
    fullname = "Unknown";
    email = "Unknown";

    vector<string> parts;
    string part;
    stringstream ss(line);
    while(getline(ss, part, '-')) parts.push_back(part);

    if(parts.size() == 4) {
        if(parts[0] != "") username = parts[0];
        if(parts[1] != "") password = parts[1];
        if(parts[2] != "") fullname = parts[2];
        if(parts[3] != "") email = parts[3];
    }
}

User::~User() {

}

string User::getUsername() {
    return username;
}

string User::getPassword() {
    return password;
}

string User::getFullname() {
    return fullname;
}

string User::getEmail() {
    return email;
}

const list<string>& User::getLichSuTimKiem() {
    return lichsuTimKiem;
}

void User::setUsername(const string& username) {
    this->username = username;
}

void User::setFullname(const string& fullname) {
    this->fullname = fullname;
}

void User::setEmail(const string& email) {
    this->email = email;
}

void User::setPassword(const string& password) {
    this->password = password;
}

bool User::isAdmin() {
    return false;
}

bool User::authenticate(const string& password) {
    return this->password == password;
}

void User::HienThiThongTin() {

}

void User::themvaoLichSu(const string& tu) {
    lichsuTimKiem.remove(tu);
    if(lichsuTimKiem.size() == 10) lichsuTimKiem.pop_back();
    lichsuTimKiem.push_front(tu);
}

void User::hienthiLichSu() {
    cout << "LỊCH SỬ TÌM KIẾM\n";
    if(lichsuTimKiem.size() == 0) {
        cout << "Lịch sử tìm kiếm trống.\n";
        return;
    }
    int i = 1;
    for(string tu : lichsuTimKiem) {
        cout << i++ << ". " << tu << "\n";
    }
}

void User::clearLichSu() {
    lichsuTimKiem.clear();
}

void User::addFavorite(const string& word) {
    for(const auto& w : favoriteWords){
        if(w == word) return; 
    }
    favoriteWords.push_back(word);
}

void User::removeFavorite(const string& word){
    favoriteWords.remove(word);
}

const list<string>& User::getFavorites() const{
    return favoriteWords;
}

void User::setFavorites(const list<string>& favs){
    favoriteWords = favs;
}

bool User::isFavorite(const string& word) const {
    for(const auto& w : favoriteWords) {
        if(w == word) return true;
    }
    return false;
}

RegularUser::RegularUser(const string& username, const string& password, const string& fullname, const string& email):User(username, password, fullname, email) {

}

RegularUser::~RegularUser() {

}

bool RegularUser::isAdmin() {
    return false;
}

void RegularUser::HienThiThongTin() {
    cout << "THÔNG TIN CÁ NHÂN\n";
    cout << "User:\n";
    cout << "Username: " << username << "\n";
    cout << "Fullname: " << fullname << "\n";
    cout << "Email: " << email << "\n";    
}

Admin::Admin(const string& username, const string& password, const string& fullname, const string& email):User(username, password, fullname, email) {

}

Admin::~Admin() {

}

bool Admin::isAdmin() {
    return true;
}

void Admin::HienThiThongTin() {
    cout << "THÔNG TIN CÁ NHÂN\n";
    cout << "Admin:\n";
    cout << "Username: " << username << "\n";
    cout << "Fullname: " << fullname << "\n";
    cout << "Email: " << email << "\n";    
}