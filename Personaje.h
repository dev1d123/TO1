#ifndef PERSONAJE_H
#define PERSONAJE_H

#include <string>
#include <vector>
#include "Item.h"
#include "Equipment.h"
#include "Power.h"

struct Attributes {
    int fuerza;
    int agilidad;
    int inteligencia;
    Attributes(int f=0,int a=0,int i=0);
};

class Personaje {
private:
    std::string nombre;
    int vidaMax;
    double velocidad;
    bool vivo;
    char tipoCodigo;
    int calcularDamageBase() const;
    void aplicarDebuffsTurno();

protected:
    Attributes atributos;
    Equipment equipo;
    std::vector<Item> inventario;
    std::vector<Power> poderes;
    int vidaActual;
    int manaActual;
    int oro;
    std::vector<std::pair<std::string,int>> debuffs;
    std::vector<std::pair<std::string,int>> buffs;
    void modificarAtributo(const std::string& cual, int delta);

public:
    Personaje(const std::string& nombre_, int vidaMax_, double velocidad_, bool vivo_, char tipoCodigo_,
              const Attributes& attr = Attributes(), int oro_ = 100);
    virtual ~Personaje();

    // getters / setters
    std::string getNombre() const;
    void setNombre(const std::string& n);

    int getVidaActual() const;
    void setVidaActual(int v);

    int getVidaMax() const;
    void setVidaMax(int v);

    int getManaActual() const;
    void setManaActual(int m);

    int getOro() const;
    void setOro(int o);

    Attributes getAtributos() const;
    void setAtributos(const Attributes& a);

    Equipment getEquipo() const;
    void setEquipo(const Equipment& e);

    std::vector<Item> getInventario() const;
    bool estaVivo() const;

    // acciones
    void recibirDanio(int dmg);
    void curar(int amount);
    bool comprarItem(const Item& it);
    bool comprarEquipo(const Equipment& eq);

    virtual std::string statusLine() const;
    virtual void atacar(Personaje &target);
    virtual void usarPoder(int idx, Personaje &target);
    virtual void usarItem(int idx, Personaje &target);
    virtual void turnoInicio();
    virtual std::string shortStatus() const;
    void listarPoderes() const;
    void listarInventario() const;
    virtual void inicializarClase();
};

#endif

