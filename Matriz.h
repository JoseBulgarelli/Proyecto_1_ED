#pragma once

#include <stdexcept>

using std::runtime_error;

template <typename E>
class Matriz {
private:
	int rows;
	int columns;
	E** matriz;

public:
	Matriz(int rows, int columns) {
		if (rows <= 0 || columns <= 0)
			throw runtime_error("Numero do rou y colum mayol a zero");
		this->rows = rows;
		this->columns = columns;
		matriz = new E * [rows];
		for (int i = 0; i < rows; i++) {
			matriz[i] = new E[columns];
		}
	}

	~Matriz() {
		for (int i = 0; i < rows; i++) {
			delete[] matriz[i];
		}
		delete[] matriz;
	}
	E getValue(int row, int column) {
		if (row < 0 || row >= rows)
			throw runtime_error("Invalid row");
		if (column < 0 || column >= columns)
			throw runtime_error("Invalid Comun");
		return matriz[row][column];
	}

	void setValue(int row, int column, E value) {
		if (row < 0 || row >= rows)
			throw runtime_error("Invalid row");
		if (column < 0 || column >= columns)
			throw runtime_error("Invalid column");
		matriz[row][column] = value;
	}
	
	int getRows() {
		return rows;
	}

	int getColumns() {
		return columns;
	}

	// Me acabo de soñar sum "find()" o algo asi entonces le das el elemento y busca everywhere avr donde esta y te devuelve sus coordenadas
	
};