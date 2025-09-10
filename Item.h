#ifndef ITEM_H
#define ITEM_H
#include <string>

enum class ItemType { BUFF, DEBUFF, HEAL, MANA };

struct Item {
    std::string name;
    ItemType type;
    int magnitude;
    int cost;
    Item(const std::string& n="", ItemType t=ItemType::BUFF, int m=0, int c=0);
};

#endif

