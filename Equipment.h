#ifndef EQUIPMENT_H
#define EQUIPMENT_H
#include <string>

struct Equipment {
    std::string name;
    int armor;
    int cost;
    Equipment(const std::string& n="Nada", int a=0, int c=0);
};

#endif

