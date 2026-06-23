//Clase abstracta Queue.
//Los métodos abstractos de esta clase son: Agregar elementos a la cola, eliminar el primer elemento de la cola,
//ver su primer elemento, ver el tamaño de la cola, imprimir la lista en consola y borrarse a sí misma.
//Creadores: El profe, Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once

template <typename E>
class Queue{
public:
    Queue() {}
    Queue(const Queue<E>&) = delete;
    void operator=(const Queue<E>&) = delete;
    virtual ~Queue() {}

    virtual void enqueue(E element) = 0;
    virtual E dequeue() = 0;
    virtual E frontValue() = 0;
    virtual void clear() = 0;
    virtual bool isEmpty() = 0;
    virtual int getSize() = 0;
    virtual void print() = 0;
};