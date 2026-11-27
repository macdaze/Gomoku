#include <stdio.h>
#include <iostream>
#include "gomoku.hpp"

using namespace std;

void draw_game_board(Gomoku& game) {
    cout << endl;

    cout << "    1 2 3 4 5 6 7 8 9 a b c d e f g h i j";

    cout << endl;

    const char y_scale[19] = {'1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};

    board_vector stone_position;

    for (int y = 0; y < 19; ++y) {         //　このループで、19路盤を描画
        cout << "  " << y_scale[y] << " ";
       for (int x = 1; x < 19; ++x) {
           stone_position.x = x;
           stone_position.y = y;
           switch (game.get_stone(stone_position)) {
               case State::blank:
                   cout << "+-";
                   break;

               case State::white:
                   cout << "◯-";
                   break;

               case State::black:
                   cout << "●-";
                   break;
           }
       }
        stone_position.x = 19;
        switch (game.get_stone(stone_position)) {        // XXX なぜか座標jjだけ、初期状態で黒石が置かれてる　なんで〜？
           case State::blank:
                cout << "+" << endl;
                break;

           case State::white:
                cout << "○" << endl;
                break;

           case State::black:
                cout << "●" << endl;
                break;
        }
    }

    cout << endl;

    switch (game.get_turn()) {
        case State::white:
            cout << "  White Turn" << endl;
            break;

        case State::black:
            cout << "  Black Turn" << endl;
            break;
    }
}

board_vector wait_user_move(Gomoku& game) {
   cout << "  X-coordinate:";
    char x_coordinate = 0;
   cin >> x_coordinate;

    cout << "  Y-coordinate:";
    char y_coordinate = 0;
    cin >> y_coordinate;

    game.set_stone(x_coordinate, y_coordinate);

    board_vector last_move;
    last_move.x = x_coordinate - '0';
    last_move.y = y_coordinate - '0';

    return last_move;
}


void check_winner(Gomoku& game, board_vector last_move) {
    State search_winner = State::blank;
    board_vector search_position;

    if (game.get_turn() == State::white) {
        int consecutive_stones = 0;
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x - j + i;
                search_position.y = last_move.y - j + i;
                if (game.get_stone(search_position) == State::white) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::white;
                consecutive_stones = 0;
                break;
            }
            consecutive_stones = 0;
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x;
                search_position.y = last_move.y - j + i;
                if (game.get_stone(search_position) == State::white) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::white;
                consecutive_stones = 0;
                break;
            }
            consecutive_stones = 0;
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x + j - i;
                search_position.y = last_move.y + j - i;
                if (game.get_stone(search_position) == State::white) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::white;
                consecutive_stones = 0;
                break;
            }
            consecutive_stones = 0;
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x + j - i;
                search_position.y = last_move.y;
                if (game.get_stone(search_position) == State::white) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::white;
                consecutive_stones = 0;
            }
            consecutive_stones = 0;
        }

    } else if (game.get_turn() == State::black) {

        int consecutive_stones = 0;
        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x - j + i;
                search_position.y = last_move.y -j + i;
                if (game.get_stone(search_position) == State::black) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::black;
                consecutive_stones = 0;
                break;
            }
            consecutive_stones = 0;
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x;
                search_position.y = last_move.y - j + i;
                if (game.get_stone(search_position) == State::black) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::black;
                consecutive_stones = 0;
                break;
            }
            consecutive_stones = 0;
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x + j - i;
                search_position.y = last_move.y + j - i;
                if (game.get_stone(search_position) == State::black) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::black;
                consecutive_stones = 0;
                break;
            }
            consecutive_stones = 0;
        }

        for (int i = 0; i < 5; ++i) {
            for (int j = 0; j < 5; ++j) {
                search_position.x = last_move.x + j - i;
                search_position.y = last_move.y;
                if (game.get_stone(search_position) == State::black) {
                    ++consecutive_stones;
                }
            }
            if (consecutive_stones == 5) {
                search_winner = State::black;
                consecutive_stones = 0;
            }
            consecutive_stones = 0;
        }
    }

    game.set_winner(search_winner);
}


int main() {
    State first_turn_color = State::black;
    Gomoku game(first_turn_color);

    draw_game_board(game);  // 碁盤を描画

    while (game.get_winner() == State::blank) {
        board_vector last_move = wait_user_move(game);

        check_winner(game, last_move);
        if (game.get_winner() != State::blank) {
            break;
        }

        game.change_turn();

        draw_game_board( game);

    }
     if (game.get_winner() == State::white) {
            cout << endl << endl;
            cout << R"(__        ___     _ _        __        ___       _)" << endl;
            cout << R"(\ \      / / |__ (_) |_ ___  \ \      / (_)_ __ | |)" << endl;
            cout << R"( \ \ /\ / /| '_ \| | __/ _ \  \ \ /\ / /| | '_ \| |)" << endl;
            cout << R"(  \ V  V / | | | | | ||  __/   \ V  V / | | | | |_|)" << endl;
            cout << R"(   \_/\_/  |_| |_|_|\__\___|    \_/\_/  |_|_| |_(_))" << endl;
            cout << endl << endl;
        } else if (game.get_winner() == State::black) {
            cout << endl << endl;
            cout << R"( ____  _            _     __        ___       _)" << endl;
            cout << R"(| __ )| | __ _  ___| | __ \ \      / (_)_ __ | |)" << endl;
            cout << R"(|  _ \| |/ _` |/ __| |/ /  \ \ /\ / /| | '_ \| |)" << endl;
            cout << R"(| |_) | | (_| | (__|   <    \ V  V / | | | | |_|)" << endl;
            cout << R"(|____/|_|\__,_|\___|_|\_\    \_/\_/  |_|_| |_(_)" << endl;
            cout << endl << endl;
        }
}
