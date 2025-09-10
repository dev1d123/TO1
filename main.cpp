#include <bits/stdc++.h>
#include "Utils.h"
#include "Shop.h"
#include "Guerrero.h"
#include "Espadachin.h"
#include "Mago.h"

using namespace std;

int main() {

    cout << ANS_GREEN << "=== JUEGO POR TURNOS (Con POO) ===\n" << ANS_RESET;

    // CREACION DE PERSONAJES
    cout << "Jugador 1, escribe el nombre de tu personaje: ";
    string n1; getline(cin, n1);
    if (n1.empty()) getline(cin, n1);

    cout << "Elige clase (1) Guerrero (2) Espadachin (3) Mago: ";
    int c1 = pedirEntero(1,3);
    Personaje *p1;
    if (c1 == 1) p1 = new Guerrero(n1);
    else if (c1 == 2) p1 = new Espadachin(n1);
    else p1 = new Mago(n1);

    cout << "\nJugador 2, escribe el nombre de tu personaje: ";
    string n2; getline(cin, n2);
    if (n2.empty()) getline(cin, n2);

    cout << "Elige clase (1) Guerrero (2) Espadachin (3) Mago: ";
    int c2 = pedirEntero(1,3);
    Personaje *p2;
    if (c2 == 1) p2 = new Guerrero(n2);
    else if (c2 == 2) p2 = new Espadachin(n2);
    else p2 = new Mago(n2);

    // FASE DE COMPRA
    vector<Item> items = shopItems();
    vector<Equipment> equips = shopEquip();

    for (int turno = 1; turno <= 2; ++turno) {
        Personaje *current = (turno == 1 ? p1 : p2);
        bool finCompra = false;

        while (!finCompra) {
            cls();
            cout << ANS_CYAN << "=== TIENDA ===" << ANS_RESET << "\n";
            cout << "Turno de " << current->getNombre()
                 << " | Oro: " << ANS_YELLOW << current->getOro() << ANS_RESET << "\n\n";

            cout << "1) Comprar item\n";
            cout << "2) Comprar equipo\n";
            cout << "3) Ver inventario\n";
            cout << "4) Terminar compra\n";
            cout << "Elige una opción: ";
            int op = pedirEntero(1,4);

            if (op == 1) {
                cls();
                cout << ANS_CYAN << "--- OBJETOS DISPONIBLES ---" << ANS_RESET << "\n";
                for (size_t i=0;i<items.size();++i) {
                    cout << i << ") " << items[i].name << " - Precio: " << items[i].cost << "\n";
                }
                cout << "-1) Cancelar\n\n";
                cout << "Oro actual: " << current->getOro() << "\n";
                cout << "Selecciona objeto a comprar: ";
                int idx;
                if (!(cin >> idx)) { cin.clear(); string tmp; getline(cin,tmp); idx=-1; }
                if (idx >=0 && idx < (int)items.size()) {
                    if (current->comprarItem(items[idx])) cout << "Compraste " << items[idx].name << "!\n";
                    else cout << "No tienes suficiente oro.\n";
                }
                cout << "Presiona Enter para continuar...";
                string tmp; getline(cin,tmp); getline(cin,tmp);
            }
            else if (op == 2) {
                cls();
                cout << ANS_CYAN << "--- EQUIPOS DISPONIBLES ---" << ANS_RESET << "\n";
                for (size_t i=0;i<equips.size();++i) {
                    cout << i << ") " << equips[i].name << " (ARM+" << equips[i].armor << ") - Precio: " << equips[i].cost << "\n";
                }
                cout << "-1) Cancelar\n\n";
                cout << "Oro actual: " << current->getOro() << "\n";
                cout << "Selecciona equipo a comprar: ";
                int idx;
                if (!(cin >> idx)) { cin.clear(); string tmp; getline(cin,tmp); idx=-1; }
                if (idx >=0 && idx < (int)equips.size()) {
                    if (current->comprarEquipo(equips[idx])) cout << "Equipaste " << equips[idx].name << "!\n";
                    else cout << "No tienes suficiente oro.\n";
                }
                cout << "Presiona Enter para continuar...";
                string tmp; getline(cin,tmp); getline(cin,tmp);
            }
            else if (op == 3) {
                cls();
                cout << ANS_CYAN << "--- INVENTARIO ---" << ANS_RESET << "\n";
                current->listarInventario();
                cout << "\nPresiona Enter para continuar...";
                string tmp; getline(cin,tmp); getline(cin,tmp);
            }
            else finCompra = true;
        }
    }

    // combate
    string dummy; getline(cin, dummy);
    int turnoJugador = 1;
    while (p1->estaVivo() && p2->estaVivo()) {
        cls();
        printHUD(*p1, *p2, turnoJugador);
        Personaje *actual = (turnoJugador == 1 ? p1 : p2);
        Personaje *enemigo = (turnoJugador == 1 ? p2 : p1);

        actual->turnoInicio();

        cout << "\nTurno de " << ANS_YELLOW << actual->getNombre() << ANS_RESET << "\n";
        cout << "Acciones:\n1) Atacar\n2) Poder\n3) Objeto\n4) Rendirse\nElige opción: ";
        int op = pedirEntero(1,4);
        if (op == 1) {
            actual->atacar(*enemigo);
        } else if (op == 2) {
            cout << "Poderes disponibles:\n";
            actual->listarPoderes();
            cout << "Elige índice de poder o -1 para cancelar: ";
            int idx; if (!(cin >> idx)) { cin.clear(); string tmp; getline(cin,tmp); idx=-1; }
            if (idx >= 0) actual->usarPoder(idx, *enemigo);
        } else if (op == 3) {
            cout << "Inventario:\n";
            actual->listarInventario();
            cout << "Elige índice de ítem a usar o -1 para cancelar: ";
            int idx; if (!(cin >> idx)) { cin.clear(); string tmp; getline(cin,tmp); idx=-1; }
            if (idx >= 0) actual->usarItem(idx, *enemigo);
        } else {
            cout << actual->getNombre() << " se rinde. ¡Fin del juego!\n";
            if (turnoJugador == 1) p1->setVidaActual(0);
            else p2->setVidaActual(0);
            break;
        }

        cout << "\nEstado tras acción:\n";
        cout << p1->statusLine() << "\n" << p2->statusLine() << "\n";

        cout << "\nPresiona Enter para continuar...";
        getline(cin, dummy); getline(cin, dummy);
        turnoJugador = (turnoJugador == 1 ? 2 : 1);
    }

    cls();
    if (p1->estaVivo() && !p2->estaVivo()) {
        cout << ANS_GREEN << p1->getNombre() << " ha ganado!\n" << ANS_RESET;
    } else if (!p1->estaVivo() && p2->estaVivo()) {
        cout << ANS_GREEN << p2->getNombre() << " ha ganado!\n" << ANS_RESET;
    } else {
        cout << ANS_RED << "Empate.\n" << ANS_RESET;
    }

    delete p1; delete p2;
    return 0;
}

