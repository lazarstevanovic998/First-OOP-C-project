#include "FieldRoad.h"
#include"Field.h"




FieldRoad::FieldRoad(Type v, int impassability) :Field(impassability) { type = v; }
char FieldRoad::label() const {
	switch (type) {
	case DIRT:return 'Z';
		break;
	case STONE: return 'K';
		break;
	}
}
FieldRoad* FieldRoad::copy() { return new FieldRoad(*this); }