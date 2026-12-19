#include "ImportQueue.h"

Queue<ImportRequest> importQueue;
Queue<int> usedPhotoIDs;


void importMultiPhotos() {

    int number;
    string path;
    string name;
   


    cout << "How many photos? ";
    cin >> number;

    if (number <= 0) {
        cout << "Invalid number!" << endl;
        return;
    }

    for (int i = 0; i < number; i++) {

        cout << "Enter photo name: ";
        getline(cin >> ws, name);

        cout << "Enter photo path " << i + 1 << ": ";
        getline(cin >> ws, path);

    ImportRequest p(name, path);
        importQueue.enqueue(p);

    }

       cout << "Photos added successfully!" << endl;
}

void displayPendingImports() {

    if (importQueue.isEmpty()) {
        cout << "No pending imports!"<<endl;
        return;
    }
    Queue<ImportRequest> temp;

    cout << "Pending Imports:"<<endl;

    int count = 1;

    while (!importQueue.isEmpty()) {

      ImportRequest p = importQueue.dequeue();

        cout << count << ". " << p.name << endl;

        temp.enqueue(p);    //علشان اقدر احافظ على الداتا و متضيعش مني

        count++;
    }

    while (!temp.isEmpty()) {
        importQueue.enqueue(temp.dequeue());
    }

    cout << "Total pending: "<< importQueue.getSize() << endl;


}void processImportQueue() {

    if (importQueue.isEmpty()) {
        cout << "No photos to import!" << endl;
        return;
    }

    int successful = 0;
    int failed = 0;

    cout << "Processing import queue..." << endl;

    while (!importQueue.isEmpty()) {

        ImportRequest p = importQueue.dequeue();

        int id;
        string date, tags;
        double size;

        cout << "Photo: " << p.name << endl;
        cout << "Path: " << p.path << endl;

        cout << "Enter Photo ID: ";
        cin >> id;

        bool duplicate = false;
        
    Queue<int> tempIDs;

    while (!usedPhotoIDs.isEmpty()) {

    int currentID = usedPhotoIDs.dequeue();

    if (currentID == id) {
        duplicate = true;
    }

    tempIDs.enqueue(currentID);
}

while (!tempIDs.isEmpty()) {
    usedPhotoIDs.enqueue(tempIDs.dequeue());
}

if (duplicate) {
  cout << endl;

cout << " ERROR! ID already exists! " << endl;
cout << endl;
    failed++;
    continue;
}

        cout << "Enter Photo Date (YYYY-MM-DD): ";
        cin >> date;

        cout << "Enter Photo Size (MB): ";
        cin >> size;

        cout << "Enter Tags: ";
        cin >> tags;

        if (p.name.empty() || p.path.empty() ||
            date.empty() || size <= 0) {

            cout << "Failed: Invalid photo data!" << endl;
            failed++;
            continue;
        }

        Photo photo(id, p.name, p.path, date, size, tags);
        usedPhotoIDs.enqueue(id);

        cout << p.name << " -> Imported successfully!" << endl;
        successful++;
    }

    cout << endl;
    cout << "Successfully imported: " << successful << endl;
    cout << "Failed: " << failed << endl;
    cout << "Pending: " << importQueue.getSize() << endl;
}
void bulkImportMenu() {

    int choice;

    do {

        cout<<endl;
        cout << "========== PIXVAULT - BULK IMPORT =========="<<endl;

        cout << "1. Add Photos to Import Queue"<<endl;
        cout << "2. View Pending Imports"<<endl;
        cout << "3. Process Import Queue"<<endl;
        cout << "0. Back"<<endl;
        cout<<endl;
        cout << "Enter choice: ";
        cin >> choice;

       if (choice == 1) {

    importMultiPhotos();

}
else if (choice == 2) {

    displayPendingImports();

}
else if (choice == 3) {

    processImportQueue();

}
else if (choice == 0) {

    cout << "Returning to main menu..."<<endl;

}
else {

    cout << "Invalid choice!"<<endl;

}
    } while (choice != 0);
}

