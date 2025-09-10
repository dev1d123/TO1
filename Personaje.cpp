#include "Personaje.h"
#include <iostream>
#include <sstream>
#include <algorithm>
#include <random>
#include <chrono>

using namespace std;

// RNG local to this translation unit
static std::mt19937 rng((unsigned)chrono::high_resolution_clock::now().time_since_epoch().count());

Attributes::Attributes(int f,int a,int i):fuerza(f),agilidad(a),inteligencia(i){}

Personaje::Personaje(const string& nombre_, int vidaMax_, double velocidad_, bool vivo_, char tipoCodigo_,
              const Attributes& attr, int oro_)
    : nombre(nombre_), vidaMax(vidaMax_), velocidad(velocidad_), vivo(vivo_), tipoCodigo(tipoCodigo_),
      atributos(attr), equipo(Equipment()), inventario(), poderes(), vidaActual(vidaMax_), manaActual(50), oro(oro_)
{}

Personaje::~Personaje() = default;

int Personaje::calcularDamageBase() const {
    int base = 5 + atributos.fuerza * 2;
    return base;
}

void Personaje::aplicarDebuffsTurno() {
    vector<pair<string,int>> next;
    for (auto &d : debuffs) {
        if (d.first == "Quemado") {
            recibirDanio(3);
        }
        int remaining = d.second - 1;
        if (remaining > 0) next.push_back({d.first, remaining});
    }
    debuffs = next;
}

void Personaje::modificarAtributo(const string& cual, int delta) {
    if (cual == "fuerza") atributos.fuerza += delta;
    else if (cual == "agilidad") atributos.agilidad += delta;
    else if (cual == "inteligencia") atributos.inteligencia += delta;

    atributos.fuerza = max(0, atributos.fuerza);
    atributos.agilidad = max(0, atributos.agilidad);
    atributos.inteligencia = max(0, atributos.inteligencia);
}

string Personaje::getNombre() const { return nombre; }
void Personaje::setNombre(const string& n) { nombre = n; }

int Personaje::getVidaActual() const { return vidaActual; }
void Personaje::setVidaActual(int v) { vidaActual = min(v, vidaMax); if (vidaActual <= 0) { vidaActual = 0; vivo = false; } }

int Personaje::getVidaMax() const { return vidaMax; }
void Personaje::setVidaMax(int v) { vidaMax = v; if (vidaActual > vidaMax) vidaActual = vidaMax; }

int Personaje::getManaActual() const { return manaActual; }
void Personaje::setManaActual(int m) { manaActual = max(0, m); }

int Personaje::getOro() const { return oro; }
void Personaje::setOro(int o) { oro = o; }

Attributes Personaje::getAtributos() const { return atributos; }
void Personaje::setAtributos(const Attributes& a) { atributos = a; }

Equipment Personaje::getEquipo() const { return equipo; }
void Personaje::setEquipo(const Equipment& e) { equipo = e; }

vector<Item> Personaje::getInventario() const { return inventario; }

bool Personaje::estaVivo() const { return vivo && vidaActual > 0; }

void Personaje::recibirDanio(int dmg) {
    int reduced = max(0, dmg - equipo.armor);
    vidaActual -= reduced;
    if (vidaActual <= 0) {
        vidaActual = 0;
        vivo = false;
    }
}

void Personaje::curar(int amount) {
    vidaActual = min(vidaMax, vidaActual + amount);
}

bool Personaje::comprarItem(const Item& it) {
    if (oro >= it.cost) {
        oro -= it.cost;
        inventario.push_back(it);
        return true;
    }
    return false;
}
bool Personaje::comprarEquipo(const Equipment& eq) {
    if (oro >= eq.cost) {
        oro -= eq.cost;
        equipo = eq;
        return true;
    }
    return false;
}

string Personaje::statusLine() const {
    ostringstream ss;
    ss << nombre << " HP:" << vidaActual << "/" << vidaMax << " MP:" << manaActual
       << " ARM:" << equipo.armor << " ORO:" << oro;
    return ss.str();
}

void Personaje::atacar(Personaje &target) {
    int base = calcularDamageBase();
    int variacion = uniform_int_distribution<int>(-2, 4)(rng);
    int damage = base + variacion + atributos.agilidad/2;
    if (uniform_int_distribution<int>(1,100)(rng) <= min(30, atributos.agilidad)) {
        damage = int(damage * 1.5);
        cout << "\n  ¡Golpe crítico!\n";
    }
    cout << "\n" << nombre << " ataca a " << target.getNombre() << " causando " << damage << " daño (antes armadura)." << endl;
    target.recibirDanio(damage);
}

void Personaje::usarPoder(int idx, Personaje &target) {
    if (idx < 0 || idx >= (int)poderes.size()) {
        cout << "Poder inválido.\n";
        return;
    }
    Power &p = poderes[idx];
    if (manaActual < p.manaCost) {
        cout << "No tienes suficiente mana.\n";
        return;
    }
    manaActual -= p.manaCost;
    cout << nombre << " usa " << p.name << " -> " << p.desc << "\n";
    switch (p.type) {
        case PowerType::DAMAGE: {
            int dmg = p.magnitude + atributos.inteligencia/2;
            target.recibirDanio(dmg);
            cout << "Causó " << dmg << " daño.\n";
            break;
        }
        case PowerType::HEAL: {
            int heal = p.magnitude + atributos.inteligencia;
            curar(heal);
            cout << "Se curó " << heal << " HP.\n";
            break;
        }
        case PowerType::BUFF_SELF: {
            buffs.push_back({p.name, 3});
            modificarAtributo("fuerza", p.magnitude);
            cout << "Ganó +" << p.magnitude << " Fuerza por 3 turnos.\n";
            break;
        }
        case PowerType::DEBUFF_ENEMY: {
            target.debuffs.push_back({p.name, 3});
            cout << target.getNombre() << " recibe debuff " << p.name << " por 3 turnos.\n";
            break;
        }
        case PowerType::MIXED: {
            int dmg = p.magnitude;
            target.recibirDanio(dmg);
            curar(p.magnitude/2);
            cout << "Causó " << dmg << " daño y curó " << p.magnitude/2 << ".\n";
            break;
        }
    }
}

void Personaje::usarItem(int idx, Personaje &target) {
    if (idx < 0 || idx >= (int)inventario.size()) { cout<<"Ítem inválido.\n"; return; }
    Item it = inventario[idx];
    cout << nombre << " usa " << it.name << ".\n";
    switch (it.type) {
        case ItemType::HEAL:
            curar(it.magnitude);
            cout << "Se curó " << it.magnitude << " HP.\n";
            break;
        case ItemType::MANA:
            manaActual += it.magnitude;
            cout << "Recuperó " << it.magnitude << " MP.\n";
            break;
        case ItemType::BUFF:
            buffs.push_back({it.name, 3});
            modificarAtributo("fuerza", it.magnitude);
            cout << "Recibió buff: +" << it.magnitude << " Fuerza por 3 turnos.\n";
            break;
        case ItemType::DEBUFF:
            target.debuffs.push_back({it.name, 3});
            cout << target.getNombre() << " recibe debuff " << it.name << ".\n";
            break;
    }
    inventario.erase(inventario.begin() + idx);
}

void Personaje::turnoInicio() {
    manaActual = min(100, manaActual + 5 + atributos.inteligencia/5);
    aplicarDebuffsTurno();
    vector<pair<string,int>> nb;
    for (auto &b : buffs) {
        int remaining = b.second - 1;
        if (remaining > 0) nb.push_back({b.first, remaining});
        else {
            if (b.first.find("Fuerza") != string::npos || b.first.find("Banda de Fuerza") != string::npos) modificarAtributo("fuerza", -3);
        }
    }
    buffs = nb;
}

string Personaje::shortStatus() const {
    ostringstream ss;
    ss << getNombre() << " HP:" << getVidaActual() << "/" << getVidaMax() << " MP:" << getManaActual();
    return ss.str();
}

void Personaje::listarPoderes() const {
    for (size_t i=0;i<poderes.size();++i) {
        cout << i << ") " << poderes[i].name << " (MP " << poderes[i].manaCost << ") - " << poderes[i].desc << "\n";
    }
}
void Personaje::listarInventario() const {
    for (size_t i=0;i<inventario.size();++i) {
        cout << i << ") " << inventario[i].name << " - ";
        switch (inventario[i].type) {
            case ItemType::HEAL: cout << "Cura " << inventario[i].magnitude; break;
            case ItemType::MANA: cout << "Restaura mana " << inventario[i].magnitude; break;
            case ItemType::BUFF: cout << "Buff +" << inventario[i].magnitude; break;
            case ItemType::DEBUFF: cout << "Debuff -" << inventario[i].magnitude; break;
        }
        cout << " (Costo " << inventario[i].cost << " oro si lo compras)\n";
    }
}

void Personaje::inicializarClase() {
    poderes.push_back(Power("Golpe Básico", PowerType::DAMAGE, 0, 6, "Un golpe simple"));
}

