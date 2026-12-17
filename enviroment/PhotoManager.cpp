#include "PhotoManager.h"
using namespace std;

PhotoManager::PhotoManager() : albums(), history(photos) {}

bool PhotoManager::addPhoto(int index, const Photo& p) {
    if (photos.searchByID(p.id) != nullptr) {
        cout << "Photo ID already exists!" << endl;
        return false;
    }

    if (p.id <= 0 || p.name.empty() ||
        p.path.empty() || p.date.empty() ||
        p.size <= 0 ||
        index < 0) {
        // TODO: Restore index > photos.getSize() once getSize() is added.
        cout << "Invalid photo data!" << endl;
        return false;
    }

    photos.addPhoto(index, p);
    return true;
}

void PhotoManager::searchPhotos() {
    cout << "please enter your choice..." << endl;
    cout << "1. ID" << endl;
    cout << "2. Date" << endl;
    int choice;
    cin >> choice;
    if (choice == 1) {
        // Original code: photos->searchByID(); // lamia
        // Needs an ID argument and a way to display the result.
    }
    else if (choice == 2) {
        // Original code: bst->searchByDate(); // Ashrakt
        // Needs a date argument.
    }
}

void PhotoManager::displayStatistics() {
    int totalPhotos = 0;
    int totalAlbums = 0;
    double totalStorage = 0;

    // Original code traversed photos->head and albums.head directly.
    // Both are private in the uploaded class definitions, so these
    // calculations are intentionally pending integration.

    cout << "\n====================================\n";
    cout << "         PIXVAULT STATISTICS        \n";
    cout << "====================================\n";
    cout << "Total Photos  : " << totalPhotos << endl;
    cout << "Total Albums  : " << totalAlbums << endl;
    cout << "Total Storage : " << totalStorage << " MB\n";
    cout << "====================================\n";
}

// The following methods were declared/called in the user's skeleton
// but have no implementations yet. They are intentionally not defined..
