#include "Misere_game.h"
#include <iostream>
#include <limits>

MisereBoard::MisereBoard() : bgf::Board<char>(3, 3, BLANK) {}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return false;
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) {
            return true;
        }
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) {
            return true;
        }
    }

    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) {
        return true;
    }
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) {
        return true;
    }

    return false;
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 9 && !is_lose(player)) {
        return true;
    }
    return false;
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }

    return moves;
}

MisereConsoleUI::MisereConsoleUI() : bgf::ConsoleUI<char>(3) {}

bgf::PlayerType MisereConsoleUI::prompt_player_type(const std::string& label) {
    int choice = 0;
    std::cout << "Choose " << label << " type:\n"
              << "1. Human\n"
              << "2. Random Computer\n> ";

    while (true) {
        if (std::cin >> choice && (choice == 1 || choice == 2)) {
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }

    if (choice == 2) {
        return bgf::PlayerType::RANDOM;
    }
    return bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    std::string nameX = prompt_player_name("Player X");
    bgf::PlayerType typeX = prompt_player_type("Player X");

    std::string nameO = prompt_player_name("Player O");
    bgf::PlayerType typeO = prompt_player_type("Player O");

    std::shared_ptr<bgf::Player<char>> p1;
    std::shared_ptr<bgf::Player<char>> p2;

    if (typeX == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<bgf::RandomPlayer<char>>(nameX, 'X');
    } else {
        p1 = std::make_shared<bgf::Player<char>>(nameX, 'X', bgf::PlayerType::HUMAN);
    }

    if (typeO == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<bgf::RandomPlayer<char>>(nameO, 'O');
    } else {
        p2 = std::make_shared<bgf::Player<char>>(nameO, 'O', bgf::PlayerType::HUMAN);
    }

    return { p1, p2 };
}

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers from 0 to 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}