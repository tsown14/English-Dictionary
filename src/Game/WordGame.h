#ifndef WordGame_h
#define WordGame_h
#include "Dictionary.h"
#include <ctime>
#include <cstdlib>
#include <algorithm>
#include <vector>

class WordGame {
private:
    Dictionary* dict;
    int score;
    int lives;
    
    string toLowerStr(const string& s);
    Word* getRandomWord();
    
public:
    WordGame(Dictionary* dictionary);
    ~WordGame();
    
    void game1_WordScramble();         
    void game2_WordChain();            
    void game3_Spelling();          
};

#endif