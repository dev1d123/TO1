#include "Espadachin.h"
#include <iostream>

using namespace std;

Espadachin::Espadachin(const std::string& nombre) : Personaje(nombre, 95, 1.5, true, 'E', Attributes(5,9,3), 120) {
    inicializarClase();
}

void Espadachin::inicializarClase() {
    poderes.clear();
    poderes.push_back(Power("Estocada Rápida", PowerType::DAMAGE, 4, 14, "Rápido y preciso"));
    poderes.push_back(Power("Danza de Acero", PowerType::BUFF_SELF, 6, 2, "Aumenta Agilidad"));
    poderes.push_back(Power("Ceguera", PowerType::DEBUFF_ENEMY, 8, 0, "Reduce precisión del enemigo"));
}

void Espadachin::atacar(Personaje &target) {
    int base = 6 + getAtributos().agilidad * 2;
    int dmg = base + (rand() % 7 - 3);
    cout << getNombre() << " (Espadachín) ataca con destreza por " << dmg << " de daño.\n";
    target.recibirDanio(dmg);
    if ((rand() % 100) < 20) {
        cout << "  ¡Ataque extra por agilidad!\n";
        target.recibirDanio(dmg/2);
    }
}

