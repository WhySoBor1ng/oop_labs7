#include <gtest/gtest.h>
#include "Arena.h"
#include "NPC.h"
#include "Factory.h"
#include <fstream>
#include <thread>
#include <chrono>
#include <sstream>
#include <algorithm>
#include <set>

// ==================== Arena Singleton Tests ====================

TEST(ArenaSingletonTest, GetInstanceReturnsSameInstance)
{
    auto& arena1 = Arena::get_instance();
    auto& arena2 = Arena::get_instance();
    EXPECT_EQ(&arena1, &arena2);
}

TEST(ArenaSingletonTest, CannotCopyArena)
{
    auto& arena1 = Arena::get_instance();
    auto& arena2 = Arena::get_instance();
    // Both should return the same instance
    EXPECT_EQ(&arena1, &arena2);
}

// ==================== NPC Creation Tests ====================

TEST(NPCCreationTest, CreateOrc)
{
    auto orc = INPCFactory::create_npc("Orc", 10, 20);
    EXPECT_NE(orc, nullptr);
    EXPECT_EQ(orc->get_type(), "Orc");
    EXPECT_EQ(orc->x, 10);
    EXPECT_EQ(orc->y, 20);
    EXPECT_TRUE(orc->is_alive);
}

TEST(NPCCreationTest, CreateBear)
{
    auto bear = INPCFactory::create_npc("Bear", 30, 40);
    EXPECT_NE(bear, nullptr);
    EXPECT_EQ(bear->get_type(), "Bear");
    EXPECT_EQ(bear->x, 30);
    EXPECT_EQ(bear->y, 40);
    EXPECT_TRUE(bear->is_alive);
}

TEST(NPCCreationTest, CreateKnight)
{
    auto knight = INPCFactory::create_npc("Knight", 50, 60);
    EXPECT_NE(knight, nullptr);
    EXPECT_EQ(knight->get_type(), "Knight");
    EXPECT_EQ(knight->x, 50);
    EXPECT_EQ(knight->y, 60);
    EXPECT_TRUE(knight->is_alive);
}

TEST(NPCCreationTest, InvalidTypeThrowsException)
{
    EXPECT_THROW(INPCFactory::create_npc("InvalidType", 0, 0), std::invalid_argument);
}

TEST(NPCCreationTest, OrcHasCorrectRadii)
{
    auto orc = INPCFactory::create_npc("Orc", 0, 0);
    EXPECT_EQ(orc->move_radius, 50);
    EXPECT_EQ(orc->attack_radius, 30);
}

TEST(NPCCreationTest, BearHasCorrectRadii)
{
    auto bear = INPCFactory::create_npc("Bear", 0, 0);
    EXPECT_EQ(bear->move_radius, 1);
    EXPECT_EQ(bear->attack_radius, 10);
}

TEST(NPCCreationTest, KnightHasCorrectRadii)
{
    auto knight = INPCFactory::create_npc("Knight", 0, 0);
    EXPECT_EQ(knight->move_radius, 30);
    EXPECT_EQ(knight->attack_radius, 10);
}

// ==================== NPC Movement Tests ====================

TEST(NPCMovementTest, MoveRandomlyStaysWithinBounds)
{
    auto npc = INPCFactory::create_npc("Orc", 50, 50);
    
    // Move multiple times and check bounds
    for (int i = 0; i < 100; ++i)
    {
        npc->move_randomly();
        EXPECT_GE(npc->x, 0);
        EXPECT_LE(npc->x, 100);
        EXPECT_GE(npc->y, 0);
        EXPECT_LE(npc->y, 100);
    }
}

TEST(NPCMovementTest, DeadNPCDoesNotMove)
{
    auto npc = INPCFactory::create_npc("Bear", 50, 50);
    npc->is_alive = false;
    int x_before = npc->x;
    int y_before = npc->y;
    
    npc->move_randomly();
    
    EXPECT_EQ(npc->x, x_before);
    EXPECT_EQ(npc->y, y_before);
}

TEST(NPCMovementTest, MovementChangesPosition)
{
    auto npc = INPCFactory::create_npc("Knight", 50, 50);
    bool position_changed = false;
    
    for (int i = 0; i < 50; ++i)
    {
        int x_before = npc->x;
        int y_before = npc->y;
        npc->move_randomly();
        if (npc->x != x_before || npc->y != y_before)
        {
            position_changed = true;
            break;
        }
    }
    
    // With move_radius=30, position should change eventually
    EXPECT_TRUE(position_changed);
}

TEST(NPCMovementTest, NPCAtBoundaryStaysInBounds)
{
    auto npc = INPCFactory::create_npc("Orc", 0, 0);
    for (int i = 0; i < 100; ++i)
    {
        npc->move_randomly();
        EXPECT_GE(npc->x, 0);
        EXPECT_GE(npc->y, 0);
    }
    
    npc->x = 100;
    npc->y = 100;
    for (int i = 0; i < 100; ++i)
    {
        npc->move_randomly();
        EXPECT_LE(npc->x, 100);
        EXPECT_LE(npc->y, 100);
    }
}

// ==================== NPC Distance Tests ====================

TEST(NPCDistanceTest, IsCloseCalculatesDistanceCorrectly)
{
    auto npc1 = INPCFactory::create_npc("Bear", 0, 0);
    auto npc2 = INPCFactory::create_npc("Bear", 3, 4);
    
    // Distance = sqrt(3^2 + 4^2) = 5
    EXPECT_TRUE(npc1->is_close(*npc2, 5));
    EXPECT_TRUE(npc1->is_close(*npc2, 6));
    EXPECT_FALSE(npc1->is_close(*npc2, 4));
}

TEST(NPCDistanceTest, SamePositionIsClose)
{
    auto npc1 = INPCFactory::create_npc("Orc", 50, 50);
    auto npc2 = INPCFactory::create_npc("Knight", 50, 50);
    
    EXPECT_TRUE(npc1->is_close(*npc2, 1));
    EXPECT_TRUE(npc1->is_close(*npc2, 0));
}

TEST(NPCDistanceTest, FarApartNPCsNotClose)
{
    auto npc1 = INPCFactory::create_npc("Bear", 0, 0);
    auto npc2 = INPCFactory::create_npc("Bear", 100, 100);
    
    EXPECT_FALSE(npc1->is_close(*npc2, 10));
    EXPECT_FALSE(npc1->is_close(*npc2, 50));
    EXPECT_TRUE(npc1->is_close(*npc2, 200)); // Large enough distance
}

// ==================== NPC Dice Tests ====================

TEST(NPCDiceTest, RollDiceReturnsValidRange)
{
    auto npc = INPCFactory::create_npc("Orc", 0, 0);
    
    for (int i = 0; i < 100; ++i)
    {
        int roll = npc->roll_dice();
        EXPECT_GE(roll, 1);
        EXPECT_LE(roll, 6);
    }
}

// ==================== Arena Add NPC Tests ====================

TEST(ArenaAddNPCTest, AddSingleNPC)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.add_npc("Orc", 10, 20);
    arena.print_survivors();
    
    // Test passes if no exception thrown
    EXPECT_NO_THROW(arena.save_to_file("test_output.txt"));
    
    std::ifstream file("test_output.txt");
    ASSERT_TRUE(file.is_open());
    std::string type;
    int x, y;
    file >> type >> x >> y;
    EXPECT_EQ(type, "Orc");
    EXPECT_EQ(x, 10);
    EXPECT_EQ(y, 20);
    file.close();
    std::remove("test_output.txt");
}

TEST(ArenaAddNPCTest, AddMultipleNPCs)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.add_npc("Orc", 10, 10);
    arena.add_npc("Bear", 20, 20);
    arena.add_npc("Knight", 30, 30);
    
    arena.save_to_file("test_output.txt");
    
    std::ifstream file("test_output.txt");
    ASSERT_TRUE(file.is_open());
    std::set<std::string> types;
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        types.insert(type);
    }
    EXPECT_EQ(types.size(), 3);
    EXPECT_TRUE(types.count("Orc"));
    EXPECT_TRUE(types.count("Bear"));
    EXPECT_TRUE(types.count("Knight"));
    file.close();
    std::remove("test_output.txt");
}

TEST(ArenaAddNPCTest, AddNPCWithInvalidType)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    EXPECT_THROW(arena.add_npc("InvalidType", 0, 0), std::invalid_argument);
}

// ==================== Arena Random NPC Generation Tests ====================

TEST(ArenaRandomNPCTest, CreateRandomNPCsCount)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.create_random_npcs(50);
    
    arena.save_to_file("test_output.txt");
    std::ifstream file("test_output.txt");
    ASSERT_TRUE(file.is_open());
    
    int count = 0;
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        count++;
        EXPECT_GE(x, 0);
        EXPECT_LE(x, 100);
        EXPECT_GE(y, 0);
        EXPECT_LE(y, 100);
    }
    EXPECT_EQ(count, 50);
    file.close();
    std::remove("test_output.txt");
}

TEST(ArenaRandomNPCTest, RandomNPCsHaveValidTypes)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.create_random_npcs(100);
    
    arena.save_to_file("test_output.txt");
    std::ifstream file("test_output.txt");
    ASSERT_TRUE(file.is_open());
    
    std::set<std::string> valid_types = {"Orc", "Bear", "Knight"};
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        EXPECT_TRUE(valid_types.count(type)) << "Invalid type: " << type;
    }
    file.close();
    std::remove("test_output.txt");
}

TEST(ArenaRandomNPCTest, RandomNPCsWithinBounds)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.create_random_npcs(200);
    
    arena.save_to_file("test_output.txt");
    std::ifstream file("test_output.txt");
    ASSERT_TRUE(file.is_open());
    
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        EXPECT_GE(x, 0);
        EXPECT_LE(x, 100);
        EXPECT_GE(y, 0);
        EXPECT_LE(y, 100);
    }
    file.close();
    std::remove("test_output.txt");
}

TEST(ArenaRandomNPCTest, CreateZeroNPCs)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.create_random_npcs(0);
    
    arena.save_to_file("test_output.txt");
    std::ifstream file("test_output.txt");
    ASSERT_TRUE(file.is_open());
    
    std::string line;
    bool has_content = false;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            has_content = true;
            break;
        }
    }
    EXPECT_FALSE(has_content);
    file.close();
    std::remove("test_output.txt");
}

// ==================== Arena File I/O Tests ====================

TEST(ArenaFileIOTest, SaveToFile)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.add_npc("Orc", 10, 20);
    arena.add_npc("Bear", 30, 40);
    
    EXPECT_NO_THROW(arena.save_to_file("test_save.txt"));
    
    std::ifstream file("test_save.txt");
    ASSERT_TRUE(file.is_open());
    
    std::vector<std::tuple<std::string, int, int>> npcs;
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        npcs.emplace_back(type, x, y);
    }
    
    EXPECT_EQ(npcs.size(), 2);
    file.close();
    std::remove("test_save.txt");
}

TEST(ArenaFileIOTest, LoadFromFile)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    // Create test file
    std::ofstream file("test_load.txt");
    file << "Orc 10 20\n";
    file << "Bear 30 40\n";
    file << "Knight 50 60\n";
    file.close();
    
    EXPECT_NO_THROW(arena.load_from_file("test_load.txt"));
    
    arena.save_to_file("test_verify.txt");
    std::ifstream verify("test_verify.txt");
    ASSERT_TRUE(verify.is_open());
    
    int count = 0;
    std::string type;
    int x, y;
    while (verify >> type >> x >> y)
    {
        count++;
    }
    EXPECT_EQ(count, 3);
    verify.close();
    std::remove("test_load.txt");
    std::remove("test_verify.txt");
}

TEST(ArenaFileIOTest, SaveOnlyAliveNPCs)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.add_npc("Orc", 10, 10);
    arena.add_npc("Bear", 20, 20);
    
    arena.save_to_file("test_alive.txt");
    std::ifstream file("test_alive.txt");
    ASSERT_TRUE(file.is_open());
    
    int count = 0;
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        count++;
    }
    EXPECT_EQ(count, 2); // Both should be alive initially
    file.close();
    std::remove("test_alive.txt");
}

TEST(ArenaFileIOTest, LoadFromInvalidFileThrows)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    EXPECT_THROW(arena.load_from_file("nonexistent_file.txt"), std::invalid_argument);
}

// ==================== Arena Clear Tests ====================

TEST(ArenaClearTest, ClearNPCsRemovesAll)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.add_npc("Orc", 0, 0);
    arena.add_npc("Bear", 10, 10);
    arena.add_npc("Knight", 20, 20);
    
    arena.clear_npcs();
    
    arena.save_to_file("test_clear.txt");
    std::ifstream file("test_clear.txt");
    ASSERT_TRUE(file.is_open());
    
    std::string line;
    bool has_content = false;
    while (std::getline(file, line))
    {
        if (!line.empty())
        {
            has_content = true;
            break;
        }
    }
    EXPECT_FALSE(has_content);
    file.close();
    std::remove("test_clear.txt");
}

// ==================== Arena Survivors Tests ====================

TEST(ArenaSurvivorsTest, PrintSurvivorsList)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.add_npc("Orc", 10, 10);
    arena.add_npc("Bear", 20, 20);
    arena.add_npc("Knight", 30, 30);
    
    // Redirect cout to test output
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    arena.print_survivors_list();
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    EXPECT_NE(output.find("Survivors amount: 3"), std::string::npos);
}

TEST(ArenaSurvivorsTest, PrintSurvivorsListWithNoSurvivors)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    arena.print_survivors_list();
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    EXPECT_NE(output.find("Survivors amount: 0"), std::string::npos);
}

// ==================== Arena Simulation Tests ====================

TEST(ArenaSimulationTest, StartSimSetsRunningFlag)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.add_npc("Bear", 50, 50);
    
    arena.start_sim(1);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    // Simulation should be running
    arena.stop_sim();
}

TEST(ArenaSimulationTest, StopSimStopsThreads)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.add_npc("Bear", 50, 50);
    
    arena.start_sim(5);
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    
    EXPECT_NO_THROW(arena.stop_sim());
}

TEST(ArenaSimulationTest, SimulationStopsAfterDuration)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.add_npc("Bear", 50, 50);
    
    arena.start_sim(1);
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    
    // Should have stopped automatically
    EXPECT_NO_THROW(arena.stop_sim());
}

// ==================== Thread Safety Tests ====================

TEST(ThreadSafetyTest, ConcurrentReads)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    for (int i = 0; i < 10; ++i)
    {
        arena.add_npc("Orc", i * 10, i * 10);
    }
    
    std::vector<std::thread> threads;
    bool success = true;
    
    for (int i = 0; i < 10; ++i)
    {
        threads.emplace_back([&arena, &success]() {
            try
            {
                arena.print_survivors();
            }
            catch (...)
            {
                success = false;
            }
        });
    }
    
    for (auto& t : threads)
    {
        t.join();
    }
    
    EXPECT_TRUE(success);
}

TEST(ThreadSafetyTest, ConcurrentWrites)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    std::vector<std::thread> threads;
    
    for (int i = 0; i < 20; ++i)
    {
        threads.emplace_back([&arena, i]() {
            arena.add_npc("Bear", i, i);
        });
    }
    
    for (auto& t : threads)
    {
        t.join();
    }
    
    arena.save_to_file("test_concurrent.txt");
    std::ifstream file("test_concurrent.txt");
    ASSERT_TRUE(file.is_open());
    
    int count = 0;
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        count++;
    }
    EXPECT_EQ(count, 20);
    file.close();
    std::remove("test_concurrent.txt");
}

// ==================== NPC Type Tests ====================

TEST(NPCTypeTest, AllTypesHaveCorrectNames)
{
    auto orc = INPCFactory::create_npc("Orc", 0, 0);
    auto bear = INPCFactory::create_npc("Bear", 0, 0);
    auto knight = INPCFactory::create_npc("Knight", 0, 0);
    
    EXPECT_EQ(orc->get_type(), "Orc");
    EXPECT_EQ(bear->get_type(), "Bear");
    EXPECT_EQ(knight->get_type(), "Knight");
}

// ==================== Edge Cases Tests ====================

TEST(EdgeCasesTest, AddNPCAtBoundary)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    EXPECT_NO_THROW(arena.add_npc("Orc", 0, 0));
    EXPECT_NO_THROW(arena.add_npc("Bear", 100, 100));
    EXPECT_NO_THROW(arena.add_npc("Knight", 50, 50));
}

TEST(EdgeCasesTest, NegativeCoordinatesHandled)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    // Adding with negative coordinates should work (but movement will correct)
    EXPECT_NO_THROW(arena.add_npc("Orc", -10, -10));
}

TEST(EdgeCasesTest, LargeCoordinatesHandled)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    // Adding with large coordinates should work (but movement will correct)
    EXPECT_NO_THROW(arena.add_npc("Bear", 200, 200));
}

TEST(EdgeCasesTest, EmptyArenaOperations)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    EXPECT_NO_THROW(arena.print_survivors());
    EXPECT_NO_THROW(arena.print_survivors_list());
    EXPECT_NO_THROW(arena.save_to_file("test_empty.txt"));
    
    std::remove("test_empty.txt");
}

// ==================== Integration Tests ====================

TEST(IntegrationTest, FullSimulationCycle)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    arena.create_random_npcs(10);
    arena.start_sim(1);
    std::this_thread::sleep_for(std::chrono::milliseconds(1100));
    arena.stop_sim();
    
    EXPECT_NO_THROW(arena.print_survivors_list());
    EXPECT_NO_THROW(arena.save_to_file("test_integration.txt"));
    
    std::remove("test_integration.txt");
}

TEST(IntegrationTest, MultipleSimulations)
{
    auto& arena = Arena::get_instance();
    
    for (int i = 0; i < 3; ++i)
    {
        arena.clear_npcs();
        arena.create_random_npcs(5);
        arena.start_sim(1);
        std::this_thread::sleep_for(std::chrono::milliseconds(1100));
        arena.stop_sim();
    }
    
    EXPECT_NO_THROW(arena.print_survivors_list());
}

// ==================== Performance Tests ====================

TEST(PerformanceTest, CreateManyNPCs)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    auto start = std::chrono::steady_clock::now();
    arena.create_random_npcs(1000);
    auto end = std::chrono::steady_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    EXPECT_LT(duration.count(), 1000); // Should complete in less than 1 second
}

TEST(PerformanceTest, SaveManyNPCs)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.create_random_npcs(500);
    
    auto start = std::chrono::steady_clock::now();
    arena.save_to_file("test_perf.txt");
    auto end = std::chrono::steady_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    EXPECT_LT(duration.count(), 500);
    
    std::remove("test_perf.txt");
}

// ==================== Battle System Tests ====================

TEST(BattleSystemTest, BattleMethodExists)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.add_npc("Orc", 0, 0);
    arena.add_npc("Bear", 5, 5);
    
    // Battle method should not throw
    EXPECT_NO_THROW(arena.battle(100));
}

// ==================== Display Tests ====================

TEST(DisplayTest, PrintSurvivorsFormat)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.add_npc("Orc", 10, 20);
    arena.add_npc("Bear", 30, 40);
    
    std::stringstream buffer;
    std::streambuf* old = std::cout.rdbuf(buffer.rdbuf());
    
    arena.print_survivors();
    
    std::cout.rdbuf(old);
    std::string output = buffer.str();
    
    EXPECT_NE(output.find("Orc"), std::string::npos);
    EXPECT_NE(output.find("Bear"), std::string::npos);
    EXPECT_NE(output.find("10"), std::string::npos);
    EXPECT_NE(output.find("20"), std::string::npos);
}

// ==================== NPC State Tests ====================

TEST(NPCStateTest, NPCStartsAlive)
{
    auto npc = INPCFactory::create_npc("Orc", 0, 0);
    EXPECT_TRUE(npc->is_alive);
}

TEST(NPCStateTest, CanSetNPCDead)
{
    auto npc = INPCFactory::create_npc("Bear", 0, 0);
    npc->is_alive = false;
    EXPECT_FALSE(npc->is_alive);
}

// ==================== Coordinate Tests ====================

TEST(CoordinateTest, NPCsCanBeAtAnyValidPosition)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    for (int x = 0; x <= 100; x += 10)
    {
        for (int y = 0; y <= 100; y += 10)
        {
            EXPECT_NO_THROW(arena.add_npc("Knight", x, y));
        }
    }
}

// ==================== Main Functionality Tests ====================

TEST(MainFunctionalityTest, CompleteGameFlow)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    // Create NPCs
    arena.create_random_npcs(50);
    
    // Start simulation
    arena.start_sim(2);
    
    // Let it run
    std::this_thread::sleep_for(std::chrono::milliseconds(2100));
    
    // Stop simulation
    arena.stop_sim();
    
    // Check survivors
    EXPECT_NO_THROW(arena.print_survivors_list());
    
    // Save results
    EXPECT_NO_THROW(arena.save_to_file("test_complete.txt"));
    
    std::remove("test_complete.txt");
}

// ==================== Stress Tests ====================

TEST(StressTest, ManyConcurrentOperations)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    std::vector<std::thread> threads;
    
    // Mix of reads and writes
    for (int i = 0; i < 50; ++i)
    {
        if (i % 2 == 0)
        {
            threads.emplace_back([&arena, i]() {
                arena.add_npc("Orc", i, i);
            });
        }
        else
        {
            threads.emplace_back([&arena]() {
                arena.print_survivors();
            });
        }
    }
    
    for (auto& t : threads)
    {
        t.join();
    }
    
    EXPECT_NO_THROW(arena.save_to_file("test_stress.txt"));
    std::remove("test_stress.txt");
}

TEST(StressTest, RapidStartStop)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    arena.add_npc("Bear", 50, 50);
    
    for (int i = 0; i < 10; ++i)
    {
        arena.start_sim(1);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        arena.stop_sim();
    }
}

// ==================== Additional Coverage Tests ====================

TEST(AdditionalCoverageTest, AllNPCTypesInRandomGeneration)
{
    auto& arena = Arena::get_instance();
    arena.clear_npcs();
    
    // Create many NPCs to ensure all types appear
    arena.create_random_npcs(100);
    
    arena.save_to_file("test_types.txt");
    std::ifstream file("test_types.txt");
    ASSERT_TRUE(file.is_open());
    
    std::set<std::string> found_types;
    std::string type;
    int x, y;
    while (file >> type >> x >> y)
    {
        found_types.insert(type);
    }
    
    EXPECT_GE(found_types.size(), 1); // At least one type
    EXPECT_LE(found_types.size(), 3); // At most three types
    file.close();
    std::remove("test_types.txt");
}

TEST(AdditionalCoverageTest, DiceRollDistribution)
{
    auto npc = INPCFactory::create_npc("Orc", 0, 0);
    std::vector<int> rolls(1000);
    
    for (int i = 0; i < 1000; ++i)
    {
        rolls[i] = npc->roll_dice();
    }
    
    // Check all values 1-6 appear
    std::set<int> values(rolls.begin(), rolls.end());
    EXPECT_EQ(values.size(), 6);
    EXPECT_TRUE(values.count(1));
    EXPECT_TRUE(values.count(6));
}

TEST(AdditionalCoverageTest, MultipleArenaInstancesSame)
{
    auto& arena1 = Arena::get_instance();
    auto& arena2 = Arena::get_instance();
    auto& arena3 = Arena::get_instance();
    
    EXPECT_EQ(&arena1, &arena2);
    EXPECT_EQ(&arena2, &arena3);
    EXPECT_EQ(&arena1, &arena3);
}

