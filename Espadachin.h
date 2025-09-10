#ifndef ESPADACHIN_H
#define ESPADACHIN_H

#include "Personaje.h"

class Espadachin : public Personaje {
public:
    Espadachin(const std::string& nombre);
    void inicializarClase() override;
    void atacar(Personaje &target) override;
};

#endif

