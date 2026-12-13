#pragma once
#include "BoardGame_Framework.h" // Your bgf header
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FiveByFiveBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int TOTAL_MOVES = 24;
    int count_sequences_from (const int r, const int c,const char target) const{
        int dr[4] = {0,1,1,1};
        int dc[4] = {1,0,1,-1};
        int count = 0;

        for (int d = 0; d < 4; ++d) {
            int r1 = r + dr[d];
            int c1 = c + dc[d];
            int r2 = r + 2 * dr[d];
            int c2 = c + 2 * dc[d];
            if (in_bounds(r2, c2) && board[r][c] == target && board[r1][c1] == target && board[r2][c2] == target) {
                ++count;
                }
        }
        return count;
    }
    char opponent_symbol(char s) const { return s == 'X' ? 'O' : 'X'; }
    int score_of(char symbol) const;

public:
    FiveByFiveBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool is_lose (const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class FiveByFiveConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFiveConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};