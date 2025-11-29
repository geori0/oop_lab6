#include "bittern.h"

#include "factory.h"

Bittern::Bittern(const std::string &name_, int x_, int y_)
    : NPC(name_, x_, y_) {}
Bittern::Bittern(std::istream &is) {
  is >> name;
  is >> x >> y;
}

bool Bittern::accept(const NPC_ptr &attacker) {
  return attacker->visit_bittern(
      std::static_pointer_cast<Bittern>(shared_from_this()));
}

bool Bittern::visit_bear(const std::shared_ptr<Bear> &defender) {
  return false;
}
bool Bittern::visit_bittern(const std::shared_ptr<Bittern> &defender) {
  return false;
}
bool Bittern::visit_desman(const std::shared_ptr<Desman> &defender) {
  return false;
}

void Bittern::print() const { std::cout << "Bittern: " << *this << std::endl; }

void Bittern::save(std::ostream &os) const {
  os << BitternType << std::endl;
  NPC::save(os);
}
