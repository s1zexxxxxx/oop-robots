#include <random>
#include <fstream>
#include <string>
#include <stdexcept>
#include <cstddef>
#include "level_builder.hpp"
#include "slow_status.hpp"
#include "overload_status.hpp"
#include "burning_status.hpp"
#include "shield_status.hpp"
#include "ability_system.hpp"

void LevelBuilder::add_enemy(RobotManager& robot_manager, int x, int y, AbilitySystem& abilities, int rank) const
{
    Robot enemy(kEnemyMaxHealth, kEnemyAttack, kEnemyMaxEnergy, kEnemySpeed, Team::Enemy, x, y);
    for (int current_rank = 1; current_rank < rank; ++current_rank)
        enemy.gain_experience(enemy.get_experience_to_level_up());
    std::random_device generator;
    std::uniform_int_distribution<int> choice(0,1);
    int value = choice(generator);
    if(value == 0)
        abilities.unlock(enemy, AbilityType::Heal);
    else 
        abilities.unlock(enemy, AbilityType::Teleport);
    robot_manager.add_robot(enemy);
}

void LevelBuilder::add_cell_statuses(GameField& field, const RobotManager& robot_manager, int no_status_threshold) const
{
    std::random_device generator;
    std::uniform_int_distribution<int> count_choice(0, 99);
    std::uniform_int_distribution<int> type_choice(0, 3);

    for(int row = 0; row < field.get_height(); ++row){
        for(int column = 0; column < field.get_width(); ++column){
            Cell& cell = field.get_cell(column, row);
            if(!cell.is_passable())
                continue;
            if(robot_manager.find_robot_at(column, row))
                continue;
            int value = count_choice(generator);
            std::size_t desired_count = 0;
            if(value < no_status_threshold)
                desired_count = 0;
            else if(value < kOneStatusThreshold)
                desired_count = 1;
            else 
                desired_count = 2;
            
            while(cell.get_statuses().size() < desired_count){
                auto& statuses = cell.get_statuses();
                switch (type_choice(generator)) {
                    case 0: statuses.add(SlowStatus{}); break;
                    case 1: statuses.add(OverloadStatus{}); break;
                    case 2: statuses.add(BurningStatus{kBurningTurns}); break;
                    case 3: statuses.add(ShieldStatus{kShieldAmount}); break;
}
            }
        }
    }
}

void LevelBuilder::build(GameField& field, RobotManager& robot_manager, AbilitySystem& abilities, int level) const
{

    const std::string filename = "level" + std::to_string(level) + ".txt";
    std::ifstream input(filename);
    if (!input)
        throw std::runtime_error("Cannot open " + filename);

    std::string row;
    int player_count = 0;
    int enemy_count = 0;

    for (int y = 0; y < field.get_height(); ++y) {
        if (!std::getline(input, row) ||
            row.size() != static_cast<std::size_t>(field.get_width()))
            throw std::runtime_error("Invalid map dimensions in " + filename);

        for (int x = 0; x < field.get_width(); ++x) {
            switch (row[x]) {
                case '.':
                    break;
                case '#':
                    field.set_cell_type(x, y, CellType::Blocked);
                    break;
                case '~':
                    field.set_cell_type(x, y, CellType::Rough);
                    break;
                case 'P':
                    robot_manager.get_player()->move_to(x, y);
                    ++player_count;
                    break;
                case 'E':
                    add_enemy(robot_manager, x, y, abilities);
                    ++enemy_count;
                    break;
                default:
                    throw std::runtime_error("Unknown map symbol in " + filename);
            }
        }
    }

    if (std::getline(input, row) || player_count != 1 || enemy_count == 0)
        throw std::runtime_error("Invalid level layout in " + filename);

    add_cell_statuses(field, robot_manager);
}

bool LevelBuilder::has_next(int current_level) const
{
    constexpr int kLevelCount = 2;
    return current_level < kLevelCount;
}

const char* LevelBuilder::mode_name() const
{
    return "fixed";
}
int LevelBuilder::level_limit() const
{
    return 2;
}
