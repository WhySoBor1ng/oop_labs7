#include "NPC.h"
#include "Visitor.h"
#include <random>

static std::random_device rd;
static std::mt19937 gen(rd());

NPC::NPC(int x, int y, int move_radius, int attack_radius) : x(x), y(y), move_radius(move_radius), attack_radius(attack_radius) {}

bool NPC::is_close(const NPC& other, size_t distance) const
{
    return (x - other.x) * (x - other.x) + (y - other.y) * (y - other.y) <= distance * distance;
}

void NPC::move_randomly()
{
    if (!is_alive)
    {
        return;
    }

    std::uniform_int_distribution<int> dist(-move_radius, move_radius);
    int new_x = x + dist(gen);
    int new_y = y + dist(gen);
    if (new_x >= 0 && new_x <= 100)
    {
        x = new_x;
    }
    if (new_y >= 0 && new_y <= 100)
    {
        y = new_y;
    }
}

int NPC::roll_dice() const
{
    std::uniform_int_distribution<> dist(1, 6);
    return dist(gen);
}

Orc::Orc(int x, int y) : NPC(x, y, 20, 10) {}

void Orc::accept(INPCVisitor& visitor)
{
    visitor.try_to_kill(*this);
}

std::string Orc::get_type() const
{
    return "Orc";
}

Bear::Bear(int x, int y) : NPC(x, y, 5, 10) {}

void Bear::accept(INPCVisitor& visitor)
{
    visitor.try_to_kill(*this);
}

std::string Bear::get_type() const
{
    return "Bear";
}

Knight::Knight(int x, int y) : NPC(x, y, 30, 10) {}

void Knight::accept(INPCVisitor& visitor)
{
    visitor.try_to_kill(*this);
}

std::string Knight::get_type() const
{
    return "Knight";
}