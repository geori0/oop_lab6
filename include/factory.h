#pragma once

#include "npc.h"

enum NpcKind { BearType = 1, BitternType = 2, DesmanType = 3 };

std::shared_ptr<NPC> factory(NpcKind type, const std::string &name, int x,
                             int y);
std::shared_ptr<NPC> factory(std::istream &is);
