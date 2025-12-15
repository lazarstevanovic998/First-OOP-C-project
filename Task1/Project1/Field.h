#ifndef FIELD
#define FIELD
#include<string>
#include<stdio.h>
#include<iostream>
using namespace std;

class Field {
protected:
	int impassability;
	virtual void write(ostream& it) const;
public:

	Field(int n = 100);
	virtual ~Field() {};
	int get_impassability() const;
	void operator++(int);
	void operator--(int);
	virtual  char label() const;
	virtual Field* copy()const;

	friend ostream& operator<<(ostream& it, const Field& p);

};

#endif 