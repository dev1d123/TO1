#ifndef POWER_H
#define POWER_H
#include <string>

enum class PowerType { DAMAGE, HEAL, BUFF_SELF, DEBUFF_ENEMY, MIXED };

struct Power {
    std::string name;
    PowerType type;
    int manaCost;
    int magnitude;
    std::string desc;
    Power(const std::string& n="", PowerType t=PowerType::DAMAGE,
          int mCost=0, int mag=0, const std::string& d="");
};

#endif

