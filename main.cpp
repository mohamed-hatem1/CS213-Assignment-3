#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical-XO.h"
#include "Infinite_Board.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "memory_game.h"
#include "FiveByFive.h"
#include "WORD.h"
#include "Misere_game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include <iostream>


void infinite_board()
{
    auto ui = std::make_shared<ConsoleUI>();
    auto board = std::make_shared<Infinite_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void numerical_xo()
{
    auto board = std::make_shared<NumericalBoard>();
    auto ui = std::make_shared<NumericalUI>(board.get());
    auto players = ui->setup_players();
    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}
void sus_game()
{
	auto ui = std::make_shared<SUS_ConsoleUI>();
	auto board = std::make_shared<SUS_Board>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void four_in_a_row()
{
	auto ui = std::make_shared<Four_ConsoleUI>();
	auto board = std::make_shared<Four_In_A_Row>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void five_by_five() {
	auto ui = std::make_shared<FiveByFiveConsoleUI>();
	auto board = std::make_shared<FiveByFiveBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void word_game() {
	auto ui = std::make_shared<WordConsoleUI>();
	auto board = std::make_shared<WordBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void misere_game() {
	auto ui = std::make_shared<MisereConsoleUI>();
	auto board = std::make_shared<MisereBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void diamond_game() {
	auto ui = std::make_shared<DiamondConsoleUI>();
	auto board = std::make_shared<DiamondBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void four_by_four() {
	auto ui = std::make_shared<FourByFourUI>();
	auto board = std::make_shared<FourByFourBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}
void pyramid_game() {
	auto ui = std::make_shared<PyramidConsoleUI>();
	auto board = std::make_shared<PyramidBoard>();
	auto players = ui->setup_players();
	bgf::GameEngine<char> game(board, players, ui);
	game.run();
}

int main() {
	while (true) {
		std::cout << "\n==============================\n"
			<< "   FCAI Board Games Menu\n"
			<< "==============================\n"
			<< "1.Numerical-XO\n"
			<< "2.Infinite_Board\n"
			<< "3.Memory Game\n"
			<< "4.SUS\n"
			<< "5.Four-in-a-row\n"
			<< "6.Five-by-Five\n"
			<< "7.Word Game\n"
			<< "8.Misere Game\n"
			<< "9.Diamond Game\n"
			<< "10.Four-by-Four\n"
			<< "11.Pyramid Game\n"
            << "0.Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1:
            numerical_xo();
            break;
        case 2:
            infinite_board();
            break;
		case 3:
            play_memory();
			break;
		case 4:
            sus_game();
			break;
		case 5:
            four_in_a_row();
			break;
		case 6:
			five_by_five();
			break;
		case 7:
			word_game();
			break;
		case 8:
			misere_game();
			break;
		case 9:
			diamond_game();
			break;
		case 10:
			four_by_four();
			break;
		case 11:
			pyramid_game();
			break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}