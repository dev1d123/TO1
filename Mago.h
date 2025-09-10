#ifndef MAGO_H
#define MAGO_H

#include "Personaje.h"

class Mago : public Personaje {
public:
    Mago(const std::string& nombre);
    void inicializarClase() override;
    void atacar(Personaje &target) override;
};

#endif

