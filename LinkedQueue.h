//Clase que define los atributos y métodos de un Linked Queue.
//Las funcionalidades de esta clase son: Agregar elementos a la cola, eliminar el primer elemento de la cola,
//ver su primer elemento, ver el tamaño de la cola, imprimir la lista en consola y borrarse a sí misma.
//Creadores: El profe, Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once

#include <iostream>
#include <stdexcept>
#include "Node.h"
#include "Queue.h"

using std::cout;
using std::endl;
using std::runtime_error;

template <typename E>
class LinkedQueue : public Queue<E> {
private:
    Node<E>* front;
    Node<E>* back;
    int size;

public:
    LinkedQueue() {
        front = back = new Node<E>();
        size = 0;
    }
    ~LinkedQueue() {
        clear();
        delete front;
    }

    void enqueue(E element) {
        back->next = new Node<E>(element); //alternativamente puede ser: back = back->next = new Node<E>(element);
        back = back->next;
        size++;
    }
    E dequeue() {
        if (size == 0)
            throw runtime_error("Queue is empty.");
        E result = front->next->element;
        Node<E>* temp = front->next;
        front->next = temp->next;
        delete temp;
        size--;
        if (size == 0)
            back = front;
        return result;
    }
    E frontValue() {
        if (size == 0)
            throw runtime_error("Queue is empty.");
        return front->next->element;
    }
    void clear() {
        Node<E>* temp;
        for (int i = 0; i < size; i++) {
            temp = front->next;
            front->next = temp->next;
            delete temp;
        }
        back = front;
        size = 0;
    }
    bool isEmpty() {
        return size == 0;
    }
    int getSize() {
        return size;
    }
    void print() {
        Node<E>* temp = front->next;
        cout << "[";
        for (int i = 0; i < size; i++) {
            if (i == size - 1)
                cout << temp->element;
            else
                cout << temp->element << ", ";
            temp = temp->next;
        }
        cout << "]" << endl;
    }
};