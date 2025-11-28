#include "WordChainGame.h"

string ToLower(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
    return s;
}

WordChainGame::WordChainGame(): score(0) {

}

void WordChainGame::setValidator(function<bool(const string&)> validator) {
    dictionaryCheck = validator;
}

void WordChainGame::start(const string& startWord) {
    score = 0;
    usedWords.clear();
    lastWord = ToLower(startWord);
    usedWords.push_back(lastWord);
}

ChainResult WordChainGame::submitWord(const string& inputWord) {
    string word = ToLower(inputWord);

    if(word.empty()) return ChainResult::EMPTY;

    if(word.front() != lastWord.back()) {
        return ChainResult::WRONG_START;
    }

    for(const string& w : usedWords) {
        if(w == word) return ChainResult::REUSED;
    }

    if(dictionaryCheck && !dictionaryCheck(word)) {
        return ChainResult::NOT_IN_DICT;
    }

    score += 10;
    lastWord = word;
    usedWords.push_back(word);
    return ChainResult::SUCCESS;
}

int WordChainGame::getScore() const {
    return score;
}

string WordChainGame::getLastWord() const {
    return lastWord;
}

char WordChainGame::getRequiredChar() const {
    return lastWord.back();
}

const vector<string>& WordChainGame::getUsedWords() const {
    return usedWords;
}