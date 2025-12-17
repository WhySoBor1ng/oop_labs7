#include "Arena.h"

#include <iostream>
#include <fstream>
#include <random>
#include "Factory.h"
#include "Visitor.h"

Arena::Arena()
{
    observers.push_back(std::make_shared<IConsoleObserver>());
    observers.push_back(std::make_shared<FileObserver>());
}

Arena& Arena::get_instance()
{
    static Arena instance;
    return instance;
}

void Arena::add_npc(const std::string& type, int x, int y)
{
    std::lock_guard<std::shared_mutex> lock(npcs_mutex);
    npcs.push_back(INPCFactory::create_npc(type, x, y));
}

void Arena::save_to_file(const std::string& filename) const
{
    std::shared_lock<std::shared_mutex> lock(npcs_mutex);
    std::ofstream file(filename);
    if (!file.is_open())
    {
        throw std::invalid_argument("Unable to save data to file");
    }

    for (const auto& npc : npcs)
    {
        if (npc->is_alive)
        {
            file << npc->get_type() << ' ' << npc->x << ' ' << npc->y << std::endl;
        }
    }
}

void Arena::load_from_file(const std::string& filename)
{
    std::ifstream file(filename);
    if (!file.is_open())
    {
        throw std::invalid_argument("Unable to load data from file");
    }

    clear_npcs();

    int x;
    int y;
    std::string type;
    while (file >> type >> x >> y)
    {
        add_npc(type, x, y);
    }
}

void Arena::print_survivors() const
{
    std::shared_lock<std::shared_mutex> read_lock(npcs_mutex);
    std::lock_guard<std::mutex> cout_lock(cout_mutex);
    for (const auto& npc : npcs)
    {
        if (npc->is_alive)
        {
            std::cout << npc->get_type() << ' ' << npc->x << ' ' << npc->y << std::endl;
        }
    }
}

void Arena::print_survivors_list() const
{
    std::shared_lock<std::shared_mutex> read_lock(npcs_mutex);
    std::lock_guard<std::mutex> cout_lock(cout_mutex);
    std::cout << std::endl;
    int count = 0;
    for (const auto& npc : npcs)
    {
        if (npc->is_alive)
        {
            std::cout << npc->get_type() << ' ' << npc->x << ' ' << npc->y << std::endl;
            count++;
        }
    }
    std::cout << "Survivors amount: " << count << std::endl;
}

void Arena::battle(size_t distance)
{
    size_t start_range = 0;
    while (start_range <= distance)
    {
        print_survivors();

        std::lock_guard<std::shared_mutex> lock(npcs_mutex);
        for (auto& attacker : npcs)
        {
            for (auto& defender : npcs)
            {
                if (attacker != defender && attacker->is_alive && defender->is_alive)
                {
                    if (attacker->is_close(*defender, start_range))
                    {
                        BattleVisitor visitor(attacker, observers);
                        defender->accept(visitor);
                    }
                }
            }
        }

        start_range += 10;
    }

    save_to_file("../result.txt");
}

void Arena::clear_npcs()
{
    std::lock_guard<std::shared_mutex> lock(npcs_mutex);
    npcs.clear();
}

void Arena::create_random_npcs(int count)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 100);
    std::uniform_int_distribution<int> type_dist(0, 2);
    
    std::lock_guard<std::shared_mutex> lock(npcs_mutex);
    std::vector<std::string> types = {"Orc", "Bear", "Knight"};
    
    for (int i = 0; i < count; ++i)
    {
        int x = dist(gen);
        int y = dist(gen);
        npcs.push_back(INPCFactory::create_npc(types[type_dist(gen)], x, y));
    }
}

void Arena::start_sim(int duration)
{
    running = true;
    duration_seconds = duration;
    start_time = std::chrono::steady_clock::now();

    simulation_thread = std::thread([this](){ this->sim_loop(); });
    display_thread = std::thread([this](){ this->display_loop(); });
}

void Arena::stop_sim()
{
    running = false;
    if (simulation_thread.joinable())
    {
        simulation_thread.join();
    }
    if (display_thread.joinable())
    {
        display_thread.join();
    }
}

void Arena::sim_loop()
{
    while (running)
    {
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::steady_clock::now() - start_time).count();
        
        if (elapsed >= duration_seconds)
        {
            running = false;
            break;
        }

        std::lock_guard<std::shared_mutex> lock(npcs_mutex);

        for (auto& npc : npcs)
        {
            if (npc->is_alive)
            {
                npc->move_randomly();

                for (auto& target : npcs)
                {
                    if (npc != target && target->is_alive)
                    {
                        if (npc->is_close(*target, npc->attack_radius))
                        {
                            BattleVisitor visitor(npc, observers);
                            target->accept(visitor);
                        }
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void Arena::display_loop()
{
    while (running)
    {
        auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - start_time).count();
        
        if (elapsed >= duration_seconds)
        {
            running = false;
            break;
        }

        {
            std::lock_guard<std::mutex> cout_lock(cout_mutex);
            std::cout << "MAP" << std::endl;
        }
        print_survivors();
        {
            std::lock_guard<std::mutex> cout_lock(cout_mutex);
            std::cout << "END OF MAP" << std::endl;
            std::cout.flush();
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}