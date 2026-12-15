#include "Diamond_Game.h"
#include <iostream>
#include <limits>

DiamondBoard::DiamondBoard() : bgf::Board<char>(5, 5, BLANK) {}

bool DiamondBoard::check_line(char s, int len, int dx, int dy) const {
    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            bool ok = true;
            for (int k = 0; k < len; k++) {
                int nr = r + k * dx;
                int nc = c + k * dy;
                if (!in_bounds(nr, nc) || board[nr][nc] != s) {
                    ok = false;
                    break;
                }
            }
            if (ok) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    bool row3 = check_line(s, 3, 0, 1);
    bool col3 = check_line(s, 3, 1, 0);
    bool diag3 = check_line(s, 3, 1, 1);
    bool anti3 = check_line(s, 3, 1, -1);

    bool row4 = check_line(s, 4, 0, 1);
    bool col4 = check_line(s, 4, 1, 0);
    bool diag4 = check_line(s, 4, 1, 1);
    bool anti4 = check_line(s, 4, 1, -1);

    if (row3 && (col4 || diag4 || anti4)) return true;
    if (col3 && (row4 || diag4 || anti4)) return true;
    if (diag3 && (row4 || col4 || anti4)) return true;
    if (anti3 && (row4 || col4 || diag4)) return true;

    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    if (n_moves == 25 && !is_win(player)) {
        return true;
    }
    return false;
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int r = 0; r < 5; r++) {
        for (int c = 0; c < 5; c++) {
            if (board[r][c] == BLANK) {
                moves.emplace_back(r, c, symbol);
            }
        }
    }

    return moves;
}

DiamondConsoleUI::DiamondConsoleUI() : bgf::ConsoleUI<char>(3) {}

bgf::PlayerType DiamondConsoleUI::prompt_player_type(const std::string& label) {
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

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 4): ";

    while (!(std::cin >> r >> c) || r < 0 || r > 4 || c < 0 || c > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers from 0 to 4: ";
    }

    return bgf::Move<char>(r, c, player.get_symbol());
}