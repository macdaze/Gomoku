#pragma once

#include <cstdlib>

enum class State {
    blank, white, black
};

struct board_vector {
    int x;
    int y;
};

class Gomoku {
private:
    State game_board[19][19];

    State turn;

    State winner;

    board_vector last_move;

public:
    Gomoku(State first_turn);

    board_vector char_set_stone(char x, char y);

    void set_stone(int x, int y);

    State get_stone(board_vector board_vector);

    void change_turn();

    State get_turn() {
        return this->turn;
    }

    void set_winner(State winner) {
        this->winner = winner;
    }

    State get_winner() {
        return this->winner;
    }
};

void draw_game_board(Gomoku &game);

void check_winner(State game_board[19][19]);

board_vector wait_user_move(Gomoku &game);
