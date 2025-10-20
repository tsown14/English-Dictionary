#include <iostream>
#include "Model/Dictionary.h"
#include "Model/Word.h"

using namespace std;

int main() {
    Dictionary tudien("C:/Users/TUF/Desktop/PBL2/data/Final_Vocabulary.txt");

    int choice;
    do {
        cout << "\n===== TU DIEN ANH - VIET =====\n";
        cout << "1. Tra tu\n";
        cout << "2. Them tu\n";
        cout << "3. Sua tu\n";
        cout << "4. Xoa tu\n";
        cout << "0. Thoat\n";
        cout << "=============================\n";
        cout << "Nhap lua chon: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: {
                string tu;
                cout << "Nhap tu can tra: ";
                getline(cin, tu);
                Word* p = tudien.TimKiem(tu);
                if(p == nullptr) {
                    cout << "Không tồn tại từ '" << tu << "' trong từ điển!\n";
                }
                else tudien.HienThiTu(p);
                break;
            }
            case 2: {
                tudien.ThemTuMoi();
                break;
            }
            case 3: {
                string tu;
                cout << "Nhap tu can sua: ";
                getline(cin, tu);
                Word* p = tudien.TimKiem(tu);
                if(p == nullptr) cout << "Không tồn tại từ trong từ điển!\n";
                else tudien.SuaTu(p);
                break;
            }
            case 4: {
                string tu;
                cout << "Nhap tu can xoa: ";
                getline(cin, tu);
                Word* p = tudien.TimKiem(tu);
                if(p == nullptr) cout << "Không tồn tại từ trong từ điển!\n";
                else tudien.XoaTu(p);
                break;
            }
            case 0:
                cout << "Thoat chuong trinh.\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (choice != 0);
    return 0;
}
