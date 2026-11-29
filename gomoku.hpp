#pragma once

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

public:
    Gomoku(State first_turn);

    board_vector set_stone(char x, char y);

    State get_stone(board_vector board_vector) {
        State stone_color = this->game_board[board_vector.y][board_vector.x];
        return stone_color;
    }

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

Gomoku::Gomoku(State first_turn) {
    for (int i = 0; i < 19; ++i) {
        for (int j = 0; j < 19; ++j) {
            this->game_board[i][j] = State::blank;
        }
    }
    this->turn = first_turn;
    this->winner = State::blank;
}

board_vector Gomoku::set_stone(char x, char y) {
    int x_coordinate;
    int y_coordinate;

    switch (x) {
        case '1':
            x_coordinate = 0;
            break;

        case '2':
            x_coordinate = 1;
            break;

        case '3':
            x_coordinate = 2;
            break;

        case '4':
            x_coordinate = 3;
            break;

        case '5':
            x_coordinate = 4;
            break;

        case '6':
            x_coordinate = 5;
            break;

        case '7':
            x_coordinate = 6;
            break;

        case '8':
            x_coordinate = 7;
            break;

        case '9':
            x_coordinate = 8;
            break;

        case 'a':
            x_coordinate = 9;
            break;

        case 'b':
            x_coordinate = 10;
            break;

        case'c':
            x_coordinate = 11;
            break;

        case 'd':
            x_coordinate = 12;
            break;

        case 'e':
            x_coordinate = 13;
            break;

        case 'f':
            x_coordinate = 14;
            break;

        case 'g':
            x_coordinate = 15;
            break;

        case 'h':
            x_coordinate = 16;
            break;

        case 'i':
            x_coordinate = 17;
            break;

        case 'j':
            x_coordinate = 18;
            break;

        default:
            x_coordinate = -1;
            break;
    }

    switch (y) {
        case '1':
            y_coordinate = 0;
            break;

        case '2':
            y_coordinate = 1;
            break;

        case '3':
            y_coordinate = 2;
            break;

        case '4':
            y_coordinate = 3;
            break;

        case '5':
            y_coordinate = 4;
            break;

        case '6':
            y_coordinate = 5;
            break;

        case '7':
            y_coordinate = 6;
            break;

        case '8':
            y_coordinate = 7;
            break;

        case '9':
            y_coordinate = 8;
            break;

        case 'a':
            y_coordinate = 9;
            break;

        case 'b':
            y_coordinate = 10;
            break;

        case'c':
            y_coordinate = 11;
            break;

        case 'd':
            y_coordinate = 12;
            break;

        case 'e':
            y_coordinate = 13;
            break;

        case 'f':
            y_coordinate = 14;
            break;

        case 'g':
            y_coordinate = 15;
            break;

        case 'h':
            y_coordinate = 16;
            break;

        case 'i':
            y_coordinate = 17;
            break;

        case 'j':
            y_coordinate = 18;
            break;

        default:
            y_coordinate = -1;
            break;
    }

    if (x_coordinate == -1 || y_coordinate == -1) {
        board_vector last_move;
        last_move.x = -1;
        last_move.y = -1;
        return last_move;
    }

    if (this->game_board[y_coordinate][x_coordinate] == State::blank) {
        this->game_board[y_coordinate][x_coordinate] = this->turn;
    }

    board_vector last_move;
    last_move.x = x_coordinate;
    last_move.y = y_coordinate;
    return last_move;
}

void Gomoku::change_turn() {
    switch (this->turn) {
        case (State::black):
            this->turn = State::white;
            break;

        case (State::white):
            this->turn = State::black;
            break;

        default:
            std::exit(EXIT_FAILURE);
    }
}

void draw_game_board(Gomoku &game);

void check_winner(State game_board[19][19]);

board_vector wait_user_move(Gomoku &game);

board_vector quick_decision(Gomoku &game);

