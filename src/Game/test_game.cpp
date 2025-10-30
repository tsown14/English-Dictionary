#include "Dictionary.h"
#include "WordGame.h"
#include <iostream>
#include <windows.h>

using namespace std;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Dictionary dict(" --------- ");
    
    cout << "Số từ trong từ điển: " << dict.DemSoTu() << "\n";
    
    WordGame game(&dict);
    
    int choice;
    do {
        cout << "\n[1] Word Scramble - Sắp xếp chữ cái\n";
        cout << "[2] Word Chain - Nối từ\n";
        cout << "[3] Spelling - Đánh vần\n";
        cout << "[0] Thoát\n";
        cout << "\nChọn trò chơi (0-3): ";
        cin >> choice;
        
        switch(choice) {
            case 1:
                game.game1_WordScramble();
                break;
            case 2:
                game.game2_WordChain();
                break;
            case 3:
                game.game3_Spelling();
                break;
            case 0:
                cout << "\nCảm ơn bạn đã chơi! Tạm biệt!\n";
                break;
            default:
                cout << "\nLựa chọn không hợp lệ!\n";
        }
        
        if(choice != 0) {
            cout << "\nNhấn Enter để tiếp tục...";
            cin.ignore();
            cin.get();
        }
        
    } while(choice != 0);
    
    return 0;
}