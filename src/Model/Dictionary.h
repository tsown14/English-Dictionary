#ifndef Dictionary_h
#define Dictionary_h

#include "Word.h"
#include <iostream>
using namespace std;

class Dictionary {
private:
    Word** hashtable;
    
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
    void GiaiPhongAVL(Word*);
    void cleanUp();
    bool docFile(const string&);
    void GhiAVLVaoFile(ofstream&, Word*);
    void ghiFile(const string&);
public:
    Dictionary(const string&);
    ~Dictionary();
    int DemSoTu();
    Word* TimKiem(const string&);
    bool XoaTu(const string&);
    bool SuaTu(const string&, const string&, const string&, const string&, const string&);
    bool ThemTuMoi(string&, const string&, const string&, const string&, const string&);
    void HienThiTu(Word*);
};

#endif