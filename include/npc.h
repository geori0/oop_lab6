#pragma once

#include <iostream>
#include <memory>
#include <vector>

struct Bear;
struct Bittern;
struct Desman;

using NPC_ptr = std::shared_ptr<struct NPC>;

struct IFightObserver {
  virtual void on_fight(const NPC_ptr &attacker, const NPC_ptr &defender,
                        bool win) = 0;
  virtual ~IFightObserver() = default;
};

struct NPC : public std::enable_shared_from_this<NPC> {
  std::string name;
  int x{0};
  int y{0};
  std::vector<std::shared_ptr<IFightObserver>> observers;
  NPC() = default;
  NPC(const std::string &name_, int x_, int y_);
  virtual ~NPC() = default;
  void subscribe(std::shared_ptr<IFightObserver> observer);
  void fight_notify(const NPC_ptr &defender, bool win);
  bool is_close(const NPC_ptr &other, size_t distance) const;
  virtual bool accept(const NPC_ptr &attacker) = 0;
  virtual bool visit_bear(const std::shared_ptr<Bear> &defender) = 0;
  virtual bool visit_bittern(const std::shared_ptr<Bittern> &defender) = 0;
  virtual bool visit_desman(const std::shared_ptr<Desman> &defender) = 0;
  virtual void print() const = 0;
  virtual void save(std::ostream &os) const;
  friend std::ostream &operator<<(std::ostream &os, const NPC &npc);
};
