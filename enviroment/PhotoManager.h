#pragma once
#include "PhotoList.h"
#include "DateBST.h"
#include "AlbumManager.h"
#include "UndoRedoManager.h"
#include "ImportQueue.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>
using namespace std;

class PhotoManager {
private:
    PhotoList photos;
    DateBST bst;
    // Each AlbumManager owns raw linked-list nodes; unique_ptr avoids unsafe copies.
    vector<unique_ptr<AlbumManager<int>>> albums;
    UndoRedoManager history;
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
