#ifndef FIELDFOREST
#define FIELDFOREST
#include<iostream>
#include<string>
#include<stdio.h>
#include"Field.h"
using namespace std;

class FieldForest :public Field
{
private:
	unsigned density;


	void write(ostream& it) const override;
public:
	FieldForest(unsigned g, int n = 100);
	virtual char label() const override;
	virtual FieldForest* copy() const override;

};

#endif   