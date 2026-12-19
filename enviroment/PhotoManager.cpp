#include "PhotoManager.h"
#include "Action.h"
#include <limits>
using namespace std;

namespace {
    void discardLine() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    bool readInt(const string& prompt, int& value) {
        cout << prompt;
        if (cin >> value) return true;
        discardLine();
        cout << "Invalid number!\n";
        return false;
    }
    bool readDouble(const string& prompt, double& value) {
        cout << prompt;
        if (cin >> value) return true;
        discardLine();
        cout << "Invalid size!\n";
        return false;
    }
    bool readText(const string& prompt, string& value) {
        cout << prompt;
        getline(cin >> ws, value);
        return bool(cin);
    }
    bool validDate(const string& date) {
        if (date.size() != 10 || date[4] != '-' || date[7] != '-') return false;
        for (int i = 0; i < 10; ++i)
            if (i != 4 && i != 7 && (date[i] < '0' || date[i] > '9')) return false;
        int month = (date[5]-'0')*10 + date[6]-'0';
        int day = (date[8]-'0')*10 + date[9]-'0';
        return month >= 1 && month <= 12 && day >= 1 && day <= 31;
    }
    bool readPhoto(Photo& p) {
        return readInt("ID: ", p.id)
            && readText("Name: ", p.name)
            && readText("Path: ", p.path)
            && readText("Date (YYYY-MM-DD): ", p.date)
            && readDouble("Size (MB): ", p.size)
            && readText("Tags: ", p.tags);
    }
}

PhotoManager::PhotoManager() : albums(), history(photos, bst) {}

bool PhotoManager::addPhoto(int index, const Photo& p) {
    if (photos.searchByID(p.id)) {
        cout << "Photo ID already exists!\n";
        return false;
    }
    if (p.id <= 0 || p.name.empty() || p.path.empty() ||
        !validDate(p.date) || p.size <= 0 || index < 0 || index > photos.getSize()) {
        cout << "Invalid photo data!\n";
        return false;
    }
    if (!photos.addPhoto(index, p)) return false;
    bst.insertIntoBST(&photos.searchByID(p.id)->data);
    Action a{};
    a.type = ADD;
    a.after = p;
    a.index = index;
    history.pushUndo(a);
    return true;
}

void PhotoManager::addPhoto() {
    Photo p;
    if (!readPhoto(p)) return;
    if (addPhoto(photos.getSize(), p)) cout << "Photo added successfully!\n";
}

void PhotoManager::deletePhoto() {
    int id;
    if (!readInt("Photo ID to delete: ", id)) return;
    PhotoNode* node = photos.searchByID(id);
    if (!node) { cout << "Photo not found!\n"; return; }
    Action a{};
    a.type = DELETE;
    a.before = node->data;
    a.index = photos.getPhotoIndex(id);
    if (!bst.deleteFromBST(a.before.date, id)) {
        cout << "Date index error; photo not deleted.\n";
        return;
    }
    if (!photos.deletePhoto(id)) {
        bst.insertIntoBST(&node->data);
        return;
    }
    for (auto& album : albums)
        if (album->containsPhoto(id)) album->removeAlbumPhoto(id);
    history.pushUndo(a);
    cout << "Photo deleted successfully!\n";
}

void PhotoManager::updatePhoto() {
    int id;
    if (!readInt("Photo ID to update: ", id)) return;
    PhotoNode* node = photos.searchByID(id);
    if (!node) { cout << "Photo not found!\n"; return; }
    Photo updated = node->data;
    cout << "Enter replacement data (ID stays unchanged):\n";
    if (!readText("Name: ", updated.name) ||
        !readText("Path: ", updated.path) ||
        !readText("Date (YYYY-MM-DD): ", updated.date) ||
        !readDouble("Size (MB): ", updated.size) ||
        !readText("Tags: ", updated.tags)) return;
    if (updated.name.empty() || updated.path.empty() ||
        !validDate(updated.date) || updated.size <= 0) {
        cout << "Invalid photo data!\n";
        return;
    }
    Action a{};
    a.type = UPDATE;
    a.before = node->data;
    a.after = updated;
    a.index = photos.getPhotoIndex(id);
    if (!bst.deleteFromBST(a.before.date, id)) {
        cout << "Date index error; update cancelled.\n";
        return;
    }
    if (!photos.updatePhoto(id, updated)) {
        bst.insertIntoBST(&node->data);
        return;
    }
    bst.insertIntoBST(&node->data);
    history.pushUndo(a);
    cout << "Photo updated successfully!\n";
}

void PhotoManager::searchPhotos() {
    int choice;
    if (!readInt("Search: 1-ID  2-Date  3-Date range: ", choice)) return;
    if (choice == 1) {
        int id;
        if (!readInt("ID: ", id)) return;
        PhotoNode* node = photos.searchByID(id);
        if (node) photos.printPhoto(node->data);
        else cout << "Photo not found!\n";
    } else if (choice == 2) {
        string date;
        if (!readText("Date (YYYY-MM-DD): ", date)) return;
        if (!bst.searchByDate(date)) cout << "No photos found.\n";
    } else if (choice == 3) {
        string from, to;
        if (!readText("From (YYYY-MM-DD): ", from) ||
            !readText("To (YYYY-MM-DD): ", to)) return;
        if (from > to) { cout << "Invalid date range.\n"; return; }
        if (!bst.searchByRange(from, to)) cout << "No photos found.\n";
    } else cout << "Invalid choice!\n";
}

void PhotoManager::sortPhotos() {
    if (photos.getSize() == 0) { cout << "No photos to display.\n"; return; }
    bst.displaySortedByDate();
}

void PhotoManager::displayStatistics() {
    cout << "\n========== PIXVAULT STATISTICS ==========\n";
    cout << "Total Photos  : " << photos.getSize() << '\n';
    cout << "Total Albums  : " << albums.size() << '\n';
    cout << "Total Storage : " << photos.getTotalStorage() << " MB\n";
}

void PhotoManager::manageAlbums() {
    int choice = -1;
    while (choice != 0) {
        if (!readInt("\nAlbums: 1-Create 2-List 3-Add photo 4-Remove photo 5-Rename 6-Delete 0-Back: ", choice)) return;
        if (choice == 0) break;
        if (choice == 1) {
            string name;
            if (!readText("Album name: ", name) || name.empty()) continue;
            albums.emplace_back(new AlbumManager<int>(name));
            cout << "Album created at index " << albums.size() << '\n';
            continue;
        }
        if (choice == 2) {
            for (size_t i = 0; i < albums.size(); ++i) {
                cout << "Album " << i + 1 << " (" << albums[i]->getName() << "): ";
                albums[i]->displayAlbum();
                cout << '\n';
            }
            continue;
        }
        if (choice < 3 || choice > 6) { cout << "Invalid choice!\n"; continue; }
        int index;
        if (!readInt("Album number: ", index)) continue;
        if (index < 1 || index > static_cast<int>(albums.size())) {
            cout << "Album not found!\n"; continue;
        }
        auto& album = albums[index - 1];
        if (choice == 6) {
            albums.erase(albums.begin() + index - 1);
            cout << "Album deleted.\n";
        } else if (choice == 5) {
            string name;
            if (readText("New name: ", name) && !name.empty()) album->renameAlbum(name);
        } else {
            int id;
            if (!readInt("Photo ID: ", id)) continue;
            if (choice == 3) {
                if (!photos.searchByID(id)) { cout << "Photo not found!\n"; continue; }
                album->insertPhoto(id);
            } else album->removeAlbumPhoto(id);
        }
    }
}

void PhotoManager::bulkImportMenu() {
    int choice = -1;
    while (choice != 0) {
        if (!readInt("\nBulk Import: 1-Queue photos 2-View queue 3-Process queue 0-Back: ", choice)) return;
        if (choice == 1) importMultiPhotos();
        else if (choice == 2) displayPendingImports();
        else if (choice == 3) {
            int ok = 0, failed = 0;
            while (!importQueue.isEmpty()) {
                ImportRequest req = importQueue.dequeue();
                Photo p;
                p.name = req.name;
                p.path = req.path;
                cout << "Importing: " << p.name << '\n';
                if (!readInt("ID: ", p.id) ||
                    !readText("Date (YYYY-MM-DD): ", p.date) ||
                    !readDouble("Size (MB): ", p.size) ||
                    !readText("Tags: ", p.tags)) { ++failed; break; }
                if (addPhoto(photos.getSize(), p)) ++ok;
                else ++failed;
            }
            cout << "Imported: " << ok << "  Failed: " << failed << '\n';
        } else if (choice != 0) cout << "Invalid choice!\n";
    }
}

void PhotoManager::undo() { history.undoLastAction(); }
void PhotoManager::redo() { history.redoLastAction(); }
