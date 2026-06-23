//Clase que define los atributos y métodos de un MinHeap.
//Las funcionalidades de esta clase son: Agregar elementos al heap, eliminar el primer elemento del heap,
//eliminar un elemento específico del heap por posición, ver su primer elemento,
//ver el tamaño del heap, imprimir el heap en consola y borrarse a sí misma, junto a sus funciones privadas
//para ayudar a las otras funciones.
//Creadores: El profe, Jose Alberto Bulgarelli e Ignacio Castillo.
#pragma once

#include <stdexcept>
#include <iostream>
#include "Util.h"

using std::cout;
using std::endl;
using std::runtime_error;

template <typename E>
class MinHeap{
private:
	E* elements;
	int size;
	int max;
	
	int leftChild(int pos) {
		return 2 * pos + 1;
	}
	int rightChild(int pos) {
		return 2 * pos + 2;
	}
	int parents(int pos) {
		return (pos - 1) / 2;
	}
	void swap(int pos1, int pos2) {
		E temp = elements[pos1];
		elements[pos1] = elements[pos2];
		elements[pos2] = temp;
	}
	bool isLeaf(int pos) {
		return leftChild(pos) >= size;
	}
	int minChild(int pos) {
		if (rightChild(pos) < size && elements[rightChild(pos)] < elements[leftChild(pos)])
			return rightChild(pos);
		return leftChild(pos);
	}
	void cascadeUp(int pos) {
		while (pos != 0 && elements[pos] < elements[parents(pos)]) {
			swap(pos, parents(pos));
			pos = parents(pos);
		}
	}
	void cascadeDown(int pos) {
		while (!isLeaf(pos) && elements[minChild(pos)] < elements[pos]) {
			int minPos = minChild(pos);
			swap(pos, minPos);
			pos = minPos;
		}
	}

public:
	MinHeap(int max = DEFAULT_MAX) {
		elements = new E[max];
		this->max = max;
		size = 0;
	}
	~MinHeap() {
		clear();
		delete[] elements;
	}
	void insert(E element) {
		if (size == max)
			throw runtime_error("Heap is full.");
		elements[size] = element;
		cascadeUp(size);
		size++;
	}
	E first() {
		if (size == 0)
			throw runtime_error("Head is empty.");
		return elements[0];
	}
	E removeFirst() {
		return remove(0);
	}
	E remove(int pos) {
		if (size == 0)
			throw runtime_error("Heap is empty.");
		if (pos < 0 || pos >= size)
			throw runtime_error("Index out of range.");
		swap(pos, size - 1);
		size--;
		cascadeDown(pos);
		return elements[size];
	}
	void clear() {
		size = 0;
	}
	int getSize() {
		return size;
	}
	bool isEmpty() {
		return size == 0;
	}
	void print() {
		cout << "[";
		for (int i = 0; i < size; i++) {
			if (i == size - 1)
				cout << elements[i];
			else
				cout << elements[i] << ", ";
		}
		cout << "]" << endl;
	}
};