#include "desman.h"

#include "factory.h"

Desman::Desman(const std::string &name_, int x_, int y_) : NPC(name_, x_, y_) {}
Desman::Desman(std::istream &is) {
  is >> name;
  is >> x >> y;
}

bool Desman::accept(const NPC_ptr &attacker) {
  return attacker->visit_desman(
      std::static_pointer_cast<Desman>(shared_from_this()));
}

bool Desman::visit_bear(const std::shared_ptr<Bear> &defender) { return true; }
bool Desman::visit_bittern(const std::shared_ptr<Bittern> &defender) {
  return false;
}
bool Desman::visit_desman(const std::shared_ptr<Desman> &defender) {
  return false;
}

void Desman::print() const { std::cout << "Desman: " << *this << std::endl; }

void Desman::save(std::ostream &os) const {
  os << DesmanType << std::endl;
  NPC::save(os);
}
