//Clase que define los atributos y métodos de un "Pipis" (nodo para el grafo).
//Las funcionalidades de esta clase son: Agregar un vecino a la lista de 'amigos', cambiar y
//obtener su nombre y lista de vecinos, obtener su posición 'x' y 'y', obtener su estado de visitado,
//cambiar su estado de visitado y como se imprime en consola.
//Creadores: Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once

#include <string>
#include <iostream>
#include "List.h"
#include "LinkedList.h"
#include "Pair.h"

using std::string;

class Pipis {
public:
    string nombre;
    int x;
    int y;
    int amigosMax;
    List<Pair<string, double>>* amigos;
    bool visitado;

    Pipis(string nombre, int y, int x, int amigosMax) {
        this->nombre = nombre;
        this->y = y;
        this->x = x;
        this->amigosMax = amigosMax;
        visitado = false;
        amigos = new LinkedList<Pair<string, double>>();
    }

    Pipis() {

    }

    ~Pipis() {
        //clear();
        //amigos->clear();
        //delete amigos;
    }

    void agregarAmigo(string nombre, double distancia) {
        if (amigos->getSize() < amigosMax) {
            Pair<string, double> amigo(nombre, distancia);
            amigos->append(amigo);
        }
    }

    List<Pair<string, double>>* getAmigos() {
        return amigos;
    }

    void setAmigos(List<Pair<string, double>>* amigos) {
        this->amigos = amigos;
    }

    string getNombre() {
        return nombre;
    }

    void setNombre(string nombre) {
        this->nombre = nombre;
    }

    float getX() {
        return x;
    }

    float getY() {
        return y;
    }

    void clear() {
        nombre = "Nada";
        x = 0;
        y = 0;
    }

    void visitar() {
        visitado = true;
    }

    void desVisitar() {
        visitado = false;
    }

    bool getVisitado() {
        return visitado;
    }

    friend ostream& operator<<(ostream& os, const Pipis& b) {
	os << "(" << b.nombre << ", x: " << b.x << ", y: " << b.y << ")";
	return os;
}
};