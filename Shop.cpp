#include "Shop.h"

std::vector<Item> shopItems() {
    return {
        Item("Poción Pequeña", ItemType::HEAL, 20, 25),
        Item("Poción Grande", ItemType::HEAL, 50, 60),
        Item("Pergamino de Mana", ItemType::MANA, 30, 30),
        Item("Banda de Fuerza", ItemType::BUFF, 3, 40),
        Item("Bomba Tóxica", ItemType::DEBUFF, 0, 35)
    };
}

std::vector<Equipment> shopEquip() {
    return {
        Equipment("Ropas", 0, 0),
        Equipment("Cota de Cuero", 2, 30),
        Equipment("Armadura de Hierro", 5, 70),
        Equipment("Manto Arcano", 1, 60)
    };
}

