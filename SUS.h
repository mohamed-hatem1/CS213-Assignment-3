#pragma once
#include "BoardGame_Framework.h"
#include <vector>

class SUS_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_S = 0;
    int score_U = 0;

    int count_scores() const;

public:
    SUS_Board();
	int get_score_S() const { return score_S; }
	int get_score_U() const { return score_U; }
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

};
class SUS_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    SUS_ConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
