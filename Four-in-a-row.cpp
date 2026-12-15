#pragma once
#include <algorithm>
#include <iostream>
#include <limits>
#include "Four-in-a-row.h"

Four_In_A_Row::Four_In_A_Row()
	: bgf::Board<char>(6, 7, BLANK) {
}
bool  Four_In_A_Row::update_board(const bgf::Move<char>& move) {
	int y = move.get_y();
	char player_symbol = move.get_symbol();
	if (y < 0 || y >= 7)
	{
		return false;
	}
		for (int i = 5; i >= 0; i--)
		{
			if (board[i][y] == BLANK)
			{
				board[i][y] = player_symbol;
				++n_moves;
				return true;
			}
		}
		return false;
	
}
bool Four_In_A_Row::is_win(const bgf::Player<char>& player) const
{
	char target_symbol = player.get_symbol();

	for (int i = 5; i >= 0; --i)
	{
		for (int j = 0; j < 7; j++)
		{
			if ((j<4 && (board[i][j] == target_symbol && board[i][j+1] == target_symbol && board[i][j+2] == target_symbol && board[i][j + 3] == target_symbol) )||
				(i>2 && (board[i][j] == target_symbol && board[i-1][j] == target_symbol && board[i-2][j] == target_symbol && board[i - 3][j] == target_symbol)))
			{
				return true;

			}
			if (i > 2 && j < 4)
			{
				if ((board[i][j] == target_symbol && board[i - 1][j + 1] == target_symbol && board[i - 2][j + 2] == target_symbol && board[i - 3][j + 3] == target_symbol )) {
					return true;
				}

			}
		    if (i > 2 && j > 2)
			{
				if ((board[i][j] == target_symbol && board[i - 1][j - 1] == target_symbol && board[i - 2][j - 2] == target_symbol && board[i - 3][j - 3] == target_symbol )) {
					return true;
				}

			}
			
		}
	}
	return false;
}

bool Four_In_A_Row::is_draw(const bgf::Player<char>& player) const 
{
   return n_moves == 42 && !is_win(player);
}

std::vector<bgf::Move<char>> Four_In_A_Row::get_valid_moves(char symbol) const {
	std::vector<bgf::Move<char>> moves;

	for (int j = 0; j < columns; ++j) 
	{
	    for (int i = 5; i >= 0; --i) 
		{
		 
			if (board[i][j] == BLANK) 
			{
				moves.emplace_back(i, j, symbol);
				break;
			}
		}
	}
	return moves;
}


Four_ConsoleUI::Four_ConsoleUI()
	: bgf::ConsoleUI<char>(5) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Four_ConsoleUI::setup_players() {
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
		create_player("Player X", 'X'),
		create_player("Player O", 'O')
	};
}

std::optional<bgf::Move<char>> Four_ConsoleUI::get_human_move(const bgf::Player<char>& player)
{
	int y;
	std::cout << player.get_name() << " (" << player.get_symbol()
		<< "), enter y (0 to 6): ";

	while (!(std::cin >> y) || y < 0 || y >= 7) {
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		std::cout << "Invalid input.enter y (0 to 6): ";
	}

	return bgf::Move<char>(0, y, player.get_symbol());
}