#include "Dictionary.h"
#include <fstream>
#include <conio.h>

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
    if(root == nullptr || input == "") return nullptr;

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
            return temp;
        } 
		else if(root->getRight() == nullptr) {
            Word* temp = root->getLeft();
            delete root;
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

Dictionary::Dictionary(const string& filename) {
    hashtable = new Word*[26](); // ngoặc tròn để gán mặc định nullptrptrptr
    if(docFile(filename) == false) {
        throw runtime_error("Lỗi không thể tải dữ liệu từ điển từ file: " + filename);
        // Trong hàm dựng của Application gọi:
        // try {
        //     Application app("Final_Vocabulary.txt"); 
        //     app.run();
        // } catch (const std::runtime_error& e) {
        //     cout << "KHỞI TẠO THẤT BẠI: " << e.what() << endl;
        //     cout << "Chương trình sẽ thoát." << endl;
        // }
    }
}

Dictionary::~Dictionary() {
    ghiFile("C:/Users/TUF/Desktop/PBL2/data/test_vocabulary.txt");
    cleanUp();
    cout << "Đã dọn dẹp từ điển!\n";
}

Word* Dictionary::TimKiem(const string& input) {
    if(input == "") return nullptr;
    int index = TapTuDien(input);
    return TimKiemAVL(hashtable[index], input);
}

int Dictionary::DemSoTu() {
    int count = 0;
    for(int i = 0; i < 16; i++) {
        DemSoTuAVL(hashtable[i], count);
    }
    return count;
}

void Dictionary::XoaTu(Word*& p) {
    if(p == nullptr) return;

    cout << "Xoá từ " << p->getTu() << "(y/n)?";
    char c = _getch();
    if (c == '0') return;
    if (c != 'y' && c != 'Y') return;

    int index = TapTuDien(p->getTu());
    hashtable[index] = XoaTuAVL(hashtable[index], p->getTu());

    p = nullptr;
    cout << "Đã xóa thành công !";
}

void Dictionary::SuaTu(Word* p) {
    if(p == nullptr) return;

    cout << "Sửa từ (" <<  p->getTu() << "):\n";

    string temp;
    cout << "Loại từ (" << p->getLoai() << "): ";
    getline(cin, temp);
    if(temp != "") p->setLoai(temp);

    cout << "Phiên âm (" << p->getPhienam() << "): ";
    getline(cin, temp);
    if(temp != "") p->setPhienam(temp);

    cout << "Nghĩa (" << p->getNghia() << "): ";
    getline(cin, temp);
    if(temp != "") p->setNghia(temp);

    cout << "Ví dụ (" << p->getVidu() << "): ";
    getline(cin, temp);
    if(temp != "") p->setVidu(temp);

    cout << "Đã thay đổi !\n";
}

void Dictionary::ThemTuMoi() {
    Word* p = new Word;
    if(p == nullptr) {
        printf("Lỗi cấp phát bộ nhớ!\n");
        return;
    }

    cout << "Thêm Từ Mới\n";

    string temp;
    cout << "Nhập từ: ";
    getline(cin, temp);
    if(temp == "") {
        delete p;
        return;
    }
    for(int i = 0; i < temp.size(); i++) temp[i] = tolower(temp[i]);
    for(int i = 0; i < temp.size(); i++) {
        if(!isalpha(temp[i])) {
            cout << "Từ chỉ được chứa chữ cái!\n";
            delete p;
            return;
        }
    }
    if(TimKiem(temp)) {
        cout << "Từ " << temp << " đã tồn tại !\n";
        delete p;
        return;
    }
    p->setTu(temp);

    getline(cin, temp);
    if(temp != "") p->setLoai(temp);

    getline(cin, temp);
    if(temp != "") p->setPhienam(temp);

    getline(cin, temp);
    if(temp != "") p->setNghia(temp);

    getline(cin, temp);
    if(temp != "") p->setVidu(temp);

    int index = TapTuDien(p->getTu());
    hashtable[index] = ThemVaoAVL(hashtable[index], p);
    cout << "Đã thêm từ " << p->getTu() << " thành công !\n";
    cout << "Số từ trong từ điển: " << DemSoTu() << endl;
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