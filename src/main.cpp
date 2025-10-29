#include <iostream>
#include "Application/Ungdung.h"
#include "Application/User.h"
#include "Model/Dictionary.h"
#include "Model/Word.h"

using namespace std;

int main() {
    UngDung app("C:/Users/sonph/OneDrive/Desktop/PBL2/data/Final_Vocabulary.txt", "C:/Users/sonph/OneDrive/Desktop/PBL2/data/Users_Data.txt");
    app.run();
    return 0;
}
