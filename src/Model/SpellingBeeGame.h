#ifndef SpellingBeeGame_h
#define SpellingBeeGame_h

#include <string>
#include <vector>
#include <functional>
using namespace std;

enum class BeeResult {
    SUCCESS,        // Đúng
    TOO_SHORT,      // Ngắn quá (< 4 ký tự chẳng hạn)
    MISSING_CENTER, // Thiếu chữ cái trung tâm
    INVALID_CHAR,   // Chứa ký tự không có trong bộ đề
    ALREADY_FOUND,  // Đã tìm thấy rồi
    NOT_IN_DICT     // Không có trong từ điển
};

class SpellingBeeGame {
private:
    int score;
    char centerLetter;
    vector<char> outerLetters;
    vector<string> foundWords;
    function<bool(const string&)> dictionaryCheck;

    // Dữ liệu cứng các bộ chữ (Model data)
    struct LetterSet {
        char center;
        string outer;
    };
    
    // Hàm nội bộ để sinh bộ chữ
    void pickRandomSet();
public:
    SpellingBeeGame();

    void setValidator(function<bool(const string&)> validator);
    void start();
    void shuffle();

    BeeResult submitWord(const string& input);

    int getScore() const;
    char getCenterLetter() const;
    const vector<char>& getOuterLetters() const;
    const vector<string>& getFoundWords() const;
};

#endif