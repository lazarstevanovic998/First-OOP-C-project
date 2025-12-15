#ifndef MAP
#define MAP
#include<iostream>
#include"Field.h"
#include"FieldRoad.h"
#include"FieldForest.h"
using namespace std;




class Map
{
private:
	int m, n;
	Field*** mat;
	void erase();
	void copy(const Map& map);


	void move(Map& map)
	{
		m = map.m;
		n = map.n;
		mat = map.mat;
		map.mat = nullptr;

	}
public:
	Map(int row, int col);
	~Map();
	Map(const Map& m);
	Map(Map&& m);
	Map& operator=(const Map& m);
	Map& operator=(Map&& m);
	void operator+=(unsigned number);
	void operator-=(unsigned number);
	friend ostream& operator<<(ostream& it, const Map& Map);
	void replace(int i, int j, FieldRoad::Type type);
	void replace(int i, int j, int density);

};

#endif