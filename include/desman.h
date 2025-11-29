#pragma once

#include "npc.h"

struct Desman : public NPC {
  Desman() = default;
  Desman(const std::string &name_, int x_, int y_);
  Desman(std::istream &is);
  bool accept(const NPC_ptr &attacker) override;
  bool visit_bear(const std::shared_ptr<Bear> &defender) override;
  bool visit_bittern(const std::shared_ptr<Bittern> &defender) override;
  bool visit_desman(const std::shared_ptr<Desman> &defender) override;
  void print() const override;
  void save(std::ostream &os) const override;
};
