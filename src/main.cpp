#include "Arena.h"
#include <iostream>
#include <thread>
#include <chrono>


int main()
{
    int sim_time = 2;
    auto& arena = Arena::get_instance();

    arena.create_random_npcs(50);

    std::cout << std::endl;

    arena.start_sim(sim_time);

    std::this_thread::sleep_for(std::chrono::seconds(sim_time));

    arena.stop_sim();

    arena.print_survivors_list();

    arena.save_to_file("../result.txt");
}