#include"Map.h"
#include"Field.h"
#include"FieldRoad.h"
#include"FieldForest.h"
#include<iostream>
#include<stdio.h>
using namespace std;

int main() {

	Map Map(3, 4);
	Map.replace(1, 2, 500);
	Map.replace(0, 3, FieldRoad::STONE);
	cout << Map << endl;
	system("pause");
	return 0;
}