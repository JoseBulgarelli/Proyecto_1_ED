//Archivo principal del proyecto.
//Contiene las funciones para los distintos algoritmos de búsqueda de grafos.
//Tiene funciones para la creación de los grafos en pantalla con SFML.
//Creadores: Jose Alberto Bulgarelli e Ignacio Castillo

#include <iostream>
#include <stdexcept>
#include <string>
#include <cmath>
#include <SFML/Graphics.hpp> //bichillo, este archivo no se puede abrir, el archivo SFML/Graphics.hpp, por aquello
#include "List.h"
#include "Pair.h"
#include "LinkedList.h"
#include "Stack.h"
#include "LinkedStack.h"
#include "Queue.h"
#include "LinkedQueue.h"
#include "Matriz.h"
#include "MinHeap.h"
#include "Pipis.h"

using std::string;
using std::cout;
using std::endl;
using std::runtime_error;
using std::srand;
using std::rand;
using std::time;
using std::to_string;
using std::sqrt;
using std::abs;
using std::floor;

void desvisitarTodos(List<Pipis>* escandalosos) {
    for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
        Pipis temp = escandalosos->getElement();
        temp.desVisitar();
        escandalosos->setElement(temp);
    }
}

List<Pair<Pipis, Pipis>>* busquedaEnProfundidad(Pipis nodoActual, List<Pipis>* escandalosos) {
    List<string>* visitados = new LinkedList<string>();
    Stack<Pipis>* pila = new LinkedStack<Pipis>();
    List<Pair<Pipis, Pipis>>* ordenBusquedaEnProfundidad = new LinkedList<Pair<Pipis, Pipis>>();
    string siguienteVisita;
    bool yaExiste = false;
    bool ultimoCiclo = false;
    nodoActual.visitar();
    for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
        if (escandalosos->getElement().getNombre() == nodoActual.getNombre()) {
            escandalosos->setElement(nodoActual);
            break;
        }
    }
    Pipis nodoViejo = nodoActual;
    Pair<Pipis, Pipis> pair(nodoActual, nodoActual);
    escandalosos->goToStart();
    ordenBusquedaEnProfundidad->append(pair);
    visitados->append(nodoActual.getNombre());
    nodoActual.amigos->goToStart();
    pila->push(nodoActual);
    while (visitados->getSize() != escandalosos->getSize() && pila->getSize() >= 0 && !ultimoCiclo) {
        if (pila->isEmpty()) {
            ultimoCiclo = true;
        }
        if (nodoActual.amigos->getSize() != 0) {
            if (!nodoActual.amigos->atEnd()) {
                siguienteVisita = nodoActual.amigos->getElement().key;
            }
            else {
                siguienteVisita = "Vacio";
            }
        }
        else {
            siguienteVisita = "Vacio";
        }
        for (visitados->goToStart(); !visitados->atEnd(); visitados->next()) {
            if (visitados->getElement() == siguienteVisita) {
                yaExiste = true;
                break;
            }
        }
        if (!yaExiste && !nodoActual.amigos->atEnd()) {
            for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                if (escandalosos->getElement().getNombre() == siguienteVisita) {
                    nodoActual = escandalosos->getElement();
                    nodoActual.visitar();
                    nodoActual.amigos->goToStart();
                    escandalosos->setElement(nodoActual);
                    visitados->append(nodoActual.getNombre());
                    pila->push(nodoActual);
                    pair.key = nodoViejo;
                    pair.value = nodoActual;
                    cout << pair.key << "    " << pair.value << endl;
                    ordenBusquedaEnProfundidad->append(pair);
                    nodoViejo = nodoActual;
                    ultimoCiclo = false;
                }
            }
        }
        else if (!nodoActual.amigos->atEnd() && yaExiste) {
            nodoActual.amigos->next();
            ultimoCiclo = false;
        }
        else if (!pila->isEmpty()) {
            pila->pop();
            if (!pila->isEmpty()) {
                nodoViejo = nodoActual = pila->topValue();
                nodoActual.amigos->goToStart();
            }
        }
        yaExiste = false;
    }
    delete visitados;
    delete pila;
    return ordenBusquedaEnProfundidad;
}

List<Pair<Pipis, Pipis>>* busquedaEnAnchura(Pipis nodoActual, List<Pipis>* escandalosos) {
    List<string>* visitados = new LinkedList<string>();
    Queue<Pipis>* cola = new LinkedQueue<Pipis>();
    List<Pair<Pipis, Pipis>>* ordenBusquedaEnAnchura = new LinkedList<Pair<Pipis, Pipis>>();
    string siguienteVisita;
    bool yaExiste = false;
    bool ultimoCiclo = false;
    nodoActual.visitar();
    for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
        if (escandalosos->getElement().getNombre() == nodoActual.getNombre()) {
            escandalosos->setElement(nodoActual);
            break;
        }
    }
    Pair<Pipis, Pipis> pair(nodoActual, nodoActual);
    escandalosos->goToStart();
    ordenBusquedaEnAnchura->append(pair);
    visitados->append(nodoActual.getNombre());
    cola->enqueue(nodoActual);
    nodoActual.amigos->goToStart();
    while (visitados->getSize() != escandalosos->getSize() && cola->getSize() >= 0 && !ultimoCiclo) {
        if (cola->isEmpty()) {
            ultimoCiclo = true;
        }
        if (nodoActual.amigos->getSize() != 0) {
            if (!nodoActual.amigos->atEnd()) {
                siguienteVisita = nodoActual.amigos->getElement().key;
            }
            else {
                siguienteVisita = "Vacio";
            }
        }
        else {
            siguienteVisita = "Vacio";
        }
        for (visitados->goToStart(); !visitados->atEnd(); visitados->next()) {
            if (visitados->getElement() == siguienteVisita || siguienteVisita == "Vacio") {
                    yaExiste = true;
                    break;
            }
        }
        if (!yaExiste) {
            for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                if (escandalosos->getElement().getNombre() == siguienteVisita) {
                    nodoActual.visitar();
                    Pipis temp = escandalosos->getElement();
                    temp.visitar();
                    escandalosos->setElement(temp);
                    visitados->append(siguienteVisita);
                    cola->enqueue(temp);
                    pair.key = nodoActual;
                    pair.value = temp;
                    ordenBusquedaEnAnchura->append(pair);
                    nodoActual.amigos->next();
                    ultimoCiclo = false;
                }
            }
        }
        else if (!nodoActual.amigos->atEnd() && yaExiste) {
            nodoActual.amigos->next();
            ultimoCiclo = false;
        }
        else if (!cola->isEmpty()) {
            nodoActual = cola->dequeue();
            nodoActual.amigos->goToStart();
        }
        yaExiste = false;
    }
    delete visitados;
    delete cola;
    return ordenBusquedaEnAnchura;
}

List<Pair<Pipis, Pipis>>* algoritmoDePrim(Pipis nodoActual, List<Pipis>* escandalosos) {
    List<Pipis>* nodosVisitados = new LinkedList<Pipis>();
    MinHeap<Pair<double, Pair<string, string>>>* distancias;
    List<Pair<Pipis, Pipis>>* posiblesVisitas = new LinkedList<Pair<Pipis, Pipis>>();
    List<Pair<Pipis, Pipis>>* ordenAlgoritmoDePrim = new LinkedList<Pair<Pipis, Pipis>>();
    desvisitarTodos(escandalosos);
    nodoActual.visitar();
    for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
        if (escandalosos->getElement().getNombre() == nodoActual.getNombre()) {
            escandalosos->setElement(nodoActual);
            break;
        }
    }
    nodoActual.amigos->goToStart();
    nodosVisitados->append(nodoActual);
    bool cicloPrincipal = true;
    bool nodoExiste = false;
    while (cicloPrincipal) {
        distancias = new MinHeap<Pair<double, Pair<string, string>>>();
        for (nodosVisitados->goToStart(); !nodosVisitados->atEnd(); nodosVisitados->next()) {
            nodoActual = nodosVisitados->getElement();
            int posActualVisitados = nodosVisitados->getPos();
            for (nodoActual.amigos->goToStart(); !nodoActual.amigos->atEnd(); nodoActual.amigos->next()) {
                for (nodosVisitados->goToStart(); !nodosVisitados->atEnd(); nodosVisitados->next()) {
                    if (nodoActual.amigos->getElement().key == nodosVisitados->getElement().getNombre()) {
                        nodoExiste = true;
                    }
                }
                if (!nodoExiste) {
                    Pair<string, string> nombres(nodoActual.getNombre(), nodoActual.amigos->getElement().key);
                    Pair<double, Pair<string, string>> distancia(nodoActual.amigos->getElement().value, nombres);
                    distancias->insert(distancia);
                }
                nodoExiste = false;
            }
            nodosVisitados->goToPos(posActualVisitados);
        }
        if (!distancias->isEmpty()) {
                Pair<string, string> pipisPair = distancias->first().value;
                for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                    if (escandalosos->getElement().getNombre() == pipisPair.key) {
                        Pipis primerPipis = escandalosos->getElement();
                        primerPipis.visitar();
                        escandalosos->setElement(primerPipis);
                        for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                            if (escandalosos->getElement().getNombre() == pipisPair.value) {
                                Pipis segundoPipis = escandalosos->getElement();
                                segundoPipis.visitar();
                                escandalosos->setElement(segundoPipis);
                                nodosVisitados->append(segundoPipis);
                                Pair<Pipis, Pipis> parejaPipis(primerPipis, segundoPipis);
                                ordenAlgoritmoDePrim->append(parejaPipis);
                                break;
                            }
                        }
                        break;
                    }
                }
        }
        else if (distancias->isEmpty()) {
            delete distancias;
            break;
        }
        delete distancias;
    }
    delete nodosVisitados;
    delete posiblesVisitas;
    return ordenAlgoritmoDePrim;
}

List<Pair<Pipis, Pipis>>* algoritmoDeKruskal() {
    MinHeap<Pair<double, Pair<string, string>>>* distancias = new MinHeap<Pair<double, Pair<string, string>>>();
    List<Pair<Pipis, Pipis>>* ordenAlgoritmoDeKruskal = new LinkedList<Pair<Pipis, Pipis>>();
    return ordenAlgoritmoDeKruskal;
}

List<Pair<Pipis, Pipis>>* algoritmoDeDijkstra() {
    List<Pair<Pipis, Pipis>>* ordenAlgoritmoDeDijkstra = new LinkedList<Pair<Pipis, Pipis>>();
    return ordenAlgoritmoDeDijkstra;
}

List<Pair<Pipis, Pipis>>* algoritmoArana(Pipis nodoActual, List<Pipis>* escandalosos) {
    List<string>* visitados = new LinkedList<string>();
    Queue<Pipis>* cola = new LinkedQueue<Pipis>();
    List<Pair<Pipis, Pipis>>* ordenBusquedaEnAnchura = new LinkedList<Pair<Pipis, Pipis>>();
    string siguienteVisita;
    bool yaExiste = false;
    nodoActual.visitar();
    for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
        if (escandalosos->getElement().getNombre() == nodoActual.getNombre()) {
            escandalosos->setElement(nodoActual);
            break;
        }
    }
    Pair<Pipis, Pipis> pair(nodoActual, nodoActual);
    escandalosos->goToStart();
    ordenBusquedaEnAnchura->append(pair);
    visitados->append(nodoActual.getNombre());
    cola->enqueue(nodoActual);
    nodoActual.amigos->goToStart();
    while (visitados->getSize() != escandalosos->getSize() && !cola->isEmpty()) {
        if (nodoActual.amigos->getSize() != 0) {
            if (!nodoActual.amigos->atEnd()) {
                siguienteVisita = nodoActual.amigos->getElement().key;
            }
            else {
                siguienteVisita = "Vacio";
            }
        }
        else {
            siguienteVisita = "Vacio";
        }
        for (visitados->goToStart(); !visitados->atEnd(); visitados->next()) {
            if (visitados->getElement() == siguienteVisita || siguienteVisita == "Vacio") {
                    yaExiste = true;
                    break;
            }
        }
        if (!yaExiste) {
            for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                if (escandalosos->getElement().getNombre() == siguienteVisita) {
                    nodoActual.visitar();
                    Pipis temp = escandalosos->getElement();
                    temp.visitar();
                    escandalosos->setElement(temp);
                    visitados->append(siguienteVisita);
                    cola->enqueue(temp);
                    pair.key = nodoActual;
                    pair.value = temp;
                    ordenBusquedaEnAnchura->append(pair);
                    nodoActual.amigos->next();
                }
            }
        }
        else if (!nodoActual.amigos->atEnd() && yaExiste) {
            nodoActual.amigos->next();
        }
        else {
            cola->dequeue();
            if (!cola->isEmpty()) {
                nodoActual = cola->frontValue();
                nodoActual.amigos->goToStart();
            }
        }
    }
    delete visitados;
    delete cola;
    return ordenBusquedaEnAnchura;
}

void hacerMatriz(int amigosMax, int cantidadNodos, int PipisNumber, Matriz<Pipis>* matriz, List<Pipis>* escandalosos) {
    List<Pipis>* posiblesAmigos = new LinkedList<Pipis>();
    List<double>* distancias = new LinkedList<double>();
    Pipis amigo;

    // Creando el grafo o whatever it's called

    for (int Mario = 0; matriz->getRows() > Mario; Mario++) {
        for (int Luigi = 0; matriz->getColumns() > Luigi; Luigi++) {
            matriz->setValue(Mario, Luigi, Pipis("Nada", Mario, Luigi, amigosMax));
        }
    }

    for (int i = 0; cantidadNodos > i; i++) {
        int rRow = rand() % matriz->getRows();
        int rColumn = rand() % matriz->getColumns();
        if (matriz->getValue(rRow, rColumn).getNombre() == "Nada") {
            Pipis osoPapu = Pipis("N" + to_string(PipisNumber), rRow, rColumn, amigosMax);
            matriz->setValue(rRow, rColumn, osoPapu);
            escandalosos->append(osoPapu);
            PipisNumber++;
        }
        else {
            i--;
        }
    }
}
    
void grafoCompleto(int amigosMax, int distanciaMax, List<Pipis>* escandalosos) {
    List<Pipis>* posiblesAmigos = new LinkedList<Pipis>();
    List<double>* distancias = new LinkedList<double>();
    Pipis amigo;
    escandalosos->goToStart();
    for (int i = 0; i < escandalosos->getSize(); i++) {
        Pipis pipis = escandalosos->remove();
        for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
            double distancia = sqrt(pow(abs(pipis.getX() - escandalosos->getElement().getX()), 2) + pow(abs(pipis.getY() - escandalosos->getElement().getY()), 2));
            //cout << distancia << endl;
            if (distancia <= distanciaMax) {
                if (distancias->getSize() < amigosMax) {
                    distancias->append(distancia);
                    posiblesAmigos->append(escandalosos->getElement());
                }
                else {
                    int distanciaMaxCiclo = 0;
                    int posicionI = 0;
                    int posicionDMC = 0;  // Who may cry
                    for (distancias->goToStart(); !distancias->atEnd(); distancias->next()) {
                        if (distanciaMaxCiclo < distancias->getElement()) {
                            distanciaMaxCiclo = distancias->getElement();
                            posicionDMC = posicionI;
                        }
                        posicionI++;
                    }
                    if (distanciaMaxCiclo > distancia) {
                        distancias->goToPos(posicionDMC);
                        posiblesAmigos->goToPos(posicionDMC);
                        distancias->setElement(distancia);
                        posiblesAmigos->setElement(escandalosos->getElement());
                    }
                }
            }
        }
        List<Pair<string, double>>* amigosEnCuestion = new LinkedList<Pair<string, double>>();
        posiblesAmigos->goToStart();
        distancias->goToStart();
        //posiblesAmigos->print();
        for (int l = 0; posiblesAmigos->getSize() > l; l++) {
            Pair<string, double> bro(posiblesAmigos->getElement().getNombre(), distancias->getElement());
            amigosEnCuestion->append(bro);
            posiblesAmigos->next();
            distancias->next();
        }
        pipis.setAmigos(amigosEnCuestion);
        //cout << pipis.getNombre();
        //pipis.getAmigos()->print();
        pipis.visitar();
        escandalosos->goToPos(i);
        escandalosos->insert(pipis);
        escandalosos->next();
        posiblesAmigos->clear();
        distancias->clear();
    }
}

int main() {
    int cantidadNodos = 100;
    int PipisNumber = 1;
    int distanciaMax = 8;
    int amigosMax = 6;
    Pipis amigo;
    List<Pair<string, double>>* amigos = new LinkedList<Pair<string, double>>();
    List<Pipis>* escandalosos = new LinkedList<Pipis>();
    Matriz<Pipis>* matriz = new Matriz<Pipis>(50, 90);
    List<Pair<Pipis, Pipis>>* arcos = new LinkedList<Pair<Pipis, Pipis>>();
    string tipoDeGrafo = "Completo";
    srand(time(0));
    try {
        sf::RenderWindow window(sf::VideoMode({ 1800, 1050 }), "SFML works!");
        sf::CircleShape shape(10.f);
        shape.setFillColor(sf::Color::Blue);
        sf::Font font("ComicSansMS.ttf");
        sf::Text text(font);
        text.setCharacterSize(15);
        text.setFillColor(sf::Color::White);
        text.setStyle(sf::Text::Bold);


        hacerMatriz(amigosMax, cantidadNodos, PipisNumber, matriz, escandalosos);
        grafoCompleto(amigosMax, distanciaMax, escandalosos);
        

        //for (int i = 0; i < matriz->getRows(); i++) {
        //    for (int j = 0; j < matriz->getColumns(); j++) 
        //        cout << matriz->getValue(i, j) << "\t";
        //    cout << endl;
        //}
        
        string nodoInicial = "Nada";
        Pipis nodoInicialPipis;
        float mouseX;
        float mouseY;

        while (window.isOpen()) {
            window.clear();

            while (const std::optional event = window.pollEvent()) {
                if (event->is<sf::Event::Closed>()) {
                    window.close();
                }
                if (const auto* mouseButtonPressed = event->getIf<sf::Event::MouseButtonPressed>()) {
                    if (mouseButtonPressed->button == sf::Mouse::Button::Left) {
                        mouseX = floor(sf::Mouse::getPosition(window).x / 20);
                        mouseY = floor((sf::Mouse::getPosition(window).y-50) / 20);
                        if (matriz->getValue(mouseY, mouseX).getNombre() != "Nada" && tipoDeGrafo != "Completo") {
                            nodoInicial = matriz->getValue(mouseY, mouseX).getNombre();
                            for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                                if (escandalosos->getElement().getNombre() == nodoInicial) {
                                    nodoInicialPipis = escandalosos->getElement();
                                    break;
                                }
                            }
                        }
                        if (nodoInicial != "Nada") {
                            desvisitarTodos(escandalosos);
                            if (tipoDeGrafo == "Profundidad") {
                                arcos = busquedaEnProfundidad(nodoInicialPipis, escandalosos);
                            }
                            else if (tipoDeGrafo == "Anchura") {
                                arcos = busquedaEnAnchura(nodoInicialPipis, escandalosos);
                            }
                            else if (tipoDeGrafo == "Prim") {
                                arcos = algoritmoDePrim(nodoInicialPipis, escandalosos);
                            }
                        }
                    }
                }
                if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                    
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num0) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Completo";
                        escandalosos->clear();
                        hacerMatriz(amigosMax, cantidadNodos, PipisNumber, matriz, escandalosos);
                        grafoCompleto(amigosMax, distanciaMax, escandalosos);
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num1) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Completo";
                        desvisitarTodos(escandalosos);
                        grafoCompleto(amigosMax, distanciaMax, escandalosos);
                        arcos->clear();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num2) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Profundidad";
                        desvisitarTodos(escandalosos);
                        arcos->clear();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num3) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Anchura";
                        desvisitarTodos(escandalosos);
                        arcos->clear();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num4) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Prim";
                        desvisitarTodos(escandalosos);
                        arcos->clear();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num5) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Kruskal";
                        desvisitarTodos(escandalosos);
                        arcos->clear();
                    }
                    if (keyPressed->scancode == sf::Keyboard::Scan::Num6) {
                        nodoInicial = "Nada";
                        tipoDeGrafo = "Dijkstra";
                        desvisitarTodos(escandalosos);
                        arcos->clear();
                    }
                }
            }
            text.setPosition({0.f, 0.f});
            text.setString("Nodo inicial: " + nodoInicial);
            window.draw(text);
            text.setPosition({0.f, 20.f});
            text.setString("Modo: " + tipoDeGrafo);
            window.draw(text);
            for (int i = 0; escandalosos->getSize() > i; i++) {
                escandalosos->goToPos(i);
                Pipis pipis = escandalosos->getElement();
                shape.setFillColor(sf::Color(128, 128, 128));
                shape.setPosition({ pipis.getX()*20, pipis.getY()*20+50 });
                if (pipis.getVisitado()) {
                    shape.setFillColor(sf::Color::Blue);
                }
                if (pipis.getNombre() == nodoInicial) {
                    shape.setFillColor(sf::Color::Red);
                }
                window.draw(shape);
                text.setPosition({ pipis.getX()*20, pipis.getY()*20+50 });
                text.setString(pipis.getNombre());
                window.draw(text);
                if (tipoDeGrafo == "Completo") {
                    amigos = pipis.getAmigos();
                    //cout << pipis.getNombre();
                    //amigos->print();
                    for (amigos->goToStart(); !amigos->atEnd(); amigos->next()) {
                        for (escandalosos->goToStart(); !escandalosos->atEnd(); escandalosos->next()) {
                            if (escandalosos->getElement().getNombre() == amigos->getElement().key) {
                                amigo = escandalosos->getElement();
                                break;
                            }
                        }
                        int pipisX = pipis.getX();
                        int pipisY = pipis.getY();
                        int amigoX = amigo.getX();
                        int amigoY = amigo.getY();
                        std::array line = {
                            sf::Vertex{sf::Vector2f(pipisX*20+10, pipisY*20+60)},
                            sf::Vertex{sf::Vector2f(amigoX*20+10, amigoY*20+60)}
                        };
                        window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
                    }
                }
                else {
                    for (arcos->goToStart(); !arcos->atEnd(); arcos->next()) {
                        //arcos->print();
                        std::array line = {
                            sf::Vertex{sf::Vector2f(arcos->getElement().key.getX()*20+10, arcos->getElement().key.getY()*20+60)},
                            sf::Vertex{sf::Vector2f(arcos->getElement().value.getX()*20+10, arcos->getElement().value.getY()*20+60)}
                        };
                        window.draw(line.data(), line.size(), sf::PrimitiveType::Lines);
                    }
                }
            }
            window.display();
        }

    }

    catch (const runtime_error& StarWalker) {
        cout << StarWalker.what() << endl;
    }
}




