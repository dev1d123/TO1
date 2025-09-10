
#ifndef UTILS_H
#define UTILS_H

#include <string>
#include "Personaje.h" // forward include for HUD

// ANSI colors
extern const std::string ANS_RESET;
extern const std::string ANS_WHITE;
extern const std::string ANS_YELLOW;
extern const std::string ANS_RED;
extern const std::string ANS_GREEN;
extern const std::string ANS_CYAN;

void cls();
std::string padRight(const std::string &s, int width);
void printHUD(const Personaje &p1, const Personaje &p2, int turnoJugador);
int pedirEntero(int minV, int maxV);

#endif

