#ifndef WordChainGame_h
#define WordChainGame_h

#include <string>
#include <vector>
#include <functional>
#include <algorithm>
using namespace std;

enum class ChainResult {
    SUCCESS,        // Đúng
    EMPTY,          // Chuỗi rỗng
    WRONG_START,    // Sai ký tự bắt đầu
    REUSED,         // Từ đã dùng rồi
    NOT_IN_DICT     // Không có trong từ điển
};

class WordChainGame {
private:
    int score;
    string lastWord;
    vector<string> usedWords;

    function<bool(const string&)> dictionaryCheck; // Hàm callback kiểm tra từ điển
public:
    WordChainGame();

    // Cài đặt hàm kiểm tra từ điển từ bên ngoài
    void setValidator(function<bool(const string&)> validator);

    void start(const string& startWord);
    ChainResult submitWord(const string& inputWord);

    int getScore() const;
    string getLastWord() const;
    char getRequiredChar() const;
    const vector<string>& getUsedWords() const;
};

#endif