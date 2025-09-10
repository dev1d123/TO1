#include "Utils.h"
#include <iostream>
#include <sstream>
#include <limits>

using namespace std;

const string ANS_RESET = "\033[0m";
const string ANS_WHITE = "\033[37m";
const string ANS_YELLOW = "\033[33m";
const string ANS_RED = "\033[31m";
const string ANS_GREEN = "\033[32m";
const string ANS_CYAN = "\033[36m";

void cls() {
    // Clear screen compatible with most terminals
    cout << "\033[2J\033[H";
}

std::string padRight(const std::string &s, int width) {
    if ((int)s.size() >= width) return s.substr(0, width);
    return s + std::string(width - (int)s.size(), ' ');
}

void printHUD(const Personaje &p1, const Personaje &p2, int turnoJugador) {
    const int W = 40;
    string left = p1.shortStatus();
    string right = p2.shortStatus();
    string leftColor = ANS_WHITE;
    string rightColor = ANS_WHITE;
    if (turnoJugador == 1) leftColor = ANS_YELLOW;
    else rightColor = ANS_YELLOW;

    cout << leftColor << padRight(left, W) << ANS_RESET;
    cout << "  ";
    cout << rightColor << padRight(right, W) << ANS_RESET << "\n";

    auto a1 = p1.getAtributos();
    auto a2 = p2.getAtributos();
    string la = "F:" + to_string(a1.fuerza) + " A:" + to_string(a1.agilidad) + " I:" + to_string(a1.inteligencia);
    string ra = "F:" + to_string(a2.fuerza) + " A:" + to_string(a2.agilidad) + " I:" + to_string(a2.inteligencia);
    cout << padRight(la, W) << "  " << padRight(ra, W) << "\n";
    cout << string(W*2 + 2, '-') << "\n";
}

int pedirEntero(int minV, int maxV) {
    int x;
    while (true) {
        if (!(cin >> x)) {
            cin.clear();
            string dummy;
            getline(cin, dummy);
            cout << "Entrada inválida. Intenta de nuevo: ";
            continue;
        }
        if (x < minV || x > maxV) {
            cout << "Número fuera de rango. Intenta de nuevo: ";
            continue;
        }
        return x;
    }
}

