#include "numerical-xo.h"
#include <iostream>
#include <limits>
static bool sum_is_15(int a, int b, int c) {
    if (a == 0 || b == 0 || c == 0) {
        return false;   
    }
    return (a + b + c == 15);
}
NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, 0) {
    for (int i = 0; i < 10; i++){
        used[i] = false;
    }  
}
bool NumericalBoard::is_used(int num) const{
    if (num < 1 || num > 9) {
        return false;  
    }
    return used[num];
    }

bool NumericalBoard::can_play_num(int num, int symbol) const{
    if (num < 1 || num > 9){
        return false;
    }
    if (used[num]) {
        return false;
    }
    if (symbol == 1){
        return (num % 2 == 1);
    }
    if (symbol == 2){
        return (num % 2 == 0);
  
    }
    return false;
}
bool NumericalBoard::update_board(const bgf::Move<int>& move){
    int r = move.get_x();
    int c = move.get_y();
    int num = move.get_symbol();
    if (!in_bounds(r, c) || board[r][c] != 0){
        return false;
    }
    int sym = (num % 2 == 1) ? 1: 2;
    if (!can_play_num(num, sym)) {
        return false;
    }
    board[r][c] = num;
    used[num] = true;
    n_moves++;
    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>& player) const{
    for (int i = 0; i < 3; i++){
        if (sum_is_15(board[i][0], board[i][1], board[i][2])){
            return true;
        }
        if (sum_is_15(board[0][i], board[1][i], board[2][i])){
            return true;
        }
    }
    if (sum_is_15(board[0][0], board[1][1], board[2][2])) {
       return true;
}    
    if (sum_is_15(board[0][2], board[1][1], board[2][0])) {
        return true;
}
    return false;
}
bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return (n_moves == 9 && !is_win(player));
}
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const{
    std::vector<bgf::Move<int>> moves;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++){
            if (board[r][c] == 0){
                for (int num = 1; num <= 9; num++){
                    if (can_play_num(num, symbol)) {
                        moves.push_back(bgf::Move<int>(r, c, num));
                    }
                }
            }

        }

    }
    return moves;
}
// ===================== NumericalUI===================
NumericalUI::NumericalUI(NumericalBoard* b) : bgf::ConsoleUI<int>(3), board(b){
}
std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
    bgf::PlayerType type1 = prompt_player_type("Player1");
    std::string name2 = prompt_player_name("Player 2 (Even: 2,4,6,8)");
    bgf::PlayerType type2 = prompt_player_type("Player2");
    std::shared_ptr<bgf::Player<int>> p1;
    std::shared_ptr<bgf::Player<int>> p2;
    if (type1 == bgf::PlayerType::RANDOM) {
        p1 = std::make_shared<bgf::RandomPlayer<int>>(name1, 1);
    }
    else{
        p1 = std::make_shared<bgf::Player<int>>(name1, 1, bgf::PlayerType::HUMAN);
    }
    if (type2 == bgf::PlayerType::RANDOM) {
        p2 = std::make_shared<bgf::RandomPlayer<int>>(name2, 2);
}
    else{
        p2 = std::make_shared<bgf::Player<int>>(name2, 2, bgf::PlayerType::HUMAN);
}
    return {p1, p2};}
std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player){
    int r, c, num;
    int sym = player.get_symbol();
    std::cout << "\n" << player.get_name();
    if (sym == 1){
        std::cout << " (Odd: 1,3,5,7,9)";
    }
    else{
        std::cout << " (Even: 2,4,6,8)";
    }
    std::cout << "| Available: ";
    for (int n = 1; n <= 9; n++){
        if (board != nullptr && board->can_play_num(n, sym)){
            std::cout << n <<"";
        }
    }
    std::cout << "\nEnter row (0-2), col (0-2), and number: ";
    while (!(std::cin >> r >> c >> num)){
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input, enter row col num: ";
    }
    return bgf::Move<int>(r, c, num);
}