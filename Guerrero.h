#ifndef GUERRERO_H
#define GUERRERO_H

#include "Personaje.h"

class Guerrero : public Personaje {
public:
    Guerrero(const std::string& nombre);
    void inicializarClase() override;
    void atacar(Personaje &target) override;
};

#endif

