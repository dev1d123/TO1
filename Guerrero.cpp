#include "Guerrero.h"
#include <iostream>

using namespace std;

Guerrero::Guerrero(const std::string& nombre) : Personaje(nombre, 120, 1.0, true, 'G', Attributes(8,4,2), 120) {
    inicializarClase();
}

void Guerrero::inicializarClase() {
    poderes.clear();
    poderes.push_back(Power("Cuchillada Fuerte", PowerType::DAMAGE, 5, 18, "Un golpe potente que atraviesa armaduras"));
    poderes.push_back(Power("Grito de Guerra", PowerType::BUFF_SELF, 8, 3, "Aumenta Fuerza temporalmente"));
    poderes.push_back(Power("Tajo Retumbante", PowerType::MIXED, 12, 12, "Daño y ligera curación"));
}

void Guerrero::atacar(Personaje &target) {
    int base = 8 + getAtributos().fuerza * 2;
    int vari = rand() % 5 - 1;
    int dmg = base + vari;
    cout << getNombre() << " (Guerrero) propina un tajo por " << dmg << " de daño.\n";
    target.recibirDanio(dmg);
}

