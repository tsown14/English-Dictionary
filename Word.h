#ifndef Word_h
#define Word_h

#include <string>
#include <vector>
#include <sstream>
using namespace std;

class Word {
private:
    string tu;
    string loai;
    string phienam;
    string nghia;
    string vidu;
    Word *left;
    Word *right;
    int height;
public:
    Word();
    Word(const string&, const string&, const string&, const string&, const string&);
    Word(const string&);
    Word(const Word&);
    ~Word();
    string getTu();
    string getLoai();
    string getPhienam();
    string getNghia();
    string getVidu();
    Word* getLeft();
    Word* getRight();
    int getHeight();
    void setTu(const string&);
    void setLoai(const string&);
    void setPhienam(const string&);
    void setNghia(const string&);
    void setVidu(const string&);
    void setLeft(Word*);
    void setRight(Word*);
    void setHeight(int);
};

#endif