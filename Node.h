//Clase que define los atributos y métodos de un Node.
//Las funcionalidades de esta clase son: Crear un nodo con o sin elemento.
//Creadores: El profe, Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once
template <typename E>

class Node {
public:
	E element;
	Node<E>* next;

	Node(E element, Node<E>* next = nullptr) {
		this->element = element;
		this->next = next;
	}
	Node(Node<E>* next = nullptr) {
		this->next = next;
	}
};