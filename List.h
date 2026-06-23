//Clase abstracta List.
//Los métodos abstractos de esta clase son: Agregar elementos a la lista, eliminar elementos de la lista,
//ver sus elementos, cambiar la posición actual en la lista, revisar si esta al inicio, final o la posición actual,
//ver el tamaño de la lista, imprimir la lista en consola y borrarse a sí misma.
//Creadores: El profe, Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once

template <typename E>
class List {
public:
	List() {}
	List(const List<E>& other) = delete;
	void operator=(const List<E>& other) = delete;
	virtual ~List() {}
	virtual void insert(E element) = 0;
	virtual void append(E element) = 0;
	virtual void setElement(E element) = 0;
	virtual E getElement() = 0;
	virtual E remove() = 0;
	virtual void clear() = 0;
	virtual void goToStart() = 0;
	virtual void goToEnd() = 0;
	virtual void goToPos(int pos) = 0;
	virtual void next() = 0;
	virtual void previous() = 0;
	virtual bool atStart() = 0;
	virtual bool atEnd() = 0;
	virtual int getPos() = 0;
	virtual int getSize() = 0;
	virtual void print() = 0;
};