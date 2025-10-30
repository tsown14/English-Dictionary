#include "WordGame.h"
#include <iostream>
#include <set>

using namespace std;

WordGame::WordGame(Dictionary* dictionary) : dict(dictionary), score(0), lives(3) {
    srand(time(0));
}

WordGame::~WordGame() {}

string WordGame::toLowerStr(const string& s) {
    string result = s;
    for(char& c : result) c = tolower(c);
    return result;
}

Word* WordGame::getRandomWord() {
    char randomChar = 'a' + rand() % 26;
    string prefix(1, randomChar);
    
    Word* currentWord = nullptr;
    vector<string> words = dict->CapNhatDanhSachTu(prefix, 0, currentWord);
    
    if(words.empty()) return nullptr;
    
    int randomIndex = rand() % words.size();
    return dict->TimKiem(words[randomIndex]);
}



void WordGame::game1_WordScramble() {
    cout << "\n=== TRÒ CHƠI: SẮP XẾP CHỮ CÁI ===\n";
    cout << "Quy tắc: Sắp xếp lại các chữ cái để tạo thành từ đúng\n";
    cout << "Bạn có " << lives << " mạng, mỗi từ đúng được 20 điểm\n";
    cout << "Nhấn Enter để bắt đầu...\n";
    cin.ignore();
    cin.get();
    
    score = 0;
    lives = 3;
    int round = 1;
    
    while(lives > 0 && round <= 10) {
        cout << "\n--- Vòng " << round << "/10 ---\n";
        cout << "Điểm: " << score << " | Mạng: " << lives << "\n\n";
        
        Word* word = getRandomWord();
        if(word == nullptr || word->getTu().length() < 3) {
            continue;
        }
        
        string answer = word->getTu();
        string scrambled = answer;
        
        int attempts = 0;
        do {
            random_shuffle(scrambled.begin(), scrambled.end());
            attempts++;
        } while(scrambled == answer && attempts < 100);
        
        cout << "Chữ cái bị xáo trộn: " << scrambled << "\n";
        cout << "Loại từ: " << word->getLoai() << "\n";
        cout << "Nghĩa: " << word->getNghia() << "\n\n";
        
        cout << "Từ đúng là: ";
        string userAnswer;
        cin >> userAnswer;
        
        if(toLowerStr(userAnswer) == toLowerStr(answer)) {
            cout << "✓ ĐÚNG! +20 điểm\n";
            score += 20;
            round++;
        } else {
            cout << "✗ SAI! Đáp án đúng: " << answer << "\n";
            lives--;
            if(lives > 0) {
                cout << "Còn " << lives << " mạng\n";
            }
        }
    }
    
    cout << "\n=== KẾT QUẢ ===\n";
    cout << "Điểm cuối cùng: " << score << "\n";
    if(lives > 0) {
        cout << "Xuất sắc! Bạn đã hoàn thành trò chơi!\n";
    } else {
        cout << "Hết mạng! Cố gắng lần sau nhé!\n";
    }
}

void WordGame::game2_WordChain() {
    cout << "\n=== TRÒ CHƠI: NỐI TỪ ===\n";
    cout << "Quy tắc: Nhập từ bắt đầu bằng chữ cái cuối của từ trước\n";
    cout << "- Không được lặp lại từ đã dùng\n";
    cout << "- Từ phải có trong từ điển\n";
    cout << "- Mỗi từ đúng được 10 điểm\n";
    cout << "Bạn có " << lives << " mạng\n";
    cout << "Nhấn Enter để bắt đầu...\n";
    cin.ignore();
    cin.get();
    
    score = 0;
    lives = 3;
    
    Word* firstWord = getRandomWord();
    if(firstWord == nullptr) {
        cout << "Lỗi: Không thể bắt đầu trò chơi!\n";
        return;
    }
    
    string lastWord = firstWord->getTu();
    char lastChar = tolower(lastWord.back());
    
    set<string> usedWords; 
    usedWords.insert(toLowerStr(lastWord));
    
    cout << "\nTừ đầu tiên: " << lastWord << "\n";
    cout << "Nghĩa: " << firstWord->getNghia() << "\n";
    
    int round = 1;
    while(lives > 0 && round <= 20) {
        cout << "\n--- Vòng " << round << " ---\n";
        cout << "Điểm: " << score << " | Mạng: " << lives << "\n";
        cout << "Từ trước: " << lastWord << "\n";
        cout << "Nhập từ bắt đầu bằng '" << lastChar << "': ";
        
        string input;
        cin >> input;
        
        string inputLower = toLowerStr(input);
        
        if(input.empty()) {
            cout << "✗ Bạn chưa nhập gì! -1 mạng\n";
            lives--;
            continue;
        }
        
        if(tolower(input[0]) != lastChar) {
            cout << "✗ Từ phải bắt đầu bằng '" << lastChar << "'! -1 mạng\n";
            lives--;
            continue;
        }
        
        if(usedWords.find(inputLower) != usedWords.end()) {
            cout << "✗ Từ '" << input << "' đã được sử dụng rồi! -1 mạng\n";
            lives--;
            continue;
        }
        
        Word* foundWord = dict->TimKiem(input);
        if(foundWord == nullptr) {
            cout << "✗ Từ '" << input << "' không có trong từ điển! -1 mạng\n";
            lives--;
            continue;
        }
        
        cout << "✓ ĐÚNG! +10 điểm\n";
        cout << "Nghĩa: " << foundWord->getNghia() << "\n";
        score += 10;
        lastWord = input;
        lastChar = tolower(input.back());
        usedWords.insert(inputLower);
        round++;
    }
    
    cout << "\n=== KẾT QUẢ ===\n";
    cout << "Số từ đã nối: " << (round - 1) << "\n";
    cout << "Điểm cuối cùng: " << score << "\n";
    cout << "Danh sách các từ đã dùng: ";
    int count = 0;
    for(const string& w : usedWords) {
        cout << w;
        if(++count < usedWords.size()) cout << " -> ";
    }
    cout << "\n";
}

void WordGame::game3_Spelling() {
    cout << "\n=== TRÒ CHƠI: SPELLING ===\n";
    cout << "Quy tắc: Tạo càng nhiều từ càng tốt từ 7 chữ cái cho trước\n";
    cout << "- Mỗi từ phải có ít nhất 4 chữ cái\n";
    cout << "- Mỗi từ phải chứa chữ cái trung tâm (in HOA)\n";
    cout << "- Mỗi từ có thể dùng lại chữ cái nhiều lần\n";
    cout << "- Mỗi từ đúng được 5 điểm, từ dùng hết 7 chữ được 15 điểm\n";
    cout << "- Gõ 'quit' để kết thúc\n";
    cout << "Nhấn Enter để bắt đầu...\n";
    cin.ignore();
    cin.get();
    
    score = 0;
    
    string vowels = "aeiou";
    string consonants = "bcdfghjklmnpqrstvwxyz";
    
    char centerLetter = vowels[rand() % vowels.length()];
    string letters(1, centerLetter);
    
    for(int i = 0; i < 3; i++) {
        letters += consonants[rand() % consonants.length()];
    }
    for(int i = 0; i < 3; i++) {
        char v = vowels[rand() % vowels.length()];
        if(v != centerLetter) letters += v;
    }
    
    random_shuffle(letters.begin() + 1, letters.end());
    
    cout << "\n7 chữ cái của bạn:\n";
    cout << "Chữ trung tâm (BẮT BUỘC): " << (char)toupper(centerLetter) << "\n";
    cout << "Các chữ khác: ";
    for(int i = 1; i < letters.length(); i++) {
        cout << letters[i] << " ";
    }
    cout << "\n";
    
    set<string> foundWords;
    set<string> validWords;
    
    cout << "\nĐang phân tích từ điển...\n";
    for(char c = 'a'; c <= 'z'; c++) {
        string prefix(1, c);
        Word* current = nullptr;
        vector<string> words = dict->CapNhatDanhSachTu(prefix, 0, current);
        
        for(const string& w : words) {
            string wLower = toLowerStr(w);
            
            // Kiểm tra điều kiện
            if(wLower.length() < 4) continue;
            if(wLower.find(centerLetter) == string::npos) continue;
            
            bool valid = true;
            for(char ch : wLower) {
                if(letters.find(ch) == string::npos) {
                    valid = false;
                    break;
                }
            }
            
            if(valid) {
                validWords.insert(wLower);
            }
        }
    }
    
    cout << "Có " << validWords.size() << " từ hợp lệ có thể tìm được!\n";
    cout << "\nBắt đầu nhập từ:\n";
    
    while(true) {
        cout << "\nNhập từ (hoặc 'quit' để dừng): ";
        string input;
        cin >> input;
        
        if(toLowerStr(input) == "quit") break;
        
        string inputLower = toLowerStr(input);
        
        if(input.length() < 4) {
            cout << "✗ Từ phải có ít nhất 4 chữ cái!\n";
            continue;
        }
        
        if(inputLower.find(centerLetter) == string::npos) {
            cout << "✗ Từ phải chứa chữ cái trung tâm '" << centerLetter << "'!\n";
            continue;
        }
        
        bool valid = true;
        for(char ch : inputLower) {
            if(letters.find(ch) == string::npos) {
                valid = false;
                break;
            }
        }
        
        if(!valid) {
            cout << "✗ Từ chỉ được dùng các chữ cái đã cho!\n";
            continue;
        }
        
        if(foundWords.find(inputLower) != foundWords.end()) {
            cout << "✗ Bạn đã tìm được từ này rồi!\n";
            continue;
        }
        
        Word* foundWord = dict->TimKiem(input);
        if(foundWord == nullptr) {
            cout << "✗ Từ '" << input << "' không có trong từ điển!\n";
            continue;
        }
        
        foundWords.insert(inputLower);
        
        int points = 5;
        
        set<char> usedLetters(inputLower.begin(), inputLower.end());
        if(usedLetters.size() == 7) {
            points = 15;
            cout << "★ PANGRAM! Dùng hết 7 chữ cái! +15 điểm\n";
        } else {
            cout << "✓ Đúng! +5 điểm\n";
        }
        
        cout << "Nghĩa: " << foundWord->getNghia() << "\n";
        score += points;
        cout << "Tổng điểm: " << score << " | Đã tìm: " << foundWords.size() << "/" << validWords.size() << "\n";
    }
    
    cout << "\n=== KẾT QUẢ ===\n";
    cout << "Số từ đã tìm: " << foundWords.size() << "/" << validWords.size() << "\n";
    cout << "Điểm cuối cùng: " << score << "\n";
    
    cout << "\nCác từ bạn đã tìm được:\n";
    int count = 0;
    for(const string& w : foundWords) {
        cout << w << " ";
        if(++count % 5 == 0) cout << "\n";
    }
    cout << "\n";
    
    set<string> missedWords;
    for(const string& w : validWords) {
        if(foundWords.find(w) == foundWords.end()) {
            missedWords.insert(w);
        }
    }
    
    if(!missedWords.empty()) {
        cout << "\nMột số từ bạn chưa tìm được (tối đa 10 từ):\n";
        count = 0;
        for(const string& w : missedWords) {
            cout << w << " ";
            if(++count >= 10) break;
        }
        cout << "\n";
    }
}