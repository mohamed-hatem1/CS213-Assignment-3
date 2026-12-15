#include "FourByFour_Game.h"
#include <cmath>
#include <iostream>
#include <limits>
FourByFourBoard::FourByFourBoard() : bgf::Board<char>(4, 4, BLANK) {
    board[0][0] = 'X'; board[0][1] = 'O'; board[0][2] = 'X'; board[0][3] = 'O';
    board[3][0] = 'O'; board[3][1] = 'X'; board[3][2] = 'O'; board[3][3] = 'X';
}
bool FourByFourBoard::update_board(const bgf::Move<char>& move){
    if (!move.has_origin()) return false;
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[fx][fy] != sym ) return false;
    if (board[tx][ty] != BLANK) return false;
    if (std::abs(fx - tx) + std::abs(fy - ty) != 1) return false;
    board[tx][ty] = sym;
    board[fx][fy] = BLANK;
    ++n_moves;
    return true;
}
bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();
    int tx = move.get_x();
    int ty = move.get_y();
    char sym = move.get_symbol();
    if (!in_bounds(fx, fy) || !in_bounds(tx, ty)) return false;
    if (board[tx][ty] != sym || board[fx][fy] != BLANK) return false;
    board[fx][fy] = sym;
    board[tx][ty] = BLANK;
    --n_moves;
    return true;
}
bool FourByFourBoard::has_three_in_row(char sym) const {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c <= 1; ++c){
            if (board[r][c] == sym && board[r][c + 1] == sym && board[r][c + 2] == sym)
            return true;
        }
    }
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r <= 1; ++r){
            if (board[r][c] == sym && board[r + 1][c] == sym && board[r + 2][c] == sym)
            return true;
        }
    }
    for (int r = 0; r <= 1; ++r) {
        for (int c = 0; c <= 1; ++c){
            if (board[r][c] == sym && board[r + 1][c + 1] == sym && board[r + 2][c + 2] == sym)
            return true;
        }
        for (int c = 2; c < 4; ++c){
            if (board[r][c] == sym && board[r + 1][c - 1] == sym && board[r + 2][c - 2] == sym)
            return true;

        }
    }
    return false;
}
bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    return has_three_in_row(player.get_symbol());
}
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves >= MAX_MOVES && !is_win(player);
}
std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const{
    return std::make_unique<FourByFourBoard>(*this);
}
std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == symbol) {
                for (int d = 0; d < 4; ++d) {
                    int nr = r + dx[d];
                    int nc = c + dy[d];
                    if (in_bounds(nr, nc) && board[nr][nc] == BLANK){
                        moves.emplace_back(nr, nc, symbol, r, c);
                    }

                
                }
            }
        }
    }
    return moves;
}
FourByFourAIPlayer::FourByFourAIPlayer(std::string name, char symbol) : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {

}
char FourByFourAIPlayer::opponent_symbol() const{
    return (this->symbol == 'X') ? 'O' : 'X';

}
int FourByFourAIPlayer::count_pairs(const bgf::Board<char>& b, char sym) const{
    int pairs = 0;
    const auto& g = b.get_board_matrix();
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (g[r][c] == sym && g[r][c + 1] == sym) ++pairs;
}
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 3; ++r) {
            if (g[r][c] == sym && g[r + 1][c] == sym) ++pairs;
        }
    }
}
    return pairs;
}
std::optional<bgf::Move<char>> FourByFourAIPlayer::choose_move(){
    const bgf::Board<char>* b = this->get_board_ptr();
    if (!b) return std::nullopt;
    auto moves = b->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;
    bgf::Player<char> me(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp("Opp", opponent_symbol(), bgf::PlayerType::HUMAN);
    for (const auto& m : moves){
        auto sim = b->clone();
        if (sim && sim->update_board(m)) {
            if (sim->is_win(me)) return m;

        }
    }
    std::optional<bgf::Move<char>> best_move = moves[0];
    int best_score = std::numeric_limits<int>::min();
    for (const auto& m : moves) {
        auto sim = b->clone();
        if (!sim || !sim->update_board(m)) continue;
        bool opp_can_win_next = false;
        for (const auto& om : sim->get_valid_moves(opponent_symbol())){
            auto sim2 = sim->clone();
            if (sim2 && sim2->update_board(om) && sim2->is_win(opp)){
                opp_can_win_next = true;
                break;
            }
        }
        int score = count_pairs(*sim, this->symbol) * 10 - count_pairs(*sim, opponent_symbol()) * 8;
        if (opp_can_win_next) score -= 1000;
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}
FourByFourUI::FourByFourUI() : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourUI::setup_players(){
    auto make_p = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>>{
        std::string name = prompt_player_name(label);
        bgf::PlayerType t = prompt_player_type(label);
        if (t == bgf::PlayerType::RANDOM) return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        if (t == bgf::PlayerType::AI) return std::make_shared<FourByFourAIPlayer>(name, sym);
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };
    return { make_p("Player X", 'X'), make_p("Player O", 'O')};
}
std::optional<bgf::Move<char>> FourByFourUI::get_human_move(const bgf::Player<char>& player){
    int fx, fy, tx, ty;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ") enter from_x from_y to_x to_y (0..3): ";
    while (!(std::cin >> fx >> fy >> tx >> ty)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter 4 integers (0..3): ";
    }
    return bgf::Move<char>(tx, ty, player.get_symbol(), fx, fy);
}

    




