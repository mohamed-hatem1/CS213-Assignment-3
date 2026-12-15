#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Numerical-XO.h"
#include "Infinite_Board.h"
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

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. Numerical-XO\n"
            << "2. Infinite_Board\n"
            << "0. Exit\n"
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
        default:
            std::cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}