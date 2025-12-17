#ifndef ARENA_H
#define ARENA_H

#include <memory>
#include <vector>
#include <thread>
#include <mutex>
#include <shared_mutex>
#include <atomic>
#include <chrono>
#include "Observer.h"
#include "NPC.h"

class Arena final
{
private:
    std::vector<std::shared_ptr<NPC>> npcs;
    std::vector<std::shared_ptr<IObserver>> observers;

    mutable std::shared_mutex npcs_mutex;
    mutable std::mutex cout_mutex;

    std::thread simulation_thread;
    std::thread display_thread;
    std::atomic<bool> running = false;

    std::chrono::steady_clock::time_point start_time;
    int duration_seconds = 0;
private:
    Arena();
public:
    ~Arena() = default;
    Arena(const Arena&) = delete;
    Arena& operator=(const Arena&) = delete;
public:
    static Arena& get_instance();
public:
    void add_npc(const std::string& type, int x, int y);
public:
    void save_to_file(const std::string& filename) const ;
    void load_from_file(const std::string& filename);
public:
    void print_survivors() const;
public:
    void battle(size_t distance);
public:
    void clear_npcs();
public:
    void start_sim(int duration);
    void stop_sim();
    void sim_loop();
    void display_loop();
    void print_survivors_list() const;
    void create_random_npcs(int count);
};

#endif //ARENA_H