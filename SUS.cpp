#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUS_Board::SUS_Board()
	: bgf::Board<char>(3, 3, BLANK) {
}
bool SUS_Board::update_board(const bgf::Move<char>& move) {
	int x = move.get_x();
	int y = move.get_y();
	char player_symbol = move.get_symbol();
	if (!in_bounds(x, y) || board[x][y] != BLANK) {
		return false;
	}
	int old_score = count_scores();
	board[x][y] = player_symbol;
	++n_moves;
	int new_score = count_scores();
	int score_diff = new_score - old_score;
	if (score_diff > 0)
	{
		if (player_symbol == 'S')
		{
			score_S += score_diff;
		}
		else
		{
			score_U += score_diff;
		}
	}
	std::cout << "Score S: " << score_S << '\n';
	std::cout << "Score U: " << score_U << '\n';
	
	return true;
}
int SUS_Board::count_scores() const {
	int score = 0;
	for (int i = 0; i < 3; ++i) {
		if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') {
			score++;
		}
		if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') {
			score++;
		}
	}
	if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') {
		score++;
	}
	if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') {
		score++;
	}
	return score;
}
bool SUS_Board::is_win(const bgf::Player<char>& player) const
{
	
	if (n_moves == 9)
	{
		if (player.get_symbol() == 'S' && score_S > score_U) 
		{
			return true;
		}
		else if (player.get_symbol() == 'U' && score_U > score_S) 
		{
			return true;
		}
	}
    return false;
		
}bool SUS_Board::is_lose(const bgf::Player<char>& player) const {
	if (n_moves == 9)
	{
		if (player.get_symbol() == 'S' && score_S < score_U) 
		{
			return true;
		}
		else if (player.get_symbol() == 'U' && score_U < score_S) 
		{
			return true;
		}
	}
	return false;
}
bool SUS_Board::is_draw(const bgf::Player<char>& player) const {
	return n_moves == 9 && score_S == score_U;
}
std::vector<bgf::Move<char>> SUS_Board::get_valid_moves(char symbol) const {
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
SUS_ConsoleUI::SUS_ConsoleUI()
	: bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> SUS_ConsoleUI::setup_players() {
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
		case bgf::PlayerType::HUMAN:
		default:
			return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
		}
		};

	return {
		create_player("Player S", 'S'),
		create_player("Player U", 'U')
	};
}

std::optional<bgf::Move<char>> SUS_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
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