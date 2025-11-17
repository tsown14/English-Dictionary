#include "Dictionary.h"
#include <fstream>
#include <conio.h>
#include <algorithm>
#include <random>

int Dictionary::GetHeight(Word* node) {
    if(node == nullptr) return 0;
    return node->getHeight();
}

int Dictionary::GetBalance(Word* node) {
    if(node == nullptr) return 0;
    return GetHeight(node->getLeft()) - GetHeight(node->getRight()); 
}

void Dictionary::UpDateHeight(Word* node) {
    if(node != nullptr) {
        node->setHeight(1 + max(GetHeight(node->getLeft()), GetHeight(node->getRight())));
    }
}

Word* Dictionary::RotateRight(Word* x) {
    if(x == nullptr || x->getLeft() == nullptr) return x;
    Word* y = x->getLeft();
    Word* T2 = y->getRight();
    y->setRight(x);
    x->setLeft(T2);
    UpDateHeight(x);
    UpDateHeight(y);
    return y;
}

Word* Dictionary::RotateLeft(Word* x) {
    if(x == nullptr || x->getRight() == nullptr) return x;
    Word* y = x->getRight();
    Word* T2 = y->getLeft();
    y->setLeft(x);
    x->setRight(T2);
    UpDateHeight(x);
    UpDateHeight(y);
    return y;
}

Word* Dictionary::BalanceNode(Word* node) {
    if(node == nullptr) return node;
    int balance = GetBalance(node);
    if(balance > 1) {
        if(GetBalance(node->getLeft()) < 0) {
            node->setLeft(RotateLeft(node->getLeft()));
        }
        return RotateRight(node);
    }
    if(balance < -1) {
        if(GetBalance(node->getRight()) > 0) {
            node->setRight(RotateRight(node->getRight()));
        }
        return RotateLeft(node);
    }
    return node;
}

Word* Dictionary::ThemVaoAVL(Word* root, Word* p) {
    if(p == nullptr) return root;
    if(root == nullptr) {
        p->setLeft(nullptr);
        p->setRight(nullptr);
        p->setHeight(1);
        ++soluongTu;
        cout << "So luong tu trong tu dien: " << soluongTu << "\n";
        return p;
    }

    if(p->getTu() < root->getTu()) {
        root->setLeft(ThemVaoAVL(root->getLeft(), p));
    } 
	else if(p->getTu() > root->getTu()) {
        root->setRight(ThemVaoAVL(root->getRight(), p));
    } 
	else {
        delete p;
        return root;
    }

    UpDateHeight(root);
    return BalanceNode(root);
}

Word* Dictionary::TimKiemAVL(Word* root, const string& input) {
    if(root == nullptr || input == "") return nullptr;
    if(root->getTu() == input) return root;
    if(input < root->getTu()) return TimKiemAVL(root->getLeft(), input);
    return TimKiemAVL(root->getRight(), input);
}

int Dictionary::TapTuDien(const string& input) {
    if(input == "") return 0;
    char c = tolower(input[0]);
    if(c >= 'a' && c <= 'z') return c - 'a';
    return 0;
}

void Dictionary::DemSoTuAVL(Word* root, int& count) {
    if(root == nullptr) return;
    count++;
    DemSoTuAVL(root->getLeft(), count);
    DemSoTuAVL(root->getRight(), count);
}

Word* Dictionary::TimNhoNhat(Word* root) {
    if(root == nullptr) return nullptr;
    while(root->getLeft() != nullptr) root = root->getLeft();
    return root;
}

Word* Dictionary::XoaTuAVL(Word* root, const string& input) {
    if(root == nullptr) return nullptr;

    if(input < root->getTu()) {
        root->setLeft(XoaTuAVL(root->getLeft(), input));
    }
	else if(input > root->getTu()) {
        root->setRight(XoaTuAVL(root->getRight(), input));
    } 
	else {
        if(root->getLeft() == nullptr) {
            Word* temp = root->getRight();
            delete root;
            --soluongTu;
            cout << "So luong tu trong tu dien: " << soluongTu << "\n";
            return temp;
        } 
		else if(root->getRight() == nullptr) {
            Word* temp = root->getLeft();
            delete root;
            --soluongTu;
            cout << "So luong tu trong tu dien: " << soluongTu << "\n";
            return temp;
        }
		else {
            Word* minNode = TimNhoNhat(root->getRight());
            root->setTu(minNode->getTu());
            root->setLoai(minNode->getLoai());
            root->setPhienam(minNode->getPhienam());
            root->setNghia(minNode->getNghia());
            root->setVidu(minNode->getVidu());
            root->setRight(XoaTuAVL(root->getRight(), minNode->getTu()));
        }
    }
    if(root == nullptr) return root;
    UpDateHeight(root);
    return BalanceNode(root);
}

void Dictionary::CapNhatDanhSachTuAVL(Word* root, const string& input, int& pos, int& count, Word*& currentWord, vector<string>& listWords) {
    if(root == nullptr || count >= 10) return;
    CapNhatDanhSachTuAVL(root->getLeft(), input, pos, count, currentWord, listWords);
    if(count >= 10) return;

    int k = input.size();
    if(input == "" || (root->getTu()).substr(0, k) == input) {
        if(pos <= 0) {
            if(count == 0) currentWord = root;
            listWords.push_back(root->getTu());
            count++;
        }
        pos--;
    }
    CapNhatDanhSachTuAVL(root->getRight(), input, pos, count, currentWord, listWords);
}

void Dictionary::GiaiPhongAVL(Word* root) {
    if(root == nullptr) return;
    GiaiPhongAVL(root->getLeft());
    GiaiPhongAVL(root->getRight());
    delete root;
}

void Dictionary::cleanUp() {
    for(int i = 0; i < 26; i++) {
        GiaiPhongAVL(hashtable[i]);
        hashtable[i] = nullptr;
    }
}

bool Dictionary::docFile(const string& filename) {
    ifstream fi(filename);
    if(!fi) return false;
    string line;
    while(getline(fi, line)) {
        Word* p = new Word(line);
        int index = TapTuDien(p->getTu());
        hashtable[index] = ThemVaoAVL(hashtable[index], p);
    }
    fi.close();
    return true;
}

void Dictionary::GhiAVLVaoFile(ofstream& fo, Word* root) {
    if(root == nullptr) return;
    GhiAVLVaoFile(fo, root->getLeft());
    fo << root->getTu() << '-' << root->getLoai() << '-' << root->getPhienam() << '-' << root->getNghia() << '-' << root->getVidu() << endl;
    GhiAVLVaoFile(fo, root->getRight());
}

void Dictionary::ghiFile(const string& filename) {
    ofstream fo(filename);
    for(int i = 0; i < 26; i++) {
        GhiAVLVaoFile(fo, hashtable[i]);
    }
    fo.close();
}

Dictionary::Dictionary(const string& filename): soluongTu(0) {
    hashtable = new Word*[26](); // ngoặc tròn để gán mặc định nullptr
    if(docFile(filename) == false) {
        cout << "Loi: Khong the mo file!\n";
    }
    cout << "So luong tu trong tu dien: " << soluongTu << "\n";
}

Dictionary::~Dictionary() {
    ghiFile("C:/Users/sonph/OneDrive/Desktop/PBL2/data/test_vocabulary.txt");
    cleanUp();
    cout << "Da don dep tu dien!\n";
}

Word* Dictionary::TimKiem(const string& input) {
    if(input == "") return nullptr;
    // Chuyển đổi thành chữ thường
    string key = input;
    transform(key.begin(), key.end(), key.begin(), ::tolower);
    int index = TapTuDien(key);
    return TimKiemAVL(hashtable[index], key);
}

int Dictionary::DemSoTu() {
    int count = 0;
    for(int i = 0; i < 26; i++) {
        DemSoTuAVL(hashtable[i], count);
    }
    return count;
}

bool Dictionary::XoaTu(const string& tu) {
    if(TimKiem(tu) == nullptr) {
        return false;
    }
    int index = TapTuDien(tu);
    hashtable[index] = XoaTuAVL(hashtable[index], tu);
    return true;
}

bool Dictionary::SuaTu(const string& tu, const string& loai, const string& phienam, const string& nghia, const string& vidu) {
    Word* p =TimKiem(tu);
    if(loai != "") p->setLoai(loai);
    if(phienam != "") p->setPhienam(phienam);
    if(nghia != "") p->setNghia(nghia);
    if(vidu != "") p->setVidu(vidu);
    return true;
}

bool Dictionary::ThemTuMoi(string& tu, const string& loai, const string& phienam, const string& nghia, const string& vidu) {
    if(TimKiem(tu)) {
        return false;
    }

    Word* p = new Word;
    p->setTu(tu);
    if(loai != "") p->setLoai(loai);
    if(phienam != "") p->setPhienam(phienam);
    if(nghia != "") p->setNghia(nghia);
    if(vidu != "") p->setVidu(vidu);

    int index = TapTuDien(p->getTu());
    hashtable[index] = ThemVaoAVL(hashtable[index], p);
    return true;
}

vector<string> Dictionary::CapNhatDanhSachTu(const string& input, int pos, Word*& currentWord) {
    int count = 0;
    int tempPos = pos;
    vector<string> listWords;
    if(input == "") {
    	for(int i = 0; i < 26 && count < 10; i++) {
        	CapNhatDanhSachTuAVL(hashtable[i], input, tempPos, count, currentWord, listWords);
    	}
	}
	else {
		int index = TapTuDien(input);
		CapNhatDanhSachTuAVL(hashtable[index], input, tempPos, count, currentWord, listWords);
	}
    return listWords;
}

void Dictionary::HienThiTu(Word* p) {
    if(p == nullptr) return;

    cout << " Chi Tiết Từ\n";

    cout << p->getTu() << "\n";
    cout << p->getPhienam() << "\n";
    cout << "------------------------------------------------------------------\n";
    cout << p->getLoai() << endl;
    cout << p->getNghia() << endl;
    cout << p->getVidu() << endl;
}

int Dictionary::getSoLuongTu() const {
    return soluongTu;
}

int Dictionary::SinhSoNgauNhien() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, soluongTu);
    int soNgauNhien = dis(gen);
    return soNgauNhien;
}

void Dictionary::dequyChonTuNgauNhien(Word* root, int soNgauNhien, int& dem, string& tu) {
    if(root == nullptr || dem == soNgauNhien) return;
    dequyChonTuNgauNhien(root->getLeft(), soNgauNhien, dem, tu);
    if(dem == soNgauNhien) {
        tu = root->getTu();
        return;
    }
    else ++dem;
    dequyChonTuNgauNhien(root->getRight(), soNgauNhien, dem, tu);
}

string Dictionary::ChonTuNgauNhien() {
    string tuNgauNhien = "";
    int soNgauNhien = SinhSoNgauNhien();
    int dem = 1;
    for(int i = 0; i < 26; i++) {
        dequyChonTuNgauNhien(hashtable[i], soNgauNhien, dem, tuNgauNhien);
        if(dem == soNgauNhien) break;
    }
    return tuNgauNhien;
}