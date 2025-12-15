#include "Map.h"
#include"Field.h"
#include"FieldRoad.h"
#include"FieldForest.h"



void Map::erase() {
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) delete mat[i][j];
		delete mat[i];
	}
	delete mat;
}
void Map::copy(const Map& map) {
	m = map.m;
	n = map.n;
	mat = new Field * *[m];
	for (int i = 0; i < m; i++) {
		mat[i] = new Field * [n];
		for (int j = 0; j < n; j++) {
			mat[i][j] = map.mat[i][j]->copy();

		}

	}
}
Map::Map(int row, int column)
{
	m = row;
	n = column;
	mat = new Field * *[m];
	for (int i = 0; i < m; i++) {
		mat[i] = new Field * [n];
		for (int j = 0; j < n; j++) {
			mat[i][j] = new Field();
		}
	}
}
Map:: ~Map() { erase(); }
Map::Map(const Map& m) { copy(m); }
Map::Map(Map&& m) { move(m); }
Map& Map:: operator=(const Map& m) {
	if (this != &m) {
		erase();
		copy(m);


	}
	return*this;
}
Map& Map:: operator=(Map&& m) {
	if (this != &m) {
		erase();
		move(m);

	}
	return*this;
}
void Map:: operator+=(unsigned number) {
	for (unsigned int k = 0; k < number; k++) {
		for (int i = 0; i < m; i++) {
			for (int j = 0; j < n; j++)
				(*mat[i][j])++;
		}
	}

}
void Map:: operator-=(unsigned number) {
	for (unsigned int k = 0; k < number; k++) {    //take care of the comparison of int and unsigned int
		for (int i = 0; i < m; i++) {
			for (int j = 0; j < n; j++)
				(*mat[i][j])--;
		}
	}
}
ostream& operator<<(ostream& it, const Map& Map) {
	for (int i = 0; i < Map.m; i++) {
		for (int j = 0; j < Map.n; j++) {
			it << (*Map.mat[i][j]) << "\t";
		}
		it << endl;
	}

	return it;
}
void Map::replace(int i, int j, FieldRoad::Type type) {
	int impassability = mat[i][j]->get_impassability();
	delete mat[i][j];
	mat[i][j] = new FieldRoad(type, impassability);
}
void Map::replace(int i, int j, int density) {
	int impassability = mat[i][j]->get_impassability();
	delete mat[i][j];
	mat[i][j] = new FieldForest(density, impassability);
}