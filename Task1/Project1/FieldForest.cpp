#include "FieldForest.h"
#include"Field.h"






void FieldForest::write(ostream& it) const {
	Field::write(it);
	it << "(" << density << ")";
}
FieldForest::FieldForest(unsigned g, int n) :Field(n) { density = g; }
char FieldForest::label() const { return 'S'; }
FieldForest* FieldForest::copy() const { return new FieldForest(*this); }