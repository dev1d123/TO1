#include "Power.h"

Power::Power(const std::string& n, PowerType t, int mCost, int mag, const std::string& d)
    : name(n), type(t), manaCost(mCost), magnitude(mag), desc(d) {}

