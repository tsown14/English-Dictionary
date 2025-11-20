#include "WordScrambleGame.h"

string TOLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
    return s;
}

WordScrambleGame::WordScrambleGame() : score(0), wordIndex(0), isGameFinished(false) {

}

void WordScrambleGame::start(const vector<string>& wordList) {
    words = wordList;
    score = 0;
    wordIndex = 0;
    isGameFinished = false;
    
    if(!words.empty()) {
        currentWord = words[0];
        scrambleCurrentWord();
    }
    else {
        isGameFinished = true;
    }
}

void WordScrambleGame::scrambleCurrentWord() {
    scrambledWord = currentWord;
    random_device rd;
    mt19937 g(rd());
    shuffle(scrambledWord.begin(), scrambledWord.end(), g);
    
    // Đảm bảo không xáo trộn ra từ gốc (nếu từ đủ dài)
    if(scrambledWord == currentWord && currentWord.length() > 1) {
        swap(scrambledWord[0], scrambledWord[1]);
    }
}

bool WordScrambleGame::checkAnswer(string input) {
    string ans = TOLower(input);
    if(ans == currentWord) {
        score += 10;
        return true;
    }
    return false;
}

void WordScrambleGame::nextWord() {
    wordIndex++;
    if(wordIndex >= words.size()) {
        isGameFinished = true;
    }
    else {
        currentWord = words[wordIndex];
        scrambleCurrentWord();
    }
}

string WordScrambleGame::getScrambledWord() const {
    return scrambledWord;

}
string WordScrambleGame::getCurrentAnswer() const {
    return currentWord;
}

int WordScrambleGame::getScore() const {
    return score;
}

bool WordScrambleGame::isOver() const {
    return isGameFinished;
}

string WordScrambleGame::getHint() const {
    if(currentWord.empty()) return "";
    return "Gợi ý: Bắt đầu bằng '" + string(1, currentWord[0]) + "'";
}