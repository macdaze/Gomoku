#include <stdio.h>
#include <cstdlib>
#include <iostream>
#include <mpi.h>
#include "gomoku.hpp"
#include "search.hpp"

void draw_game_board(Gomoku &game) {
    std::cout << std::endl;

    std::cout << "    1 2 3 4 5 6 7 8 9 a b c d e f g h i j";

    std::cout << std::endl;

    const char y_scale[19] = {
        '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'
    };

    board_vector stone_position;

    for (int y = 0; y < 19; ++y) {
        //　このループで、19路盤を描画
        std::cout << "  " << y_scale[y] << " ";
        for (int x = 0; x < 18; ++x) {
            stone_position.x = x;
            stone_position.y = y;
            switch (game.get_stone(stone_position)) {
                case State::blank:
                    std::cout << "+-";
                    break;

                case State::white:
                    std::cout << "●-";
                    break;

                case State::black:
                    std::cout << "○-";
                    break;
            }
        }
        stone_position.x = 19;
        switch (game.get_stone(stone_position)) {
            // XXX なぜか座標jjだけ、初期状態で黒石が置かれてる　なんで〜？
            case State::blank:
                std::cout << "+" << std::endl;
                break;

            case State::white:
                std::cout << "○" << std::endl;
                break;

            case State::black:
                std::cout << "●" << std::endl;
                break;
        }
    }

    std::cout << std::endl;

    switch (game.get_turn()) {
        case State::white:
            std::cout << "  White Turn" << std::endl;
            break;

        case State::black:
            std::cout << "  Black Turn" << std::endl;
            break;
    }
}

board_vector wait_user_move(Gomoku &game) {
enter_coordinate:

    std::cout << "  X-coordinate:";
    char x_coordinate;
    std::cin >> x_coordinate;
    if (x_coordinate == 'q') {
        std::cout << std::endl << std::endl << "                 Goodbye!" << std::endl << std::endl;
        exit(EXIT_SUCCESS);
    }

    std::cout << "  Y-coordinate:";
    char y_coordinate;
    std::cin >> y_coordinate;
    if (y_coordinate == 'q') {
        std::cout << std::endl << std::endl << "                 Goodbye!" << std::endl << std::endl;
        exit(EXIT_SUCCESS);
    }

    board_vector last_move;
    last_move = game.char_set_stone(x_coordinate, y_coordinate);

    if (last_move.x == -1 || last_move.y == -1) {
        goto enter_coordinate;
    }

    return last_move;
}


void check_winner(Gomoku &game, board_vector last_move) {
    State search_winner = State::blank;
    board_vector search_position;

    int consecutive_stones = 0;
    for (int i = 0; i <= 5; ++i) {
        for (int j = 0; j <= 5; ++j) {
            search_position.x = last_move.x + j - i;
            search_position.y = last_move.y - j + i;
            if (search_position.x < 0 || search_position.x > 18 ||
                search_position.y < 0 || search_position.y > 18) {
                goto first_search_end;
            }
            if (game.get_stone(search_position) == game.get_turn()) {
                ++consecutive_stones;
            }
        first_search_end:

        }
        if (consecutive_stones == 5) {
            search_winner = game.get_turn();
            consecutive_stones = 0;
            break;
        }
        consecutive_stones = 0;
    }

    for (int i = 0; i <= 5; ++i) {
        for (int j = 0; j <= 5; ++j) {
            search_position.x = last_move.x;
            search_position.y = last_move.y - j + i;
            if (search_position.x < 0 || search_position.x > 18 ||
                search_position.y < 0 || search_position.y > 18) {
                goto second_search_end;
            }
            if (game.get_stone(search_position) == game.get_turn()) {
                ++consecutive_stones;
            }
        second_search_end:

        }
        if (consecutive_stones == 5) {
            search_winner = game.get_turn();
            consecutive_stones = 0;
            break;
        }
        consecutive_stones = 0;
    }

    for (int i = 0; i <= 5; ++i) {
        for (int j = 0; j <= 5; ++j) {
            search_position.x = last_move.x + j - i;
            search_position.y = last_move.y + j - i;
            if (search_position.x < 0 || search_position.x > 18 ||
                search_position.y < 0 || search_position.y > 18) {
                goto third_search_end;
            }
            if (game.get_stone(search_position) == game.get_turn()) {
                ++consecutive_stones;
            }
        third_search_end:

        }
        if (consecutive_stones == 5) {
            search_winner = game.get_turn();
            consecutive_stones = 0;
            break;
        }
        consecutive_stones = 0;
    }

    for (int i = 0; i <= 5; ++i) {
        for (int j = 0; j <= 5; ++j) {
            search_position.x = last_move.x + j - i;
            search_position.y = last_move.y;
            if (search_position.x < 0 || search_position.x > 18 ||
                search_position.y < 0 || search_position.y > 18) {
                goto fourth_search_end;
            }
            if (game.get_stone(search_position) == game.get_turn()) {
                ++consecutive_stones;
            }
        fourth_search_end:

        }
        if (consecutive_stones == 5) {
            search_winner = game.get_turn();
            consecutive_stones = 0;
        }
        consecutive_stones = 0;
    }
    game.set_winner(search_winner);
}


int main() {
    std::cout << "Which do you want to play against other players or play against bots?" << std::endl;
    std::cout << "Play against other players to type H" << std::endl;
    std::cout << "Play against bots to type B" << std::endl;
    std::cout << "Close this CLI application to q" << std::endl;
    char play_style;
    std::cin >> play_style;

    switch (play_style) {
        case 'H': {
            State first_turn_color = State::black;
            Gomoku game(first_turn_color);

            draw_game_board(game); // 碁盤を描画

            while (game.get_winner() == State::blank) {
                board_vector last_move = wait_user_move(game);

                check_winner(game, last_move);
                if (game.get_winner() != State::blank) {
                    break;
                }

                game.change_turn();

                draw_game_board(game);
            }

            draw_game_board(game);

            if (game.get_winner() == State::white) {
                std::cout << std::endl << std::endl;
                std::cout << R"(__        ___     _ _        __        ___       _)" << std::endl;
                std::cout << R"(\ \      / / |__ (_) |_ ___  \ \      / (_)_ __ | |)" << std::endl;
                std::cout << R"( \ \ /\ / /| '_ \| | __/ _ \  \ \ /\ / /| | '_ \| |)" << std::endl;
                std::cout << R"(  \ V  V / | | | | | ||  __/   \ V  V / | | | | |_|)" << std::endl;
                std::cout << R"(   \_/\_/  |_| |_|_|\__\___|    \_/\_/  |_|_| |_(_))" << std::endl;
                std::cout << std::endl << std::endl;
            } else if (game.get_winner() == State::black) {
                std::cout << std::endl << std::endl;
                std::cout << R"( ____  _            _     __        ___       _)" << std::endl;
                std::cout << R"(| __ )| | __ _  ___| | __ \ \      / (_)_ __ | |)" << std::endl;
                std::cout << R"(|  _ \| |/ _` |/ __| |/ /  \ \ /\ / /| | '_ \| |)" << std::endl;
                std::cout << R"(| |_) | | (_| | (__|   <    \ V  V / | | | | |_|)" << std::endl;
                std::cout << R"(|____/|_|\__,_|\___|_|\_\    \_/\_/  |_|_| |_(_))" << std::endl;
                std::cout << std::endl << std::endl;
            }
            break;
        }

        case 'B': {
            Gomoku bot_game{State::black};

            draw_game_board(bot_game);

            while (bot_game.get_winner() == State::blank) {
               board_vector last_move = wait_user_move(bot_game);

                check_winner(bot_game, last_move);
                if (bot_game.get_winner() != State::blank) {
                    break;
                }

                bot_game.change_turn();

                draw_game_board(bot_game);

                decided_position quick = quick_decision(bot_game);
                decided_position mcts = MCTS_search(bot_game);

                if (quick.priority > mcts.priority) {
                    bot_game.set_stone(quick.x, quick.y);
                    last_move.x = quick.x;
                    last_move.y = quick.y;
                } else {
                    bot_game.set_stone(mcts.x, mcts.y);
                    last_move.x = mcts.x;
                    last_move.y = mcts.y;
                }

                bot_game.change_turn();

                draw_game_board(bot_game);

                check_winner(bot_game, last_move);

                if (bot_game.get_winner() != State::blank) {
                    break;
                }
            }

            draw_game_board(bot_game);

            if (bot_game.get_winner() == State::black) {
                std::cout << std::endl << std::endl;
                std::cout << R"(__   __           __        ___       _)" << std::endl;
                std::cout << R"(\ \ / /__  _   _  \ \      / (_)_ __ | |)" << std::endl;
                std::cout << R"( \ V / _ \| | | |  \ \ /\ / /| | '_ \| |)" << std::endl;
                std::cout << R"(  | | (_) | |_| |   \ V  V / | | | | |_|)" << std::endl;
                std::cout << R"(  |_|\___/ \__,_|    \_/\_/  |_|_| |_(_))" << std::endl;
                std::cout << std::endl << std::endl;
            } else if (bot_game.get_winner() == State::white) {
                std::cout << std::endl << std::endl;
                std::cout << R"( ____        _    __        ___       _)" << std::endl;
                std::cout << R"(| __ )  ___ | |_  \ \      / (_)_ __ | |)" << std::endl;
                std::cout << R"(|  _ \ / _ \| __|  \ \ /\ / /| | '_ \| |)" << std::endl;
                std::cout << R"(| |_) | (_) | |_    \ V  V / | | | | |_|)" << std::endl;
                std::cout << R"(|____/ \___/ \__|    \_/\_/  |_|_| |_(_))" << std::endl;
                std::cout << std::endl << std::endl;
                std::cout << R"(＿人人人人人人人人人人人人人人人人人人人人人＿)" << std::endl;
                std::cout << R"(＞　君は、macdazeのアルゴリズムに敗れたのだ　＜)" << std::endl;
                std::cout << R"(￣Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^Y^￣)" << std::endl;
            }
            break;
        }

        case 'q': {
            break;
        }

        default : {
            break;
        }
    }

    exit(EXIT_SUCCESS);
}
