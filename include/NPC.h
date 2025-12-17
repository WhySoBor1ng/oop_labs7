#ifndef NPC_H
#define NPC_H

#include <string>

class INPCVisitor;

class NPC
{
public:
    int x;
    int y;
    bool is_alive = true;
    int move_radius;
    int attack_radius;
public:
    NPC(int x, int y, int move_radius, int attack_radius);
    virtual ~NPC() = default;
public:
    virtual void accept(INPCVisitor& visitor) = 0;
public:
    virtual std::string get_type() const = 0;
public:
    bool is_close(const NPC& other, size_t distance) const;
public:
    void move_randomly();
    int roll_dice() const;
};

class Orc final: public NPC
{
public:
    Orc(int x, int y);
    ~Orc() override = default;

    void accept(INPCVisitor& visitor) override;
    std::string get_type() const override;
};

class Bear final: public NPC
{
public:
    Bear(int x, int y);
    ~Bear() override = default;

    void accept(INPCVisitor& visitor) override;
    std::string get_type() const override;
};

class Knight final: public NPC
{
public:
    Knight(int x, int y);
    ~Knight() override = default;

    void accept(INPCVisitor& visitor) override;
    std::string get_type() const override;
};

#endif //NPC_H