#include "Photo.h"

Photo::Photo(int id, std::string name, std::string path,
             std::string date, double size, std::string tags)
    : id(id), name(name), path(path), date(date), size(size), tags(tags) {}
