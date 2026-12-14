#include <filesystem>
#include <fstream>
#include <utility>
#include <set>
#include "save_system.hpp"


bool SaveSystem::save(const GameState& state, const std::string& filename) const
{
    const std::string temporary = filename + ".tmp";
    std::ofstream out(temporary);
    if (!out)
        return false;

    out << "OOP_ROBOTS 1\n";
    out << state.mode << ' ' << state.level_limit << ' ' << state.level << '\n';
    out << state.width << ' ' << state.height << ' ' << state.cells.size() << '\n';

    for (const CellState& cell : state.cells) {
        out << static_cast<int>(cell.type) << ' ' << cell.statuses.size() << '\n';
        for (const StatusState& status : cell.statuses)
            out << static_cast<int>(status.type) << ' ' << status.value << '\n';
    }

    out << state.robots.size() << '\n';
    for (const RobotState& r : state.robots) {
        out << static_cast<int>(r.team) << ' ' << r.position.x << ' ' << r.position.y << '\n';
        out << r.health << ' ' << r.max_health << ' ' << r.energy << ' ' << r.max_energy << '\n';
        out << r.attack << ' ' << r.speed << ' ' << r.movement_points << '\n';
        out << r.experience << ' ' << r.experience_to_level_up << ' '
            << r.rank << ' ' << r.pending_ability_choices << '\n';

        out << r.abilities.size() << '\n';
        for (const AbilityState& a : r.abilities)
            out << static_cast<int>(a.type) << ' ' << a.energy_cost << ' '
                << a.power << ' ' << a.radius << '\n';

        out << r.statuses.size() << '\n';
        for (const StatusState& s : r.statuses)
            out << static_cast<int>(s.type) << ' ' << s.value << '\n';
    }

    out.close();
    if (!out)
        return false;

    std::error_code error;
    std::filesystem::rename(temporary, filename, error);
    return !error;
}


bool SaveSystem::read_statuses(std::istream& in, std::vector<StatusState>& result, int count, bool for_cell) const
{
    if (count < 0 || (for_cell && count > 2))
        return false;

    std::set<int> seen;

    for (int i = 0; i < count; ++i) {
        int type, value;
        if (!(in >> type >> value))
            return false;

        if (type < static_cast<int>(StatusType::Slow) ||
            type > static_cast<int>(StatusType::Shield) || value <= 0)
            return false;

        StatusType status_type = static_cast<StatusType>(type);
        if (status_type == StatusType::Overload && value != 1)
            return false;

        if ((for_cell || status_type != StatusType::Shield) &&
            !seen.insert(type).second)
            return false;

        result.push_back({status_type, value});
    }
    return true;
}

bool SaveSystem::read_cells(std::istream& in, GameState& state) const
{
    int count;
    if (!(in >> state.width >> state.height >> count))
        return false;

    if (state.width < 10 || state.width > 30 ||
        state.height < 10 || state.height > 30 ||
        count != state.width * state.height)
        return false;

    for (int i = 0; i < count; ++i) {
        int type, status_count;
        if (!(in >> type >> status_count))
            return false;

        if (type < static_cast<int>(CellType::Normal) ||
            type > static_cast<int>(CellType::Blocked))
            return false;

        CellState cell;
        cell.type = static_cast<CellType>(type);
        if (!read_statuses(in, cell.statuses, status_count, true))
            return false;

        state.cells.push_back(std::move(cell));
    }
    return true;
}

bool SaveSystem::read_robot(std::istream& in, RobotState& r) const
{
    int team;
    if (!(in >> team >> r.position.x >> r.position.y
             >> r.health >> r.max_health >> r.energy >> r.max_energy
             >> r.attack >> r.speed >> r.movement_points
             >> r.experience >> r.experience_to_level_up
             >> r.rank >> r.pending_ability_choices))
        return false;

    if (team != static_cast<int>(Team::Player) &&
        team != static_cast<int>(Team::Enemy))
        return false;

    r.team = static_cast<Team>(team);

    if (r.max_health <= 0 || r.health < 0 || r.health > r.max_health ||
        r.max_energy <= 0 || r.energy < 0 || r.energy > r.max_energy ||
        r.attack <= 0 || r.speed <= 0 ||
        r.movement_points < 0 || r.movement_points > r.speed ||
        r.rank < 1 || r.experience < 0 ||
        r.experience >= r.experience_to_level_up ||
        r.pending_ability_choices < 0)
        return false;

    int ability_count;
    if (!(in >> ability_count) || ability_count < 0 || ability_count > 4)
        return false;

    std::set<int> seen;
    for (int i = 0; i < ability_count; ++i) {
        int type;
        AbilityState a;
        if (!(in >> type >> a.energy_cost >> a.power >> a.radius))
            return false;

        if (type < static_cast<int>(AbilityType::Heal) ||
            type > static_cast<int>(AbilityType::AreaAttack) ||
            !seen.insert(type).second || a.energy_cost <= 0)
            return false;

        a.type = static_cast<AbilityType>(type);
        switch (a.type) {
            case AbilityType::Heal:
                if (a.power <= 0 || a.radius != 0) return false;
                break;
            case AbilityType::Teleport:
                if (a.power != 0 || a.radius != 5) return false;
                break;
            case AbilityType::RangedAttack:
                if (a.power <= 0 || a.radius != 3) return false;
                break;
            case AbilityType::AreaAttack:
                if (a.power <= 0 || a.radius < 1) return false;
                break;
        }
        r.abilities.push_back(a);
    }

    int count;
    return (in >> count) && read_statuses(in, r.statuses, count, false);
}

bool SaveSystem::load(GameState& result, const std::string& filename) const
{
    std::ifstream in(filename);
    GameState candidate;
    std::string signature;
    int version = 0;

    if (!(in >> signature >> version) ||
        signature != "OOP_ROBOTS" || version != 1)
        return false;

    if (!(in >> candidate.mode >> candidate.level_limit >> candidate.level))
        return false;

    bool valid_mode =
    (candidate.mode == "fixed" && candidate.level_limit == 2) ||
    (candidate.mode == "random" && candidate.level_limit == 3) ||
    (candidate.mode == "endless" && candidate.level_limit == 0);

    if (!valid_mode || candidate.level < 1 ||
        (candidate.level_limit > 0 && candidate.level > candidate.level_limit))
        return false;

    if (!read_cells(in, candidate))
        return false;

    int count;
    if (!(in >> count) || count < 1 || count > candidate.width * candidate.height)
        return false;

    int players = 0;
    std::set<int> occupied;

    for (int i = 0; i < count; ++i) {
        RobotState r;
        if (!read_robot(in, r))
            return false;

        int x = r.position.x;
        int y = r.position.y;
        if (x < 0 || x >= candidate.width || y < 0 || y >= candidate.height)
            return false;

        int index = y * candidate.width + x;
        if (r.health > 0 &&
            (candidate.cells[index].type == CellType::Blocked || !occupied.insert(index).second))
            return false;

        if (r.team == Team::Player) {
            ++players;
            if (r.health == 0) return false;
        }

        candidate.robots.push_back(std::move(r));
    }

    if (players != 1)
        return false;

    in >> std::ws;
    if (in.bad() || !in.eof())
        return false;

    result = std::move(candidate);
    return true;
}
