#include "bear.h"

#include "factory.h"

Bear::Bear(const std::string &name_, int x_, int y_) : NPC(name_, x_, y_) {}

Bear::Bear(std::istream &is) {
  is >> name;
  is >> x >> y;
}

bool Bear::accept(const NPC_ptr &attacker) {
  return attacker->visit_bear(
      std::static_pointer_cast<Bear>(shared_from_this()));
}

bool Bear::visit_bear(const std::shared_ptr<Bear> &defender) { return false; }

bool Bear::visit_bittern(const std::shared_ptr<Bittern> &defender) {
  return true;
}
bool Bear::visit_desman(const std::shared_ptr<Desman> &defender) {
  return true;
}

void Bear::print() const { std::cout << "Bear: " << *this << std::endl; }

void Bear::save(std::ostream &os) const {
  os << BearType << std::endl;
  NPC::save(os);
}