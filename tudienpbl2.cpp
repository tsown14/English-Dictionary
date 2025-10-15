#include <iostream>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#include <conio.h>
#include <cctype>
#include <iomanip>
#include <ctime>
#include <wchar.h>


#define CR_KTK 40
#define HIEN_THI_TOI_DA 10
#define MAX_LICH_SU 18
#define MAX_CHUOI 200
#define MAX_DOAN_SAI 3
#define MAX_LENGTH 20
#define TRUE 1
#define FALSE 0
#define MAX_INPUT_LEN 50

using namespace std;

class Word;
class NodeWord;
class HashTable;
class NodeLichSu;
class LengthNode;
class Giao_dien;
class Tu_dien;
class Xu_ly_tu_Dien;


// Các biến toàn cục
const char* TEN_UNG_DUNG = "Chương Trình Học Tiếng Anh";
NodeLichSu* LichSuHead = nullptr;
int SoLuongLichSu = 0;
int diemSo = 0;
LengthNode* lengthLists[MAX_LENGTH + 1] = { nullptr };

class NodeViDu {
public:
    char info[MAX_CHUOI];
    NodeViDu* next;

    NodeViDu(const char* vidu = nullptr) : next(nullptr) {
        if (vidu) strncpy_s(info, MAX_CHUOI, vidu, _TRUNCATE);
        else info[0] = '\0';
    }

    ~NodeViDu() {}
};

// Class for a word
class Word {
public:
    char tu[MAX_CHUOI];
    char loai[MAX_CHUOI];
    char phienam[MAX_CHUOI];
    char nghia[MAX_CHUOI];
    NodeViDu* first;

    Word() : first(nullptr) {
        tu[0] = loai[0] = phienam[0] = nghia[0] = '\0';
    }

    ~Word() {
        NodeViDu* vd = first;
        while (vd) {
            NodeViDu* temp = vd;
            vd = vd->next;
            delete temp;
        }
        first = nullptr;
    }

    void AddExample(const char* vidu) {
        if (!vidu || vidu[0] == '\0') return;
        NodeViDu* newNode = new NodeViDu(vidu);
        if (!newNode) return;
        newNode->next = first;
        first = newNode;
    }
};

class NodeWord {
public:
    Word info;
    NodeWord* left;
    NodeWord* right;
    int height;

    NodeWord() : left(nullptr), right(nullptr), height(1) {}

    ~NodeWord() {}
};

class HashTable {
private:
    NodeWord* roots[26];

public:
    HashTable() {
        for (int i = 0; i < 26; ++i) roots[i] = nullptr;
    }

    ~HashTable() {
        for (int i = 0; i < 26; ++i) {
            FreeAVL(roots[i]);
            roots[i] = nullptr;
        }
    }

    NodeWord* GetRoot(int index) const { return roots[index]; }
    void SetRoot(int index, NodeWord* root) { roots[index] = root; }

    void FreeAVL(NodeWord* root) {
        if (!root) return;
        FreeAVL(root->left);
        FreeAVL(root->right);
        delete root;
    }
};


class NodeLichSu {
public:
    char tu[MAX_CHUOI];
    NodeLichSu* next;

    NodeLichSu(const char* word = nullptr) : next(nullptr) {
        if (word) strncpy_s(tu, MAX_CHUOI, word, _TRUNCATE);
        else tu[0] = '\0';
    }

    ~NodeLichSu() {}
};

class LengthNode {
public:
    NodeWord* word;
    LengthNode* next;

    LengthNode(NodeWord* w = nullptr) : word(w), next(nullptr) {}

    ~LengthNode() {}
};

// Các hàm xử lý giao diện
void setUTF8Console();
void gotoxy(short x, short y);
void setColor(short textColor, short bgColor);
void setCursorVisibility(int visible);
void clearScreen();
void getConsoleSize(int* width, int* height);
void veKhung(int x, int y, int width, int height, short color, int offsetX, int offsetY);
void VeGiaoDienChinh(HashTable* tudien, char* input, int pos, int dieukien);
void VeGiaoDienChiTietTu(NodeWord* p, HashTable* tudien);  // Added tudien for speech

// Các hàm xử lý file
NodeWord* ChuyenDoi(const char* dong);
int DocFile(HashTable* tudien);
void GhiAVLVaoFile(FILE* fo, NodeWord* root);
void GhiFile(HashTable* tudien);

// Các hàm xử lý cây AVL và từ điển
int GetHeight(NodeWord* node);
int GetBalance(NodeWord* node);
NodeWord* RotateRight(NodeWord* y);
NodeWord* RotateLeft(NodeWord* x);
NodeWord* BalanceNode(NodeWord* node);
NodeWord* ChenVaoAVL(NodeWord* root, NodeWord* p);
NodeWord* TimKiemAVL(NodeWord* root, const char* input);
NodeWord* TimKiem(HashTable* tudien, const char* input);
NodeWord* CapNhatDanhSachTu(HashTable* tudien, char* input, int pos, int offsetX, int offsetY);
void CapNhatDanhSachTuAVL(NodeWord* root, const char* input, int* pos, int* count, NodeWord** tuHienTai, int offsetX, int offsetY);
void ChenVaoLengthList(NodeWord* word);
void ThemVaoLichSu(const char* tu);
int TapTuDien(const char* p);
void DemSoTuAVL(NodeWord* root, int* count);
int DemSoTu(HashTable* tudien);
void DemSoTuHienThiAVL(NodeWord* root, const char* input, int* count);
int DemSoTuHienThi(HashTable* tudien, const char* input);
NodeWord* TimNhoNhat(NodeWord* root);
NodeWord* XoaTuAVL(NodeWord* root, const char* tu);
void XoaTu(HashTable* tudien, NodeWord** p);
void SuaTu(NodeWord* p);
void ThemTuMoi(HashTable* tudien);
void XemLichSuTraCuu();
void XuLyTuDien(HashTable* tudien);
void CleanUp(HashTable* tudien);

// Các hàm xử lý trò chơi
NodeWord* ChonTuNgauNhien(HashTable* tudien, int doKho);
void TaoTuDoChu(const char* tu, char* tuDoChu);
void ChoiTroChoiDoChu(HashTable* tudien, int* diemSo);
int GoiYKyTu(const char* tuGoc, char* tuDoChu, int len);

// Hàm phụ trợ
void catChuoiNhap(char* str, int maxLen);
int nhapChuoi(const char* prompt, char* dest, int maxLen, int offsetX, int offsetY, int y);

void PlayWordSound(const char* word) {
    std::string command = "powershell -Command \""
        "Add-Type -AssemblyName System.Speech; "
        "$speak = New-Object System.Speech.Synthesis.SpeechSynthesizer; "
        "$speak.Speak('" + std::string(word) + "');\"";

    system(command.c_str());
}


int main() {
    setUTF8Console();
    srand(static_cast<unsigned int>(time(nullptr)));

    HashTable* tudien = new HashTable();
    if (!tudien) {
        cout << "Lỗi cấp phát bộ nhớ!\n";
        return 1;
    }
    setCursorVisibility(0);

    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    if (consoleWidth < 70 || consoleHeight < HIEN_THI_TOI_DA + 15) {
        cout << "Kích thước console quá nhỏ! Cần ít nhất 70x" << (HIEN_THI_TOI_DA + 15) << " ký tự.\n";
        delete tudien;
        return 1;
    }

    if (DocFile(tudien) == TRUE) {
        XuLyTuDien(tudien);
        GhiFile(tudien);
        CleanUp(tudien);
    } else {
        cout << "Không thể mở file 'Final_Vocabulary.txt'! Vui lòng kiểm tra lại.\n";
        Sleep(2000);
    }

    delete tudien;
    setCursorVisibility(1);
    return 0;
}
// Hàm phụ trợ
void catChuoiNhap(char* str, int maxLen) {
    if (strlen(str) > static_cast<size_t>(maxLen)) str[maxLen] = '\0';
}

int nhapChuoi(const char* prompt, char* dest, int maxLen, int offsetX, int offsetY, int y) {
    gotoxy(5 + offsetX, y + offsetY); cout << prompt;
    setCursorVisibility(1);
    cin.getline(dest, maxLen);
    setCursorVisibility(0);
    if (strcmp(dest, "0") == 0) return 0;
    catChuoiNhap(dest, maxLen - 1);
    return 1;
}

void gotoxy(short x, short y) {
    HANDLE hConsoleOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = { x, y };
    SetConsoleCursorPosition(hConsoleOutput, pos);
}

void setColor(short textColor, short bgColor) {
    HANDLE hConsoleColor = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsoleColor, (bgColor << 4) | textColor);
}

void setCursorVisibility(int visible) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = visible;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

void clearScreen() {
    system("cls");
    setCursorVisibility(0);
}

void getConsoleSize(int* width, int* height) {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    *width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    *height = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
}

void setUTF8Console() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

void veKhung(int x, int y, int width, int height, short color, int offsetX, int offsetY) {
    x += offsetX;
    y += offsetY;
    setColor(color, 0);

    gotoxy(x, y);
    cout << "╔";
    for (int i = 0; i < width - 2; i++) cout << "═";
    cout << "╗";

    for (int i = 1; i < height - 1; i++) {
        gotoxy(x, y + i);
        cout << "║";
        gotoxy(x + width - 1, y + i);
        cout << "║";
    }

    gotoxy(x, y + height - 1);
    cout << "╚";
    for (int i = 0; i < width - 2; i++) cout << "═";
    cout << "╝";
}

void ThemVaoLichSu(const char* tu) {
    if (!tu || tu[0] == '\0') return;

    NodeLichSu* current = LichSuHead;
    NodeLichSu* prev = nullptr;
    while (current) {
        if (strcmp(current->tu, tu) == 0) {
            if (prev) {
                prev->next = current->next;
                current->next = LichSuHead;
                LichSuHead = current;
                if (SoLuongLichSu < MAX_LICH_SU) SoLuongLichSu++;
            }
            return;
        }
        prev = current;
        current = current->next;
    }

    NodeLichSu* newNode = new NodeLichSu(tu);
    if (!newNode) return;

    if (SoLuongLichSu == MAX_LICH_SU) {
        NodeLichSu* last = LichSuHead;
        NodeLichSu* secondLast = nullptr;
        while (last->next) {
            secondLast = last;
            last = last->next;
        }
        if (secondLast) secondLast->next = nullptr;
        delete last;
        SoLuongLichSu--;
    }

    newNode->next = LichSuHead;
    LichSuHead = newNode;
    SoLuongLichSu++;
}

int TapTuDien(const char* p) {
    if (!p || p[0] == '\0') return 0;
    char c = tolower(p[0]);
    return (c >= 'a' && c <= 'z') ? (c - 'a') : 0;
}

// Các hàm hỗ trợ cây AVL
int GetHeight(NodeWord* node) {
    return node ? node->height : 0;
}

int GetBalance(NodeWord* node) {
    return node ? GetHeight(node->left) - GetHeight(node->right) : 0;
}

int max(int a, int b) {
    return a > b ? a : b;
}

void updateHeight(NodeWord* node) {
    if (node) node->height = 1 + max(GetHeight(node->left), GetHeight(node->right));
}

NodeWord* RotateRight(NodeWord* x) {
    if (!x || !x->left) return x;
    NodeWord* y = x->left;
    NodeWord* T2 = y->right;
    y->right = x;
    x->left = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

NodeWord* RotateLeft(NodeWord* x) {
    if (!x || !x->right) return x;
    NodeWord* y = x->right;
    NodeWord* T2 = y->left;
    y->left = x;
    x->right = T2;
    updateHeight(x);
    updateHeight(y);
    return y;
}

NodeWord* BalanceNode(NodeWord* node) {
    if (!node) return node;
    int balance = GetBalance(node);
    if (balance > 1) {
        if (GetBalance(node->left) < 0) {
            node->left = RotateLeft(node->left);
        }
        return RotateRight(node);
    }
    if (balance < -1) {
        if (GetBalance(node->right) > 0) {
            node->right = RotateRight(node->right);
        }
        return RotateLeft(node);
    }
    return node;
}

NodeWord* ChenVaoAVL(NodeWord* root, NodeWord* p) {
    if (!p) return root;
    if (!root) {
        p->left = p->right = nullptr;
        p->height = 1;
        return p;
    }

    int cmp = strcmp(p->info.tu, root->info.tu);
    if (cmp < 0) {
        root->left = ChenVaoAVL(root->left, p);
    } else if (cmp > 0) {
        root->right = ChenVaoAVL(root->right, p);
    } else {
        delete p;
        return root;
    }

    updateHeight(root);
    return BalanceNode(root);
}

void ChenVaoLengthList(NodeWord* word) {
    if (!word) return;
    int len = strlen(word->info.tu);
    if (len > MAX_LENGTH) len = MAX_LENGTH;
    LengthNode* newNode = new LengthNode(word);
    if (!newNode) return;
    newNode->next = lengthLists[len];
    lengthLists[len] = newNode;
}

NodeWord* ChuyenDoi(const char* dong) {
    if (!dong || dong[0] == '\0') return nullptr;

    int dashCount = 0;
    for (size_t i = 0; dong[i]; ++i) if (dong[i] == '-') ++dashCount;
    if (dashCount != 3) return nullptr;

    NodeWord* p = new NodeWord();
    if (!p) {
        cout << "Lỗi cấp phát bộ nhớ!\n";
        return nullptr;
    }

    char tu[MAX_CHUOI] = "", loai[MAX_CHUOI] = "", phienam[MAX_CHUOI] = "", nghia[MAX_CHUOI] = "";
    size_t i = 0, pos = 0;

    while (dong[i] && dong[i] != '-') tu[pos++] = tolower(dong[i++]);
    tu[pos] = '\0';
    if (i >= strlen(dong) || tu[0] == '\0') {
        delete p;
        return nullptr;
    }
    strncpy_s(p->info.tu, MAX_CHUOI, tu, _TRUNCATE);
    ++i;
    pos = 0;

    while (dong[i] && dong[i] != '-') loai[pos++] = dong[i++];
    loai[pos] = '\0';
    if (i >= strlen(dong)) {
        delete p;
        return nullptr;
    }
    strncpy_s(p->info.loai, MAX_CHUOI, loai, _TRUNCATE);
    ++i;
    pos = 0;

    while (dong[i] && dong[i] != '-') phienam[pos++] = dong[i++];
    phienam[pos] = '\0';
    if (i >= strlen(dong)) {
        delete p;
        return nullptr;
    }
    strncpy_s(p->info.phienam, MAX_CHUOI, phienam, _TRUNCATE);
    ++i;
    pos = 0;

    while (dong[i]) nghia[pos++] = dong[i++];
    nghia[pos] = '\0';
    strncpy_s(p->info.nghia, MAX_CHUOI, nghia, _TRUNCATE);

    return p;
}

int DocFile(HashTable* tudien) {
    FILE* fi;
    if (fopen_s(&fi, "Final_Vocabulary.txt", "r") != 0) {
        cout << "Không thể mở file 'Final_Vocabulary.txt' để đọc!\n";
        return FALSE;
    }

    char dong[MAX_CHUOI];
    while (fgets(dong, MAX_CHUOI, fi)) {
        dong[strcspn(dong, "\n")] = '\0';
        if (dong[0] == '\0') continue;

        NodeWord* p = ChuyenDoi(dong);
        if (!p) continue;

        int viduCount = 0;
        while (viduCount < 2 && fgets(dong, MAX_CHUOI, fi)) {
            dong[strcspn(dong, "\n")] = '\0';
            if (dong[0] != '\0') {
                p->info.AddExample(dong);
                ++viduCount;
            }
        }

        int index = TapTuDien(p->info.tu);
        tudien->SetRoot(index, ChenVaoAVL(tudien->GetRoot(index), p));
        ChenVaoLengthList(p);
    }
    fclose(fi);
    return TRUE;
}

void GhiAVLVaoFile(FILE* fo, NodeWord* root) {
    if (!root) return;
    GhiAVLVaoFile(fo, root->left);
    fprintf(fo, "%s-%s-%s-%s\n", root->info.tu, root->info.loai, root->info.phienam, root->info.nghia);
    NodeViDu* vd = root->info.first;
    while (vd) {
        fprintf(fo, "%s\n", vd->info);
        vd = vd->next;
    }
    GhiAVLVaoFile(fo, root->right);
}

void GhiFile(HashTable* tudien) {
    FILE* fo;
    if (fopen_s(&fo, "Final_Vocabulary.txt", "w") != 0) {
        cout << "Không thể mở file 'Final_Vocabulary.txt' để ghi!\n";
        Sleep(1000);
        return;
    }
    for (int i = 0; i < 26; ++i) {
        GhiAVLVaoFile(fo, tudien->GetRoot(i));
    }
    fclose(fo);
    cout << "Đã lưu từ điển vào Final_Vocabulary.txt\n";
}

NodeWord* TimKiemAVL(NodeWord* root, const char* input) {
    if (!root || !input || input[0] == '\0') return nullptr;
    int cmp = strcmp(input, root->info.tu);
    if (cmp == 0) return root;
    if (cmp < 0) return TimKiemAVL(root->left, input);
    return TimKiemAVL(root->right, input);
}

NodeWord* TimKiem(HashTable* tudien, const char* input) {
    if (!tudien || !input) return nullptr;
    int index = TapTuDien(input);
    return TimKiemAVL(tudien->GetRoot(index), input);
}

void CapNhatDanhSachTuAVL(NodeWord* root, const char* input, int* pos, int* count, NodeWord** tuHienTai, int offsetX, int offsetY) {
    if (!root || *count >= HIEN_THI_TOI_DA) return;
    CapNhatDanhSachTuAVL(root->left, input, pos, count, tuHienTai, offsetX, offsetY);
    if (*count >= HIEN_THI_TOI_DA) return;

    if (input[0] == '\0' || strncmp(root->info.tu, input, strlen(input)) == 0) {
        if (*pos <= 0) {
            if (*count == 0) {
                *tuHienTai = root;
                setColor(12, 7);
            } else {
                setColor(15, 0);
            }
            gotoxy(4 + offsetX, 9 + offsetY + *count);
            cout << left << setw(50) << root->info.tu << endl;
            (*count)++;
        }
        (*pos)--;
    }
    CapNhatDanhSachTuAVL(root->right, input, pos, count, tuHienTai, offsetX, offsetY);
}

NodeWord* CapNhatDanhSachTu(HashTable* tudien, char* input, int pos, int offsetX, int offsetY) {
    if (!tudien) return nullptr;
    gotoxy(4 + offsetX, 9 + offsetY);
    int count = 0;
    NodeWord* tuHienTai = nullptr;
    int tempPos = pos;

    for (int i = 0; i < 26 && count < HIEN_THI_TOI_DA; ++i) {
        CapNhatDanhSachTuAVL(tudien->GetRoot(i), input, &tempPos, &count, &tuHienTai, offsetX, offsetY);
    }

    if (count == 0 && input[0] != '\0') {
        gotoxy(4 + offsetX, 9 + offsetY);
        setColor(12, 0);
        cout << left << setw(60) << "Không tìm thấy từ!" << endl;
        setColor(15, 0);
        count++;
    }
    while (count < HIEN_THI_TOI_DA) {
        gotoxy(4 + offsetX, 9 + offsetY + count);
        setColor(15, 0);
        cout << left << setw(50) << "" << endl;
        count++;
    }

    setColor(15, 0);
    setCursorVisibility(0);
    return tuHienTai;
}

void VeGiaoDienChinh(HashTable* tudien, char* input, int pos, int dieukien) {
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);

    int offsetX = (consoleWidth - 70) / 2;
    int offsetY = (consoleHeight - (HIEN_THI_TOI_DA + 15)) / 2;

    if (dieukien == 1) {
        clearScreen();
        veKhung(0, 0, 70, 3, 11, offsetX, offsetY);
        gotoxy(20 + offsetX, 1 + offsetY); setColor(15, 11); cout << " " << TEN_UNG_DUNG << " "; setColor(15, 0);

        veKhung(2, 4, 66, 3, 10, offsetX, offsetY);
        veKhung(2, 8, 66, HIEN_THI_TOI_DA + 2, 14, offsetX, offsetY);

        veKhung(0, 20, 70, 3, 13, offsetX, offsetY);
        gotoxy(1 + offsetX, 21 + offsetY); cout << "Esc: Thoát | Tab: Thêm Từ | Enter: Xem Từ | 4: Trò Chơi | 5: Lịch Sử";
    }

    gotoxy(4 + offsetX, 5 + offsetY); setColor(15, 0); cout << "Search: " << left << setw(50) << input;
    CapNhatDanhSachTu(tudien, input, pos, offsetX, offsetY);
    setCursorVisibility(0);
}

void VeGiaoDienChiTietTu(NodeWord* p, HashTable* tudien) {
    if (!p) return;
    clearScreen();
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 70) / 2;
    int offsetY = (consoleHeight - 20) / 2;

    veKhung(0, 0, 70, 20, 14, offsetX, offsetY);
    gotoxy(27 + offsetX, 1 + offsetY); setColor(14, 0); cout << " Chi Tiết Từ "; setColor(15, 0);
    gotoxy(3.5 + offsetX, 2 + offsetY); cout << "0: Quay Lại | Tab: Sửa Từ | Backspace: Xóa Từ | 6: Nghe Phát Âm";

    gotoxy(2 + offsetX, 4 + offsetY); setColor(10, 0); cout << string(p->info.tu).substr(0, 66); setColor(15, 0);
    gotoxy(2 + offsetX, 5 + offsetY); cout << string(p->info.phienam).substr(0, 66);
    gotoxy(2 + offsetX, 6 + offsetY); cout << "------------------------------------------------------------------";
    gotoxy(2 + offsetX, 7 + offsetY); cout << "(" << string(p->info.loai).substr(0, 15) << "): ";
    setColor(13, 0);
    int x = 19 + offsetX;
    gotoxy(x, 7 + offsetY);
    for (size_t i = 0; p->info.nghia[i] && x < 68 + offsetX; ++i) {
        cout << p->info.nghia[i];
        ++x;
    }
    setColor(15, 0);

    NodeViDu* v = p->info.first;
    int y = 9;
    gotoxy(2 + offsetX, y + offsetY); cout << "Ví dụ:";
    while (v && y < 18) {
        gotoxy(2 + offsetX, ++y + offsetY); cout << "- ";
        x = 4 + offsetX;
        for (size_t i = 0; v->info[i] && y < 18; ++i) {
            if (x >= 58 + offsetX) {
                ++y;
                x = 4 + offsetX;
                gotoxy(x, y + offsetY);
            }
            cout << v->info[i];
            ++x;
        }
        v = v->next;
    }

    ThemVaoLichSu(p->info.tu);
    setCursorVisibility(0);
}
void DemSoTuAVL(NodeWord* root, int* count) {
    if (!root) return;
    ++(*count);
    DemSoTuAVL(root->left, count);
    DemSoTuAVL(root->right, count);
}

int DemSoTu(HashTable* tudien) {
    if (!tudien) return 0;
    int count = 0;
    for (int i = 0; i < 26; ++i) {
        DemSoTuAVL(tudien->GetRoot(i), &count);
    }
    return count;
}

void DemSoTuHienThiAVL(NodeWord* root, const char* input, int* count) {
    if (!root) return;
    DemSoTuHienThiAVL(root->left, input, count);
    if (input[0] == '\0' || strncmp(root->info.tu, input, strlen(input)) == 0) {
        ++(*count);
    }
    DemSoTuHienThiAVL(root->right, input, count);
}

int DemSoTuHienThi(HashTable* tudien, const char* input) {
    if (!tudien || !input) return 0;
    int count = 0;
    for (int i = 0; i < 26; ++i) {
        DemSoTuHienThiAVL(tudien->GetRoot(i), input, &count);
    }
    return count;
}

NodeWord* TimNhoNhat(NodeWord* root) {
    if (!root) return nullptr;
    while (root->left) root = root->left;
    return root;
}

NodeWord* XoaTuAVL(NodeWord* root, const char* tu) {
    if (!root || !tu) return nullptr;

    int cmp = strcmp(tu, root->info.tu);
    if (cmp < 0) {
        root->left = XoaTuAVL(root->left, tu);
    } else if (cmp > 0) {
        root->right = XoaTuAVL(root->right, tu);
    } else {
        if (!root->left) {
            NodeWord* temp = root->right;
            delete root;
            return temp;
        } else if (!root->right) {
            NodeWord* temp = root->left;
            delete root;
            return temp;
        } else {
            NodeWord* minNode = TimNhoNhat(root->right);
            strcpy_s(root->info.tu, MAX_CHUOI, minNode->info.tu);
            strcpy_s(root->info.loai, MAX_CHUOI, minNode->info.loai);
            strcpy_s(root->info.phienam, MAX_CHUOI, minNode->info.phienam);
            strcpy_s(root->info.nghia, MAX_CHUOI, minNode->info.nghia);
            // Copy examples
            NodeViDu* vd = root->info.first;
            while (vd) {
                NodeViDu* temp = vd;
                vd = vd->next;
                delete temp;
            }
            root->info.first = nullptr;
            vd = minNode->info.first;
            while (vd) {
                root->info.AddExample(vd->info);
                vd = vd->next;
            }
            root->right = XoaTuAVL(root->right, minNode->info.tu);
        }
    }
    if (!root) return root;
    updateHeight(root);
    return BalanceNode(root);
}

void XoaTu(HashTable* tudien, NodeWord** p) {
    if (!tudien || !p || !*p) return;
    clearScreen();
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 40) / 2;
    int offsetY = (consoleHeight - 5) / 2;

    veKhung(1, 1, 40, 5, 12, offsetX, offsetY);
    gotoxy(5 + offsetX, 2 + offsetY); setColor(12, 0); cout << "Xoá từ '" << (*p)->info.tu << "' (y/n)? "; setColor(15, 0);
    gotoxy(5 + offsetX, 3 + offsetY); cout << "0: Quay Lại";
    char c = _getch();
    if (c == '0') return;
    if (c != 'y' && c != 'Y') return;

    int index = TapTuDien((*p)->info.tu);
    tudien->SetRoot(index, XoaTuAVL(tudien->GetRoot(index), (*p)->info.tu));

    int len = strlen((*p)->info.tu);
    if (len > MAX_LENGTH) len = MAX_LENGTH;
    LengthNode* prev = nullptr;
    LengthNode* curr = lengthLists[len];
    while (curr && curr->word != *p) {
        prev = curr;
        curr = curr->next;
    }
    if (curr) {
        if (prev) prev->next = curr->next;
        else lengthLists[len] = curr->next;
        delete curr;
    }
    *p = nullptr;
    gotoxy(5 + offsetX, 4 + offsetY); setColor(10, 0); cout << "Đã xóa thành công !"; setColor(15, 0);
    Sleep(1000);
    setCursorVisibility(0);
}

void SuaTu(NodeWord* p) {
    if (!p) return;
    clearScreen();
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 60) / 2;
    int offsetY = (consoleHeight - 20) / 2;

    veKhung(1, 1, 60, 20, 14, offsetX, offsetY);
    gotoxy(5 + offsetX, 2 + offsetY); setColor(14, 0); cout << "Sửa từ: " << p->info.tu; setColor(15, 0);
    gotoxy(5 + offsetX, 3 + offsetY); cout << "0: Quay Lại";

    char temp[MAX_CHUOI];
    char prompt_temp[MAX_CHUOI];
    sprintf_s(prompt_temp, "Loại từ (%s): ", p->info.loai);
    if (!nhapChuoi(prompt_temp, temp, MAX_CHUOI, offsetX, offsetY, 5)) return;
    if (temp[0] != '\0') strcpy_s(p->info.loai, MAX_CHUOI, temp);

    sprintf_s(prompt_temp, "Phiên âm (%s): ", p->info.phienam);
    if (!nhapChuoi(prompt_temp, temp, MAX_CHUOI, offsetX, offsetY, 6)) return;
    if (temp[0] != '\0') strcpy_s(p->info.phienam, MAX_CHUOI, temp);

    sprintf_s(prompt_temp, "Nghĩa (%s): ", p->info.nghia);
    if (!nhapChuoi(prompt_temp, temp, MAX_CHUOI, offsetX, offsetY, 7)) return;
    if (temp[0] != '\0') strcpy_s(p->info.nghia, MAX_CHUOI, temp);

    NodeViDu* vd = p->info.first;
    int count = 1, y = 9;
    while (vd && y < 18) {
        sprintf_s(prompt_temp, "Ví dụ %d (%s): ", count++, vd->info);
        if (!nhapChuoi(prompt_temp, temp, MAX_CHUOI, offsetX, offsetY, y)) return;
        if (temp[0] != '\0') strcpy_s(vd->info, MAX_CHUOI, temp);
        vd = vd->next;
        ++y;
    }

    gotoxy(5 + offsetX, y + offsetY); setColor(10, 0); cout << "Đã thay đổi !"; setColor(15, 0);
    Sleep(1000);
    setCursorVisibility(0);
}

void ThemTuMoi(HashTable* tudien) {
    if (!tudien) return;
    NodeWord* p = new NodeWord();
    if (!p) {
        cout << "Lỗi cấp phát bộ nhớ!\n";
        Sleep(1000);
        return;
    }

    clearScreen();
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 60) / 2;
    int offsetY = (consoleHeight - 20) / 2;

    veKhung(1, 1, 60, 20, 14, offsetX, offsetY);
    gotoxy(24 + offsetX, 2 + offsetY); setColor(14, 0); cout << "Thêm Từ Mới"; setColor(15, 0);
    gotoxy(5 + offsetX, 3 + offsetY); cout << "0: Quay Lại";

    char temp[MAX_CHUOI];
    if (!nhapChuoi("Nhập Từ: ", temp, MAX_CHUOI, offsetX, offsetY, 5) || temp[0] == '\0') {
        delete p;
        return;
    }
    for (char& c : string(temp)) c = tolower(c);
    for (size_t i = 0; temp[i]; ++i) {
        if (!isalpha(temp[i])) {
            gotoxy(5 + offsetX, 6 + offsetY); setColor(12, 0); cout << "Từ chỉ được chứa chữ cái!";
            setColor(15, 0);
            Sleep(1000);
            delete p;
            return;
        }
    }
    if (TimKiem(tudien, temp)) {
        gotoxy(5 + offsetX, 6 + offsetY); setColor(12, 0); cout << "Từ '" << temp << "' đã tồn tại !";
        setColor(15, 0);
        Sleep(1000);
        delete p;
        return;
    }
    strcpy_s(p->info.tu, MAX_CHUOI, temp);

    if (!nhapChuoi("Loại từ: ", temp, MAX_CHUOI, offsetX, offsetY, 7)) {
        delete p;
        return;
    }
    strcpy_s(p->info.loai, MAX_CHUOI, (temp[0] != '\0') ? temp : "Trống");

    if (!nhapChuoi("Phiên âm: ", temp, MAX_CHUOI, offsetX, offsetY, 8)) {
        delete p;
        return;
    }
    strcpy_s(p->info.phienam, MAX_CHUOI, (temp[0] != '\0') ? temp : "Trống");

    if (!nhapChuoi("Nghĩa: ", temp, MAX_CHUOI, offsetX, offsetY, 9)) {
        delete p;
        return;
    }
    strcpy_s(p->info.nghia, MAX_CHUOI, (temp[0] != '\0') ? temp : "Trống");

    int count = 1, y = 11;
    char prompt_temp[MAX_CHUOI];
    while (count <= 2) {
        sprintf_s(prompt_temp, "Ví dụ %d: ", count++);
        if (!nhapChuoi(prompt_temp, temp, MAX_CHUOI, offsetX, offsetY, y)) {
            delete p;
            return;
        }
        if (temp[0] != '\0') p->info.AddExample(temp);
        ++y;
    }
    int index = TapTuDien(p->info.tu);
    tudien->SetRoot(index, ChenVaoAVL(tudien->GetRoot(index), p));
    ChenVaoLengthList(p);
    GhiFile(tudien);
    gotoxy(5 + offsetX, y + offsetY); setColor(10, 0);
    cout << "Đã thêm từ '" << string(p->info.tu).substr(0, 40) << "' thành công !";
    setColor(15, 0);
    ++y;
    gotoxy(5 + offsetX, y + offsetY); cout << "Số từ trong từ điển: " << DemSoTu(tudien);
    Sleep(1000);
    setCursorVisibility(0);
}

NodeWord* ChonTuNgauNhien(HashTable* tudien, int doKho) {
    if (!tudien) return nullptr;
    int minLen = (doKho == 1) ? 3 : 5;
    int maxLen = (doKho == 1) ? 4 : 8;
    int total = 0;
    for (int len = minLen; len <= maxLen; ++len) {
        LengthNode* curr = lengthLists[len];
        while (curr) {
            ++total;
            curr = curr->next;
        }
    }
    if (total == 0) return nullptr;
    int idx = rand() % total;
    for (int len = minLen; len <= maxLen; ++len) {
        LengthNode* curr = lengthLists[len];
        while (curr) {
            if (idx == 0) return curr->word;
            --idx;
            curr = curr->next;
        }
    }
    return nullptr;
}

void TaoTuDoChu(const char* tu, char* tuDoChu) {
    if (!tu || !tuDoChu) return;
    strcpy_s(tuDoChu, MAX_CHUOI, tu);
    int len = strlen(tu);
    if (len <= 2) return;

    int soKyTuThayThe = len / 2;
    if (soKyTuThayThe < 1) soKyTuThayThe = 1;

    for (int i = 0; i < soKyTuThayThe; ++i) {
        int viTri;
        do {
            viTri = rand() % len;
        } while (tuDoChu[viTri] == '_');
        tuDoChu[viTri] = '_';
    }
}

int GoiYKyTu(const char* tuGoc, char* tuDoChu, int len) {
    if (!tuGoc || !tuDoChu || len <= 0) return 0;
    int hiddenCount = 0;
    int hiddenPositions[MAX_CHUOI];

    for (int i = 0; i < len; ++i) {
        if (tuDoChu[i] == '_') hiddenPositions[hiddenCount++] = i;
    }
    if (hiddenCount == 0) return 0;

    int idx = rand() % hiddenCount;
    int pos = hiddenPositions[idx];
    tuDoChu[pos] = tuGoc[pos];
    return 1;
}

void ChoiTroChoiDoChu(HashTable* tudien, int* diemSo) {
    if (!tudien || !diemSo) return;
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 60) / 2;
    int offsetY = (consoleHeight - 20) / 2;

    clearScreen();
    veKhung(1, 1, 60, 20, 9, offsetX, offsetY);
    gotoxy(20 + offsetX, 2 + offsetY); setColor(14, 0); cout << " TRÒ CHƠI ĐOÁN CHỮ "; setColor(15, 0);
    gotoxy(5 + offsetX, 4 + offsetY); cout << "  0: Quay Lại";
    gotoxy(5 + offsetX, 6 + offsetY); cout << "  Chọn độ khó: 1 (Dễ) | 2 (Khó): ";
    int doKho = _getch() - '0';
    if (doKho != 1 && doKho != 2) return;

    *diemSo = 0;
    int soLanDoanSaiTong = 0;
    int gameOver = 0;

    while (!gameOver) {
        NodeWord* tuGoc = ChonTuNgauNhien(tudien, doKho);
        if (!tuGoc) {
            gotoxy(5 + offsetX, 8 + offsetY); setColor(12, 0); cout << "  Không có từ phù hợp !";
            setColor(15, 0);
            gotoxy(5 + offsetX, 10 + offsetY); cout << "  Nhấn phím bất kỳ để quay lại...";
            _getch();
            return;
        }

        char tuDoChu[MAX_CHUOI];
        TaoTuDoChu(tuGoc->info.tu, tuDoChu);
        char tuTam[MAX_CHUOI];
        strcpy_s(tuTam, tuDoChu);
        int len = strlen(tuGoc->info.tu);
        int soLanGoiY = 0;
        int hiddenCount = 0;
        for (int i = 0; i < len; ++i) if (tuDoChu[i] == '_') ++hiddenCount;
        int roundOver = 0;

        clearScreen();
        veKhung(1, 1, 60, 20, 9, offsetX, offsetY);
        gotoxy(20 + offsetX, 2 + offsetY); setColor(14, 0); cout << " TRÒ CHƠI ĐOÁN CHỮ "; setColor(15, 0);
        gotoxy(5 + offsetX, 4 + offsetY); cout << "  Điểm: " << *diemSo;
        gotoxy(5 + offsetX, 5 + offsetY); cout << "  Lần đoán sai: " << soLanDoanSaiTong << "/" << MAX_DOAN_SAI << " | Gợi ý còn lại: " << 1 - soLanGoiY << "/1";
        gotoxy(5 + offsetX, 7 + offsetY); cout << "  Từ: " << tuDoChu;
        gotoxy(5 + offsetX, 9 + offsetY); cout << "  (1: Gợi ý | Backspace: Xóa | 0: Kết Thúc)";
        gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";

        while (!roundOver && !gameOver) {
            char KyTuNguoiChoi = _getch();

            if (KyTuNguoiChoi == '0') {
                gameOver = 1;
                break;
            }

            if (KyTuNguoiChoi == 8) { // Backspace
                int deleted = 0;
                for (int i = len - 1; i >= 0 && !deleted; --i) {
                    if (tuDoChu[i] != tuTam[i]) {
                        tuDoChu[i] = '_';
                        ++hiddenCount;
                        deleted = 1;
                    }
                }
                if (!deleted) {
                    gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Không có ký tự người chơi để xóa !";
                    setColor(15, 0);
                    Sleep(1000);
                    gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                } else {
                    gotoxy(5 + offsetX, 7 + offsetY); cout << "  Từ: " << tuDoChu << left << setw(40) << " ";
                }
                gotoxy(5 + offsetX, 9 + offsetY); cout << "  (1: Gợi ý | Backspace: Xóa | 0: Kết Thúc)";
                continue;
            }

            if (KyTuNguoiChoi == '1') {
                if (soLanGoiY >= 1) {
                    gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Bạn đã hết lượt gợi ý !";
                    setColor(15, 0);
                    Sleep(1000);
                    gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                    continue;
                }
                if (GoiYKyTu(tuGoc->info.tu, tuDoChu, len) == 0) {
                    gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Không còn chữ cái để gợi ý !";
                    setColor(15, 0);
                    Sleep(1000);
                    gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                    continue;
                }
                ++soLanGoiY;
                --hiddenCount;
                strcpy_s(tuTam, tuDoChu);
                gotoxy(5 + offsetX, 11 + offsetY); setColor(10, 0); cout << "  Đã gợi ý một chữ cái !";
                setColor(15, 0);
                gotoxy(5 + offsetX, 7 + offsetY); cout << "  Từ: " << tuDoChu;
                gotoxy(5 + offsetX, 5 + offsetY); cout << "  Lần đoán sai: " << soLanDoanSaiTong << "/" << MAX_DOAN_SAI << " | Gợi ý còn lại: " << 1 - soLanGoiY << "/1";
                Sleep(1000);
                gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                continue;
            }

            if (KyTuNguoiChoi == 13) { // Enter
                if (strchr(tuDoChu, '_')) {
                    gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Vui lòng điền hết các ký tự!";
                    setColor(15, 0);
                    Sleep(1000);
                    gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                    continue;
                }
                NodeWord* p = nullptr;
                if (strcmp(tuDoChu, tuGoc->info.tu) == 0) {
                    p = tuGoc;
                } else {
                    p = TimKiem(tudien, tuDoChu);
                }
                if (p && strcmp(tuDoChu, p->info.tu) == 0) {
                    *diemSo += (doKho == 1 ? 10 : 20);
                    gotoxy(5 + offsetX, 11 + offsetY); setColor(10, 0); cout << "  Chính xác! Từ '" << p->info.tu << "' thích hợp!";
                    gotoxy(5 + offsetX, 12 + offsetY); cout << "  + " << (doKho == 1 ? 10 : 20) << " điểm";
                    Sleep(1000);
                    setColor(15, 0);
                    VeGiaoDienChiTietTu(p, tudien);
                    gotoxy(5 + offsetX, 14 + offsetY); setColor(15, 0); cout << "  Nhấn phím bất kỳ để tiếp tục...";
                    _getch();
                    roundOver = 1;
                    continue;
                } else {
                    ++soLanDoanSaiTong;
                    if (soLanDoanSaiTong >= MAX_DOAN_SAI) {
                        gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Bạn đã thua! Từ đúng là: " << tuGoc->info.tu;
                        Sleep(1000);
                        setColor(15, 0);
                        VeGiaoDienChiTietTu(tuGoc, tudien);
                        gotoxy(5 + offsetX, 13 + offsetY); setColor(15, 0); cout << "  Nhấn phím bất kỳ để tiếp tục...";
                        _getch();
                        gameOver = 1;
                        continue;
                    } else {
                        gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Sai rồi! Từ đúng là: " << tuGoc->info.tu;
                        Sleep(1000);
                        setColor(15, 0);
                        VeGiaoDienChiTietTu(tuGoc, tudien);
                        gotoxy(5 + offsetX, 13 + offsetY); setColor(15, 0); cout << "  Nhấn phím bất kỳ để tiếp tục...";
                        _getch();
                        roundOver = 1;
                        continue;
                    }
                }
            }

            if (!isalpha(KyTuNguoiChoi)) {
                gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Vui lòng nhập chữ cái !";
                setColor(15, 0);
                Sleep(1000);
                gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                continue;
            }

            if (hiddenCount == 0) {
                gotoxy(5 + offsetX, 11 + offsetY); setColor(12, 0); cout << "  Đã đủ ký tự !";
                setColor(15, 0);
                Sleep(500);
                gotoxy(5 + offsetX, 11 + offsetY); cout << left << setw(40) << " ";
                continue;
            }

            int filled = 0;
            for (int i = 0; i < len && !filled; ++i) {
                if (tuDoChu[i] == '_') {
                    tuDoChu[i] = tolower(KyTuNguoiChoi);
                    --hiddenCount;
                    filled = 1;
                }
            }
            gotoxy(5 + offsetX, 7 + offsetY); cout << "  Từ: " << tuDoChu << left << setw(40) << " ";
            gotoxy(5 + offsetX, 9 + offsetY); cout << "  (1: Gợi ý | Backspace: Xóa | 0: Kết Thúc)";
        }
    }

    clearScreen();
    veKhung(1, 1, 60, 20, 9, offsetX, offsetY);
    gotoxy(20 + offsetX, 2 + offsetY); setColor(14, 0); cout << " KẾT THÚC TRÒ CHƠI "; setColor(15, 0);
    gotoxy(5 + offsetX, 5 + offsetY); cout << "  Điểm cuối cùng: " << *diemSo;
    gotoxy(5 + offsetX, 7 + offsetY); cout << "  Xếp hạng: ";

    if (*diemSo <= 50) {
        setColor(12, 0); cout << "Beginner";
    } else if (*diemSo <= 100) {
        setColor(14, 0); cout << "Intermediate";
    } else if (*diemSo <= 200) {
        setColor(10, 0); cout << "Advanced";
    } else {
        setColor(11, 0); cout << "Expert";
    }
    setColor(15, 0);

    gotoxy(5 + offsetX, 9 + offsetY); cout << "  Nhấn phím bất kỳ để tiếp tục...";
    _getch();
    setCursorVisibility(0);
}

void XemLichSuTraCuu() {
    clearScreen();
    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 40) / 2;
    int offsetY = (consoleHeight - (MAX_LICH_SU + 5)) / 2;

    veKhung(1, 1, 40, MAX_LICH_SU + 5, 14, offsetX, offsetY);
    gotoxy(12 + offsetX, 2 + offsetY); setColor(14, 0); cout << "LỊCH SỬ TÌM KIẾM"; setColor(15, 0);

    if (SoLuongLichSu == 0) {
        gotoxy(5 + offsetX, 5 + offsetY); cout << "Lịch sử trống.";
        gotoxy(5 + offsetX, MAX_LICH_SU + 3 + offsetY); cout << "Nhấn phím bất kỳ để tiếp tục...";
        _getch();
        return;
    }

    NodeLichSu* current = LichSuHead;
    int index = 1;
    while (current && index <= MAX_LICH_SU) {
        gotoxy(5 + offsetX, 3 + index + offsetY);
        cout << setw(2) << index << ". " << string(current->tu).substr(0, 30);
        current = current->next;
        ++index;
    }

    gotoxy(5 + offsetX, MAX_LICH_SU + 3 + offsetY); cout << "Nhấn phím bất kỳ để tiếp tục...";
    _getch();
    setCursorVisibility(0);
}

void XuLyTuDien(HashTable* tudien) {
    if (!tudien) return;
    NodeWord* tuHienTai = nullptr;
    char input[MAX_CHUOI] = "";
    int pos = 0;

    int consoleWidth, consoleHeight;
    getConsoleSize(&consoleWidth, &consoleHeight);
    int offsetX = (consoleWidth - 70) / 2;
    int offsetY = (consoleHeight - (HIEN_THI_TOI_DA + 15)) / 2;

    VeGiaoDienChinh(tudien, input, pos, 1);
    while (true) {
        tuHienTai = CapNhatDanhSachTu(tudien, input, pos, offsetX, offsetY);
        int soLuongTuHienThi = DemSoTuHienThi(tudien, input);
        int keyCode = _getch();

        switch (keyCode) {
        case 8: // Backspace
            if (strlen(input) > 0) {
                input[strlen(input) - 1] = '\0';
                pos = 0;
                gotoxy(4 + offsetX, 5 + offsetY);
                cout << "Search: " << left << setw(50) << input;
            }
            break;
        case 9: // Tab
            ThemTuMoi(tudien);
            VeGiaoDienChinh(tudien, input, pos, 1);
            break;
        case 13: // Enter
            if (tuHienTai) {
                VeGiaoDienChiTietTu(tuHienTai, tudien);
                while (true) {
                    int k = _getch();
                    if (k == '0') break;
                    if (k == 8) {
                        XoaTu(tudien, &tuHienTai);
                        break;
                    }
                    if (k == 9) {
                        SuaTu(tuHienTai);
                        break;
                    }
                    if (k == '6') {  // New: Play sound
                        PlayWordSound(tuHienTai->info.tu);
                    }
                }
                input[0] = '\0';
                pos = 0;
                VeGiaoDienChinh(tudien, input, pos, 1);
            }
            break;
        case 27: // Esc
            gotoxy(2 + offsetX, 24 + offsetY); setColor(14, 0); cout << "Đang lưu..."; setColor(15, 0);
            GhiFile(tudien);
            Sleep(1000);
            gotoxy(2 + offsetX, 24 + offsetY); setColor(10, 0);
            cout << "Đã lưu thành công!"; setColor(15, 0);
            return;
        case 224: // Arrow keys
            switch (_getch()) {
            case 72: if (pos > 0) --pos; break; // Up
            case 80: if (pos < soLuongTuHienThi - 1 && tuHienTai) ++pos; break; // Down
            }
            break;
        case '4':
            ChoiTroChoiDoChu(tudien, &diemSo);
            VeGiaoDienChinh(tudien, input, pos, 1);
            break;
        case '5':
            XemLichSuTraCuu();
            VeGiaoDienChinh(tudien, input, pos, 1);
            break;
        default:
            if (isalpha(keyCode) && strlen(input) < CR_KTK - 10) {
                char c = tolower(keyCode);
                strncat_s(input, MAX_CHUOI, &c, 1);
                pos = 0;
                gotoxy(4 + offsetX, 5 + offsetY);
                cout << "Search: " << left << setw(50) << input;
            }
            break;
        }
        VeGiaoDienChinh(tudien, input, pos, 0);
    }
}

void CleanUp(HashTable* tudien) {
    if (!tudien) return;

    NodeLichSu* current = LichSuHead;
    while (current) {
        NodeLichSu* temp = current;
        current = current->next;
        delete temp;
    }
    LichSuHead = nullptr;
    SoLuongLichSu = 0;

    for (int i = 0; i <= MAX_LENGTH; ++i) {
        LengthNode* curr = lengthLists[i];
        while (curr) {
            LengthNode* temp = curr;
            curr = curr->next;
            delete temp;
        }
        lengthLists[i] = nullptr;
    }
}