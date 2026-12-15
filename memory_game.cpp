#include "memory_game.h"
#include <vector>
#include <iostream>
#include <array>
#include <memory>


MemoryBoard::MemoryBoard() : Board(3, 3, BLANK) {}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {

    int row = move.get_x();
    int col = move.get_y();
    char symbol = move.get_symbol();

    if (row < 0 || row >= 3 || col < 0 || col >= 3 || board[row][col] != BLANK) {
        return false;
    }


    board[row][col] = symbol;


    n_moves++;


    return true;
}
bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    if (sym == BLANK) return false;
    for (int i = 0; i < 3; i++) {

        if ((board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) ||
            (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)) {
            return true;
        }
    }

    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }

    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}
bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {

    return (n_moves == 9 && !is_win(player));
}


std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> valid_moves;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {

                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }

    return valid_moves;
}


std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display_board = board;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (display_board[i][j] != BLANK) {
                display_board[i][j] = '?';
            }
        }
    }

    return display_board;
}




MemoryConsoleUI::MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        
        while (type == bgf::PlayerType::AI) {
            std::cout << "Smart AI is not available\n";
            std::cout << "Please choose 1 (Human) or 2 (Random Computer)\n\n";

            type = prompt_player_type(label);
        }

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int row, col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0 to 2): ";

    while (!(std::cin >> row >> col) || row < 0 || row > 2 || col < 0 || col > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(row, col, player.get_symbol());
}