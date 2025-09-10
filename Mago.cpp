#include "Mago.h"
#include <iostream>

using namespace std;

Mago::Mago(const std::string& nombre) : Personaje(nombre, 80, 1.0, true, 'M', Attributes(2,4,10), 120) {
    inicializarClase();
}

void Mago::inicializarClase() {
    poderes.clear();
    poderes.push_back(Power("Bola de Fuego", PowerType::DAMAGE, 6, 20, "Explosión de fuego (daño directo)"));
    poderes.push_back(Power("Curación Arcana", PowerType::HEAL, 6, 18, "Restaura HP con energía mágica"));
    poderes.push_back(Power("Maleficio", PowerType::DEBUFF_ENEMY, 8, 0, "Inflige veneno (Quemado)"));
}

void Mago::atacar(Personaje &target) {
    int dmg = 4 + getAtributos().inteligencia;
    cout << getNombre() << " (Mago) lanza un ataque arcano por " << dmg << " daño.\n";
    target.recibirDanio(dmg);
}

