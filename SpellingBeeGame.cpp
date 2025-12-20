#include "SpellingBeeGame.h"

string ToLOwer(string s) {
    transform(s.begin(), s.end(), s.begin(), [](unsigned char c){ return std::tolower(c); });
    return s;
}

void SpellingBeeGame::pickRandomSet() {
    vector<LetterSet> sets = {
        {'a', "rnestl"}, {'e', "rdanot"}, {'i', "ngtrsh"}, {'o', "rndstw"},
        {'a', "mlrtpy"}, {'e', "lcrtns"}, {'i', "mlktpn"}, {'o', "clrstm"},
        {'a', "bcdegr"}, {'e', "hlmnps"}, {'i', "cdflst"}, {'o', "bfglnt"},
        {'u', "dgmnrt"}, {'a', "chknps"}, {'e', "bdfgkw"}, {'i', "bgmnvw"}
    };

    // 30% cơ hội sinh bộ chữ ngẫu nhiên mới
    if(rand() % 3 == 0) {
        const string vowels = "aeiou";
        const string common = "rstlndwdkpcgfhm";

        centerLetter = vowels[rand() % vowels.length()];
        string outerRandom = "";

        // Sinh 6 ký tự không trùng, không phải chữ trung tâm
        while(outerRandom.length() < 6) {
            char c = common[rand() % common.length()];
            if(outerRandom.find(c) == string::npos) outerRandom += c;
        }

        outerLetters.clear();
        for(char c : outerRandom) outerLetters.push_back(c);

        return;
    }

    // Lấy một bộ bất kỳ
    int idx = rand() % sets.size();
    centerLetter = sets[idx].center;

    outerLetters.clear();
    for(char c : sets[idx].outer) outerLetters.push_back(c);
}

SpellingBeeGame::SpellingBeeGame(): score(0), centerLetter(' ') {

}

void SpellingBeeGame::setValidator(function<bool(const string&)> validator) {
    dictionaryCheck = validator;
}

void SpellingBeeGame::start() {
    score = 0;
    foundWords.clear();
    pickRandomSet();
}

void SpellingBeeGame::shuffle() {
    pickRandomSet();
    for(int i = 0; i < 10; i++) {
        int a = rand() % 6;
        int b = rand() % 6;
        swap(outerLetters[a], outerLetters[b]);
    }
    
    for(int i = 0; i < 6; i++) {
        outerLetters[i] = toupper(outerLetters[i]);
    }
}

BeeResult SpellingBeeGame::submitWord(const string& input) {
    string word = ToLOwer(input);

    if(word.length() < 3) return BeeResult::TOO_SHORT;

    if(word.find(centerLetter) == string::npos) return BeeResult::MISSING_CENTER;

    string available = string(1, centerLetter);
    for(char c : outerLetters) available += c;

    available = ToLOwer(available);
    
    for(char c : word) {
        if(available.find(c) == string::npos) return BeeResult::INVALID_CHAR;
    }

    for(const string& w : foundWords) {
        if(w == word) return BeeResult::ALREADY_FOUND;
    }

    if(dictionaryCheck && !dictionaryCheck(word)) return BeeResult::NOT_IN_DICT;

    score += word.length();
    foundWords.push_back(word);
    return BeeResult::SUCCESS;
}

int SpellingBeeGame::getScore() const {
    return score;
}

char SpellingBeeGame::getCenterLetter() const {
    return centerLetter;
}

const vector<char>& SpellingBeeGame::getOuterLetters() const {
    return outerLetters;
}

const vector<string>& SpellingBeeGame::getFoundWords() const {
    return foundWords;
}