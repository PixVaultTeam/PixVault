#pragma once
#include "PhotoList.h"
#include "DateBST.h"
#include "AlbumManager.h"
#include "UndoRedoManager.h"
#include "ImportQueue.h"
#include <iostream>
#include <string>
using namespace std;

class PhotoManager {
private:
    PhotoList photos;
    DateBST bst;
    AlbumManager<int> albums;
    UndoRedoManager history;
    // ImportQueue in the uploaded project is a set of global functions/queues,
    // not a class. Integration will be addressed in the next editing step..
public:
    PhotoManager();
    void addPhoto();
    bool addPhoto(int index, const Photo& p);
    void deletePhoto();
    void updatePhoto();
    void searchPhotos();
    void displayStatistics();
    void sortPhotos();
    void manageAlbums();
    void bulkImportMenu();
    void undo();
    void redo();
};
