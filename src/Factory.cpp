#include "Factory.h"

#include <stdexcept>

std::shared_ptr<NPC> INPCFactory::create_npc(const std::string& type, int x, int y)
{
    if (type == "Orc")
    {
        return std::make_shared<Orc>(x, y);
    }
    if (type == "Bear")
    {
        return std::make_shared<Bear>(x, y);
    }
    if (type == "Knight")
    {
        return std::make_shared<Knight>(x, y);
    }

    throw std::invalid_argument("Unknown type");
}