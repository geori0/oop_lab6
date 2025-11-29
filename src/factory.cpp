#include "factory.h"

#include "bear.h"
#include "bittern.h"
#include "desman.h"
#include "observers.h"

std::shared_ptr<NPC> factory(NpcKind type, const std::string &name, int x,
                             int y) {
  std::shared_ptr<NPC> result;

  switch (type) {
  case BearType:
    result = std::make_shared<Bear>(name, x, y);
    break;
  case BitternType:
    result = std::make_shared<Bittern>(name, x, y);
    break;
  case DesmanType:
    result = std::make_shared<Desman>(name, x, y);
    break;
  default:
    break;
  }

  if (result) {
    result->subscribe(TextObserver::get());
    result->subscribe(FileObserver::get());
  }

  return result;
}

std::shared_ptr<NPC> factory(std::istream &is) {
  std::shared_ptr<NPC> result;
  int type = 0;

  if (is >> type) {
    std::string name;
    int x, y;

    if (!(is >> name >> x >> y)) {
      std::cerr << "Invalid NPC entry in file\n";
      return nullptr;
    }

    switch (type) {
    case BearType:
      result = std::make_shared<Bear>(name, x, y);
      break;
    case BitternType:
      result = std::make_shared<Bittern>(name, x, y);
      break;
    case DesmanType:
      result = std::make_shared<Desman>(name, x, y);
      break;
    default:
      std::cerr << "Unknown NPC type: " << type << "\n";
      return nullptr;
    }
  }

  if (result) {
    result->subscribe(TextObserver::get());
    result->subscribe(FileObserver::get());
  }

  return result;
}
