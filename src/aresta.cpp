#include "aresta.h"

bool Aresta::incideEm(int x) const { return x == u_ || x == v_; }

int Aresta::outroExtremo(int x) const { return x == u_ ? v_ : u_; }

bool Aresta::operator==(const Aresta& o) const {
    return (u_ == o.u_ && v_ == o.v_) || (u_ == o.v_ && v_ == o.u_);
}
