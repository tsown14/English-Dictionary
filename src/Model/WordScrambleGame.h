#ifndef WordScrambleGame_h
#define WordScrambleGame_h

#include <string>
#include <vector>
#include <algorithm>
#include <random>
using namespace std;

class WordScrambleGame {
private:
    vector<string> words;
    string currentWord;
    string scrambledWord;
    int score;
    int wordIndex;
    bool isGameFinished;

    void scrambleCurrentWord();

public:
    WordScrambleGame();
    
    void start(const vector<string>& wordList);
    
    bool checkAnswer(string input);
    
    // Chuyển sang từ tiếp theo (dùng khi đúng hoặc bỏ qua)
    void nextWord();
    
    string getScrambledWord() const;
    string getHint() const;
    string getCurrentAnswer() const;
    int getScore() const;
    bool isOver() const;
};

#endif