#include "PhotoManager.h"
using namespace std;

int main() {
    PhotoManager manager;
    int choice;
    do {
        cout << "\n";
        cout << "============================================\n";
        cout << "                 PIXVAULT                   \n";
        cout << "       Smart Photo Management System        \n";
        cout << "============================================\n";
        cout << "|                                          |\n";
        cout << "|  [1] Add Photo                           |\n";
        cout << "|  [2] Delete Photo                        |\n";
        cout << "|  [3] Update Photo                        |\n";
        cout << "|  [4] Search Photos                       |\n";
        cout << "|  [5] Sort Photos                         |\n";
        cout << "|  [6] Display Statistics                  |\n";
        cout << "|  [7] Manage Albums                       |\n";
        cout << "|  [8] Bulk Import                         |\n";
        cout << "|  [9] Undo                                |\n";
        cout << "|  [10] Redo                               |\n";
        cout << "|  [0] Exit                                |\n";
        cout << "============================================\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cout << "\n---------------------------------------------\n";
        switch (choice) {
            case 1: manager.addPhoto(); break;
            case 2: manager.deletePhoto(); break;
            case 3: manager.updatePhoto(); break;
            case 4: manager.searchPhotos(); break;
            case 5: manager.sortPhotos(); break;
            case 6: manager.displayStatistics(); break;
            case 7: manager.manageAlbums(); break;
            case 8: manager.bulkImportMenu(); break;
            case 9: manager.undo(); break;
            case 10: manager.redo(); break;
            case 0:
                cout << "Thank you for using PixVault!\n";
                cout << "Goodbye!\n";
                break;
            default: cout << "Invalid choice! Try again.\n";
        }
        cout << "--------------------------------------------\n";
    } while (choice != 0);
    return 0;
}
