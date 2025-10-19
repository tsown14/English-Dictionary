#include "Word.h"
#include <vector>
#include <sstream>

Word::Word():tu("Unknown"), loai("Unknown"), phienam("Unknown"), nghia("Unknown"), vidu("Unknown") {
    left = nullptr;
    right = nullptr;
    height = 1;
}

Word::Word(const string& tu, const string& loai, const string& phienam, const string& nghia, const string& vidu):tu(tu), loai(loai), phienam(phienam), nghia(nghia), vidu(vidu) {
    left = nullptr;
    right = nullptr;
    height = 1;
}

Word::Word(const string& line) {
    tu = "Unknown";
    loai = "Unknown";
    phienam = "Unknown";
    nghia = "Unknown";
    vidu = "Unknown";

    vector<string> parts;
    string part;
    stringstream ss(line);
    while(getline(ss, part, '-')) parts.push_back(part);

    if(parts.size() == 5) {
        if(parts[0] != "") tu = parts[0];
        if(parts[1] != "") loai = parts[1];
        if(parts[2] != "") phienam = parts[2];
        if(parts[3] != "") nghia = parts[3];
        if(parts[4] != "") vidu = parts[4];
    }

    left = nullptr;
    right = nullptr;
    height = 1;
}

Word::Word(const Word& x):tu(x.tu), loai(x.loai), phienam(x.phienam), nghia(x.nghia), vidu(x.vidu) {
    left = nullptr;
    right = nullptr;
    height = 1;
}

Word::~Word() {

}

string Word::getTu() {
    return tu;
}

string Word::getLoai() {
    return loai;
}

string Word::getPhienam() {
    return phienam;
}

string Word::getNghia() {
    return nghia;
}

string Word::getVidu() {
    return vidu;
}

Word* Word::getLeft() {
    return left;
}

Word* Word::getRight() {
    return right;
}

int Word::getHeight() {
    return height;
}

void Word::setTu(const string& tu) {
    this->tu = tu;
}

void Word::setLoai(const string& loai) {
    this->loai = loai;
}

void Word::setPhienam(const string& phienam) {
    this->phienam = phienam;
}

void Word::setNghia(const string& nghia) {
    this->nghia = nghia;
}

void Word::setVidu(const string& vidu) {
    this->vidu = vidu;
}

void Word::setLeft(Word* left) {
    this->left = left;
}

void Word::setRight(Word* right) {
    this->right = right;
}

void Word::setHeight(int height) {
    this->height = height;
}