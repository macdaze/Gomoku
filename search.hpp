#pragma once

#include "gomoku.hpp"

struct decided_position {
    int x;
    int y;
    int priority;
};

decided_position quick_decision(Gomoku &game);

decided_position MCTS_search(Gomoku &game);