#include <iostream>
#include "src/Application/Ungdung.h"
#include "src/Application/User.h"
#include "src/Model/Dictionary.h"
#include "src/Model/Word.h"
#include <SFML/Graphics.hpp> 
#include "src/View/DictionaryUI.h"

using namespace std;

int main() {
    UngDung app("C:/Users/sonph/OneDrive/Desktop/PBL2/data/Final_Vocabulary.txt", "C:/Users/sonph/OneDrive/Desktop/PBL2/data/Users_Data.txt");
    app.run();
    return 0;
}
