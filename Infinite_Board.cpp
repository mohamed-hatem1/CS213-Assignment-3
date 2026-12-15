#include "Infinite_Board.h"
#include <algorithm>
#include <iostream>
#include <limits>


Infinite_Board::Infinite_Board()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool Infinite_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char player_symbol = move.get_symbol();
    

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = player_symbol;
    ++n_moves;
     cells.push_back({ x, y });
    if (cells.size()>6)
    {
        auto first_cell = cells.front();
		board[first_cell.first][first_cell.second] = BLANK;
        cells.pop_front();

    }
    return true;
}
bool Infinite_Board::is_win(const bgf::Player<char>& player) const {
    char target_symbol = player.get_symbol();

    for (int i = 0; i < 3; ++i)
    {
        if ((board[i][0] == target_symbol && board[i][1] == target_symbol && board[i][2] == target_symbol) ||
            (board[0][i] == target_symbol && board[1][i] == target_symbol && board[2][i] == target_symbol))
        {
            return true;

        }
    }
    return (board[0][0] == target_symbol && board[1][1] == target_symbol && board[2][2] == target_symbol) ||
        (board[0][2] == target_symbol && board[1][1] == target_symbol && board[2][0] == target_symbol   );
    }
bool Infinite_Board::is_draw(const bgf::Player<char>& player) const {
    return false;
}

std::vector<bgf::Move<char>> Infinite_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;


    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) { 
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}



     ConsoleUI::ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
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

std::optional<bgf::Move<char>> ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.enter x and y (0 to 2): ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}