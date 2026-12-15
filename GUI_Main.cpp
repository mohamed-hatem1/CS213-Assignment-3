#define NOMINMAX
#include <windows.h>
#include <array>
#include <cctype>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "FiveByFive.h"
#include "WORD.h"
#include "Misere_game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Numerical-XO.h"
#include "Infinite_Board.h"
#include "memory_game.h"

enum class MoveKind { Cell, Column, Letter, Number, Slide };

class Session {
public:
    virtual ~Session() = default;
    virtual MoveKind kind() const = 0;
    virtual bool play(int row, int column, int value, int fromRow, int fromColumn) = 0;
    virtual void computer_turn() = 0;
    virtual bool finished() const = 0;
    virtual int turn_symbol() const = 0;
    virtual std::string status() const = 0;
    virtual std::vector<std::vector<std::string>> cells() const = 0;
};

std::string to_text(char value) {
    return std::string(1, value);
}

std::string to_text(int value) {
    return value == 0 ? " " : std::to_string(value);
}

template <typename T>
class GameSession : public Session {
private:
    std::unique_ptr<bgf::GameEngine<T>> engine;
    MoveKind move_kind;

public:
    GameSession(std::shared_ptr<bgf::Board<T>> board,
                std::array<std::shared_ptr<bgf::Player<T>>, 2> players,
                MoveKind kind)
        : engine(std::make_unique<bgf::GameEngine<T>>(board, players, nullptr)),
          move_kind(kind) {
    }

    MoveKind kind() const override {
        return move_kind;
    }

    bool play(int row, int column, int value, int fromRow, int fromColumn) override {
        T symbol = engine->get_current_player().get_symbol();

        if (move_kind == MoveKind::Column) {
            return engine->submit_move(bgf::Move<T>(0, column, symbol));
        }
        if (move_kind == MoveKind::Letter || move_kind == MoveKind::Number) {
            return engine->submit_move(bgf::Move<T>(row, column, static_cast<T>(value)));
        }
        if (move_kind == MoveKind::Slide) {
            return engine->submit_move(bgf::Move<T>(row, column, symbol, fromRow, fromColumn));
        }
        return engine->submit_move(bgf::Move<T>(row, column, symbol));
    }

    void computer_turn() override {
        engine->step_ai();
    }

    bool finished() const override {
        return engine->get_status() != bgf::GameStatus::IN_PROGRESS;
    }

    int turn_symbol() const override {
        return static_cast<int>(engine->get_current_player().get_symbol());
    }

    std::string status() const override {
        if (finished()) {
            return engine->get_status_message();
        }
        return "Turn: " + engine->get_current_player().get_name();
    }

    std::vector<std::vector<std::string>> cells() const override {
        std::vector<std::vector<std::string>> grid;
        for (const auto& row : engine->get_board().get_display_matrix()) {
            std::vector<std::string> line;
            for (T value : row) {
                line.push_back(to_text(value));
            }
            grid.push_back(line);
        }
        return grid;
    }
};

template <typename T, typename BoardT>
std::unique_ptr<Session> make_game(bool vsComputer, MoveKind kind,
                                   const std::string& name1, T symbol1,
                                   const std::string& name2, T symbol2) {
    auto board = std::make_shared<BoardT>();

    std::shared_ptr<bgf::Player<T>> first =
        std::make_shared<bgf::Player<T>>(name1, symbol1, bgf::PlayerType::HUMAN);

    std::shared_ptr<bgf::Player<T>> second;
    if (vsComputer) {
        second = std::make_shared<bgf::RandomPlayer<T>>("Computer", symbol2);
    } else {
        second = std::make_shared<bgf::Player<T>>(name2, symbol2, bgf::PlayerType::HUMAN);
    }

    return std::make_unique<GameSession<T>>(
        board, std::array<std::shared_ptr<bgf::Player<T>>, 2>{ first, second }, kind);
}

struct GameInfo {
    std::string title;
    std::function<std::unique_ptr<Session>(bool)> create;
};

const std::vector<GameInfo> GAMES = {
    { "1. SUS", [](bool vsComputer) {
        return make_game<char, SUS_Board>(vsComputer, MoveKind::Cell, "Player S", 'S', "Player U", 'U'); } },
    { "2. Four-in-a-row", [](bool vsComputer) {
        return make_game<char, Four_In_A_Row>(vsComputer, MoveKind::Column, "Player X", 'X', "Player O", 'O'); } },
    { "3. 5x5 Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, FiveByFiveBoard>(vsComputer, MoveKind::Cell, "Player X", 'X', "Player O", 'O'); } },
    { "4. Word Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, WordBoard>(vsComputer, MoveKind::Letter, "Player 1", 'X', "Player 2", 'O'); } },
    { "5. Misere Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, MisereBoard>(vsComputer, MoveKind::Cell, "Player X", 'X', "Player O", 'O'); } },
    { "6. Diamond Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, DiamondBoard>(vsComputer, MoveKind::Cell, "Player X", 'X', "Player O", 'O'); } },
    { "7. 4x4 Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, FourByFourBoard>(vsComputer, MoveKind::Slide, "Player X", 'X', "Player O", 'O'); } },
    { "8. Pyramid Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, PyramidBoard>(vsComputer, MoveKind::Cell, "Player X", 'X', "Player O", 'O'); } },
    { "9. Numerical Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<int, NumericalBoard>(vsComputer, MoveKind::Number, "Player 1 (odd)", 1, "Player 2 (even)", 2); } },
    { "10. Infinity Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, Infinite_Board>(vsComputer, MoveKind::Cell, "Player X", 'X', "Player O", 'O'); } },
    { "11. Memory Tic-Tac-Toe", [](bool vsComputer) {
        return make_game<char, MemoryBoard>(vsComputer, MoveKind::Cell, "Player X", 'X', "Player O", 'O'); } }
};

const int ID_GAME = 1;
const int ID_TWO_PLAYERS = 2;
const int ID_COMPUTER = 3;
const int ID_VALUE = 4;
const int ID_CELL_BASE = 1000;

std::unique_ptr<Session> g_session;
std::vector<HWND> g_cells;
HWND g_combo;
HWND g_status;
HWND g_valueLabel;
HWND g_valueBox;
HFONT g_font;
int g_columns = 0;
bool g_vsComputer = true;
int g_fromRow = -1;
int g_fromColumn = -1;

void refresh() {
    auto grid = g_session->cells();
    for (int r = 0; r < static_cast<int>(grid.size()); ++r) {
        for (int c = 0; c < static_cast<int>(grid[r].size()); ++c) {
            SetWindowTextA(g_cells[r * g_columns + c], grid[r][c].c_str());
        }
    }
    SetWindowTextA(g_status, g_session->status().c_str());
}

void start_game(HWND hwnd) {
    int index = static_cast<int>(SendMessageA(g_combo, CB_GETCURSEL, 0, 0));
    g_session = GAMES[index].create(g_vsComputer);
    g_fromRow = -1;
    g_fromColumn = -1;

    for (HWND cell : g_cells) {
        DestroyWindow(cell);
    }
    g_cells.clear();

    auto grid = g_session->cells();
    int rows = static_cast<int>(grid.size());
    g_columns = static_cast<int>(grid[0].size());

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < g_columns; ++c) {
            HWND cell = CreateWindowA("BUTTON", " ", WS_VISIBLE | WS_CHILD,
                20 + c * 75, 100 + r * 75, 70, 70,
                hwnd, (HMENU)(INT_PTR)(ID_CELL_BASE + r * g_columns + c), nullptr, nullptr);
            SendMessageA(cell, WM_SETFONT, (WPARAM)g_font, TRUE);
            g_cells.push_back(cell);
        }
    }

    MoveKind kind = g_session->kind();
    bool needsValue = (kind == MoveKind::Letter || kind == MoveKind::Number);
    ShowWindow(g_valueLabel, needsValue ? SW_SHOW : SW_HIDE);
    ShowWindow(g_valueBox, needsValue ? SW_SHOW : SW_HIDE);
    SetWindowTextA(g_valueLabel, kind == MoveKind::Number ? "Number:" : "Letter:");
    SetWindowTextA(g_valueBox, kind == MoveKind::Number ? "1" : "A");

    refresh();
}

void on_cell_click(HWND hwnd, int row, int column) {
    if (g_session->finished()) {
        return;
    }

    MoveKind kind = g_session->kind();
    int value = 0;
    int fromRow = -1;
    int fromColumn = -1;

    if (kind == MoveKind::Letter || kind == MoveKind::Number) {
        char text[8] = { 0 };
        GetWindowTextA(g_valueBox, text, 8);

        if (kind == MoveKind::Letter) {
            if (!std::isalpha(static_cast<unsigned char>(text[0]))) {
                SetWindowTextA(g_status, "Type a letter from A to Z first");
                return;
            }
            value = std::toupper(static_cast<unsigned char>(text[0]));
        } else {
            value = std::atoi(text);
            bool oddTurn = (g_session->turn_symbol() == 1);
            bool oddNumber = (value % 2 == 1);
            if (value < 1 || value > 9 || oddTurn != oddNumber) {
                SetWindowTextA(g_status, "Player 1 uses odd numbers, Player 2 uses even numbers (1 to 9)");
                return;
            }
        }
    }

    if (kind == MoveKind::Slide) {
        if (g_fromRow < 0) {
            g_fromRow = row;
            g_fromColumn = column;
            SetWindowTextA(g_status, "Now click the cell you want to move to");
            return;
        }
        fromRow = g_fromRow;
        fromColumn = g_fromColumn;
        g_fromRow = -1;
        g_fromColumn = -1;
    }

    if (!g_session->play(row, column, value, fromRow, fromColumn)) {
        SetWindowTextA(g_status, "Invalid move, try again");
        return;
    }

    if (g_vsComputer) {
        g_session->computer_turn();
    }

    refresh();

    if (g_session->finished()) {
        MessageBoxA(hwnd, g_session->status().c_str(), "Game Over", MB_OK);
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (msg == WM_CREATE) {
        g_font = CreateFontA(34, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");

        g_combo = CreateWindowA("COMBOBOX", "",
            WS_VISIBLE | WS_CHILD | CBS_DROPDOWNLIST | WS_VSCROLL,
            20, 15, 200, 300, hwnd, (HMENU)(INT_PTR)ID_GAME, nullptr, nullptr);
        for (const GameInfo& game : GAMES) {
            SendMessageA(g_combo, CB_ADDSTRING, 0, (LPARAM)game.title.c_str());
        }
        SendMessageA(g_combo, CB_SETCURSEL, 0, 0);

        CreateWindowA("BUTTON", "2 Players", WS_VISIBLE | WS_CHILD,
            230, 14, 100, 28, hwnd, (HMENU)(INT_PTR)ID_TWO_PLAYERS, nullptr, nullptr);
        CreateWindowA("BUTTON", "Vs Computer", WS_VISIBLE | WS_CHILD,
            340, 14, 120, 28, hwnd, (HMENU)(INT_PTR)ID_COMPUTER, nullptr, nullptr);

        g_valueLabel = CreateWindowA("STATIC", "Letter:", WS_CHILD,
            20, 62, 60, 22, hwnd, nullptr, nullptr, nullptr);
        g_valueBox = CreateWindowA("EDIT", "A", WS_CHILD | WS_BORDER | ES_CENTER,
            85, 58, 35, 26, hwnd, (HMENU)(INT_PTR)ID_VALUE, nullptr, nullptr);
        SendMessageA(g_valueBox, EM_SETLIMITTEXT, 1, 0);

        g_status = CreateWindowA("STATIC", "", WS_VISIBLE | WS_CHILD,
            140, 62, 420, 22, hwnd, nullptr, nullptr, nullptr);

        start_game(hwnd);
        return 0;
    }

    if (msg == WM_COMMAND) {
        int id = LOWORD(wParam);

        if (id == ID_GAME && HIWORD(wParam) == CBN_SELCHANGE) {
            start_game(hwnd);
        } else if (id == ID_TWO_PLAYERS) {
            g_vsComputer = false;
            start_game(hwnd);
        } else if (id == ID_COMPUTER) {
            g_vsComputer = true;
            start_game(hwnd);
        } else if (id >= ID_CELL_BASE) {
            int index = id - ID_CELL_BASE;
            on_cell_click(hwnd, index / g_columns, index % g_columns);
        }
        return 0;
    }

    if (msg == WM_DESTROY) {
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "BoardGamesWindow";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowA("BoardGamesWindow", "FCAI Board Games",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 590, 620,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}