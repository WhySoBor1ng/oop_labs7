#include "Visitor.h"

#include <utility>

BattleVisitor::BattleVisitor(std::shared_ptr<NPC> attacker, std::vector<std::shared_ptr<IObserver>>& observers) :
                            attacker(std::move(attacker)), observers(observers) {}

void BattleVisitor::try_to_kill(Orc& defender)
{
    if (attacker->get_type() == "Knight")
    {
        int attacker_dice = attacker->roll_dice();
        int defender_dice = defender.roll_dice();

        if (attacker_dice > defender_dice)
        {
            defender.is_alive = false;
            notify(defender.get_type());
        }
    }
}

void BattleVisitor::try_to_kill(Bear& defender)
{
    if (attacker->get_type() == "Orc")
    {
        int attacker_dice = attacker->roll_dice();
        int defender_dice = defender.roll_dice();

        if (attacker_dice > defender_dice)
        {
            defender.is_alive = false;
            notify(defender.get_type());
        }
    }
}

void BattleVisitor::try_to_kill(Knight& defender)
{
    if (attacker->get_type() == "Bear")
    {
        int attacker_dice = attacker->roll_dice();
        int defender_dice = defender.roll_dice();

        if (attacker_dice > defender_dice)
        {
            defender.is_alive = false;
            notify(defender.get_type());
        }
    }
}

void BattleVisitor::notify(const std::string& victim_type) const
{
    for (const auto& observer : observers)
    {
        observer->msg_kill(attacker->get_type(), victim_type);
    }
}