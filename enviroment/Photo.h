#pragma once
#include <string>
using namespace std;

class Photo {
public:
    int id;
    string name, path, date;
    double size;
    string tags;

    Photo(int id = 0, string name = "", string path = "",
          string date = "", double size = 0, string tags = "");
};
