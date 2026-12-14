#ifndef COMMAND_HPP
#define COMMAND_HPP

enum class Command{
    MoveUp, MoveDown, MoveRight, MoveLeft, Unknown, Quit, EndTurn, Heal, Teleport, RangedAttack, AreaAttack,
    StartFixed, StartRandom, StartEndless, Save, Load
};

#endif
