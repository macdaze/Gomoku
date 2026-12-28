#pragma once

#include "gomoku.hpp"

struct decided_position {
    int x;
    int y;
    int priority;
};

enum class direction {
    TopToBottom, TopLeftToBottomRight, TopRightToBottomLeft, LeftToRight
};

struct consecutive_position {
    int length;
    board_vector first_position;
    direction consecutive_direction;
    int priority;
};

decided_position search_critical_position(Gomoku &game);

decided_position quick_decision(Gomoku &game);

decided_position MCTS_search(Gomoku &game);