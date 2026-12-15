#pragma once
#include "BoardGame_Framework.h"
#include <vector>
class Four_In_A_Row : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
  
public:
    Four_In_A_Row();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class Four_ConsoleUI : public bgf::ConsoleUI<char> {
public:
       Four_ConsoleUI();
       std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
       std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};