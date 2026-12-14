#ifndef APPLICATION_HPP
#define APPLICATION_HPP

struct GameState;

#include <optional>
#include "console_input.hpp"
#include "game_view.hpp"
#include "direction.hpp"
#include "game_state.hpp"

class Application{
    ConsoleInput input_;
    FieldRenderer renderer_;
    using View = GameView<ConfigurableRenderer>;

    template<class G> std::optional<GameState> play(G& game, bool new_game);
    Direction to_direction(Command command) const;
    bool to_ability_type(Command command, AbilityType& type) const;
    void run_loaded(GameState state);
public:
    void run();
};


#endif
