#ifndef RANDOM_LEVEL_BUILDER_HPP
#define RANDOM_LEVEL_BUILDER_HPP

#include <algorithm>
#include <random>
#include <vector>
#include "level_builder.hpp"

template<int LevelCount>
class RandomLevelBuilder : private LevelBuilder {
    static_assert(LevelCount >= 0, "Level count must be non-negative");

public:
    bool has_next(int current_level) const
    {
        return LevelCount == 0 || current_level < LevelCount;
    }

    void build(GameField& field, RobotManager& robots,
               AbilitySystem& abilities, int level) const
    {
        const Position start{1, 1};
        robots.get_player()->move_to(start.x, start.y);

        std::mt19937 generator{std::random_device{}()};
        std::uniform_int_distribution<int> terrain(0, 4);
        std::vector<Position> free_cells;

        for (int y = 0; y < field.get_height(); ++y) {
            for (int x = 0; x < field.get_width(); ++x) {
                if (x == start.x && y == start.y)
                    continue;

                if (terrain(generator) == 0)
                    field.set_cell_type(x, y, CellType::Rough);

                free_cells.push_back(Position{x, y});
            }
        }

        std::shuffle(free_cells.begin(), free_cells.end(), generator);
        constexpr int enemy_count = 3;
        for (int i = 0; i < enemy_count; ++i) {
            const Position pos = free_cells[i];
            add_enemy(robots, pos.x, pos.y, abilities, level);
        }

        const int no_status_threshold = 70 - 5 * std::min(level - 1, 12);
        add_cell_statuses(field, robots, no_status_threshold);
    }

    const char* mode_name() const
    {
        return LevelCount == 0 ? "endless" : "random";
    }
    int level_limit() const
    {
        return LevelCount;
    }
};

#endif
