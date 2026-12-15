#include "WORD.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <fstream>
#include <cctype>

// ==================== XOBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    dictionary = load_words("dic.txt");
}

bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const{
    return checking();
}
bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(26*(9 - n_moves));

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                for (char s = 'A' ; s <= 'Z'; ++s)
                {
                    moves.emplace_back(i, j, s);
                }
            }
        }
    }
    return moves;
}

bool WordBoard::IsValidWord(int r , int c) const{
    int dr[4] = {0,1,1,1};
    int dc[4] = {1,0,1,-1};
    for (int d = 0; d < 4; ++d) {
        int r1 = r + dr[d];
        int c1 = c + dc[d];
        int r2 = r + 2 * dr[d];
        int c2 = c + 2 * dc[d];
        if (in_bounds(r2,c2) && board[r2][c2] != BLANK && board[r1][c1] != BLANK && board[r][c] != BLANK)
        {
        char x = board[r][c], y = board[r1][c1] , z= board[r2][c2];
            std::string word{x, y, z};
            if (dictionary.count(word)==1)
            {
                return true;
            }
        }
    }
return false;
}
bool WordBoard::checking()const{
    for (int i = 0; i < rows; ++i){
        for (int j = 0; j < columns; ++j)
        {
            if (IsValidWord(i,j)){
                return true;
            }
        }
    }
    return false;
}

// ==================== XOMinimaxPlayer ====================

// XOMinimaxPlayer::XOMinimaxPlayer(std::string name, char symbol)
//     : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
// }
//
// char XOMinimaxPlayer::opponent_symbol() const {
//     return (this->symbol == 'X') ? 'O' : 'X';
// }
//
// int XOMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
//     bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
//     bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);
//
//     if (sim_board.is_win(self_probe)) return 10 - depth;
//     if (sim_board.is_win(opp_probe)) return depth - 10;
//     if (sim_board.is_draw(self_probe)) return 0;
//
//     if (is_maximizing) {
//         int best_score = std::numeric_limits<int>::min();
//         for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
//             sim_board.update_board(move);
//             best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
//             sim_board.undo_move(move);
//         }
//         return best_score;
//     }
//     else {
//         int best_score = std::numeric_limits<int>::max();
//         for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
//             sim_board.update_board(move);
//             best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
//             sim_board.undo_move(move);
//         }
//         return best_score;
//     }
// }
//
// std::optional<bgf::Move<char>> XOMinimaxPlayer::choose_move() {
//     const bgf::Board<char>* board = this->get_board_ptr();
//     if (!board) return std::nullopt;
//
//     std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
//     if (!sim_board) return std::nullopt;
//
//     std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
//     if (candidates.empty()) return std::nullopt;
//
//     int best_score = std::numeric_limits<int>::min();
//     std::optional<bgf::Move<char>> best_move = std::nullopt;
//
//     for (const auto& move : candidates) {
//         sim_board->update_board(move);
//         int score = minimax(*sim_board, 0, false);
//         sim_board->undo_move(move);
//
//         if (score > best_score) {
//             best_score = score;
//             best_move = move;
//         }
//     }
//
//     return best_move;
// }

// ==================== XOConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        // case bgf::PlayerType::AI:
        //     return std::make_shared<XOMinimaxPlayer>(name, symbol);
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

std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    char symbol;
    std::cout << "\n" << player.get_name() << "enter x and y (0 to 2) and an Alphabet letter (A to Z): ";

    while (!(std::cin >> x >> y>> symbol) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(static_cast<unsigned char>(symbol))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2 and an Alphabet letter (A to Z): ";
    }
    symbol = std::toupper(static_cast<unsigned char>(symbol));
    return bgf::Move<char>(x, y, symbol);
}

//while (!(std::cin >> r >> c >> code) || r < 0 || r > 9 ||
// !std::isalpha(static_cast<unsigned char>(code))) {
//    std::cin.clear();
//   std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
// std::cout << "Invalid input. Try again: ";
//  }
//code = std::toupper(static_cast<unsigned char>(code));