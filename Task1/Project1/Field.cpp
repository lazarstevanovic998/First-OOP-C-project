#include "Field.h"





void Field::write(ostream& it) const {
	it << label() << "_" << impassability;
}
Field::Field(int n) { impassability = n; }
int Field::get_impassability() const { return impassability; }
void Field:: operator++(int) {
	if (impassability < 1000) impassability++;

}
void Field:: operator--(int) { if (impassability > 0) impassability--; }
char Field::label() const { return 'P'; }
Field* Field::copy()const { return new Field(*this); }
ostream& operator<<(ostream& it, const Field& p) {
	p.write(it);
	return it;
}