#ifndef Dictionary_h
#define Dictionary_h

#include "Word.h"
#include <iostream>
#include <vector>
#include <fstream>
#include <algorithm>
#include <random>
using namespace std;

class Dictionary {
private:
    Word** hashtable;
    int soluongTu;
    
    int GetHeight(Word*);
    int GetBalance(Word*);
    void UpDateHeight(Word*);
    Word* RotateRight(Word*);
    Word* RotateLeft(Word*);
    Word* BalanceNode(Word*);
    Word* ThemVaoAVL(Word*, Word*);
    Word* TimKiemAVL(Word*, const string&);
    int TapTuDien(const string&);
    void DemSoTuAVL(Word*, int&);
    Word* TimNhoNhat(Word*);
    Word* XoaTuAVL(Word*, const string&);
    void CapNhatDanhSachTuAVL(Word*, const string&, int&, vector<string>&);
    void GiaiPhongAVL(Word*);
    void cleanUp();
    bool docFile(const string&);
    void GhiAVLVaoFile(ofstream&, Word*);
    void ghiFile(const string&);
public:
    Dictionary(const string&);
    ~Dictionary();
    Word* TimKiem(const string&);
    bool XoaTu(const string&);
    bool SuaTu(const string&, const string&, const string&, const string&, const string&);
    bool ThemTuMoi(string&, const string&, const string&, const string&, const string&);
    vector<string> CapNhatDanhSachTu(const string&);
    int getSoLuongTu() const;
    int SinhSoNgauNhien();
    void dequyChonTuNgauNhien(Word*, int, int&, string&);
    string ChonTuNgauNhien();
};

#endif