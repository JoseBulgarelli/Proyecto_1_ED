//Clase abstracta Stack.
//Los métodos abstractos de esta clase son: Agregar elementos a la pila, eliminar el primer elemento de la pila,
//ver su primer elemento, ver el tamaño de la pila, imprimir la lista en consola y borrarse a sí misma.
//Creadores: El profe, Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once

template <typename E>

class Stack{
public:
	Stack() {}
	Stack(const Stack<E>& other) = delete;
	void operator=(const Stack<E>& other) = delete;
	virtual ~Stack() {}

	virtual void push(E element) = 0; 
    virtual E pop() = 0;
	virtual E topValue() = 0;
	virtual void clear() = 0;
	virtual bool isEmpty() = 0;
	virtual int getSize() = 0;
	virtual void print() = 0;
};