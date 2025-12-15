#ifndef FIELDROAD
#define FIELDROAD
#include<string>
#include<iostream>
#include<stdio.h>
#include"Field.h"
using namespace std;



class FieldRoad :public Field
{
public:
	enum Type { DIRT, STONE };
private:
	Type type;
public:
	FieldRoad(Type v, int impassability = 100);
	virtual char label() const override;
	virtual FieldRoad* copy();
};

#endif 