#define NOMINMAX
#include <windows.h>

#include <array>
#include <cctype>
#include <memory>
#include <string>
#include <vector>

#include "BoardGame_Framework.h"
#include "Numerical-XO.h"
#include "Infinite_Board.h"
#include "memory_game.h"
#include "SUS.h"
#include "Four-in-a-row.h"
#include "FiveByFive.h"
#include "WORD.h"
#include "Misere_game.h"
#include "Diamond_Game.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"

enum GameId {
    GAME_NUMERICAL, GAME_INFINITY, GAME_MEMORY, GAME_SUS, GAME_FOUR_IN_ROW,
    GAME_FIVE_BY_FIVE, GAME_WORD, GAME_MISERE, GAME_DIAMOND, GAME_FOUR_BY_FOUR,
    GAME_PYRAMID, GAME_COUNT
};

const char* GAME_NAMES[GAME_COUNT] = {
    "Numerical Tic-Tac-Toe", "Infinity Tic-Tac-Toe", "Memory Tic-Tac-Toe", "SUS",
    "Four-in-a-row", "5 x 5 Tic-Tac-Toe", "Word Tic-Tac-Toe", "Misere Tic-Tac-Toe",
    "Diamond Tic-Tac-Toe", "4 x 4 Tic-Tac-Toe", "Pyramid Tic-Tac-Toe"
};

constexpr int ID_VS_COMPUTER = 10;
constexpr int ID_BACK        = 11;
constexpr int ID_AGAIN       = 12;
constexpr int ID_MENU_GAME   = 100;
constexpr int ID_CELL        = 1000;
constexpr int ID_NUMBER      = 2000;

constexpr int CLIENT_W = 500;
constexpr int CLIENT_H = 580;
constexpr int GRID_Y   = 120;

HWND  g_hwnd;
HFONT g_font, g_cellFont, g_titleFont;

std::vector<HWND> g_menuControls;
std::vector<HWND> g_gameControls;
std::vector<std::vector<HWND>> g_cells;
std::vector<HWND> g_numberButtons;
HWND g_vsComputerBox, g_statusLabel, g_infoLabel, g_againButton, g_letterBox;

int  g_gameId = 0;
bool g_vsComputer = false;

std::unique_ptr<bgf::GameEngine<char>> g_game;
std::unique_ptr<bgf::GameEngine<int>>  g_numGame;
std::shared_ptr<NumericalBoard> g_numBoard;
std::shared_ptr<SUS_Board>      g_susBoard;

int g_selectedNumber = 0;
int g_fromRow = -1, g_fromCol = -1;

void UpdateScreen(const std::string& note = "");

HFONT MakeFont(int height, int weight) {
    return CreateFontA(height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY,
        DEFAULT_PITCH | FF_SWISS, "Segoe UI");
}

HWND MakeControl(std::vector<HWND>& list, const char* type, const char* text, DWORD style,
                 int x, int y, int w, int h, int id, HFONT font) {
    HWND ctrl = CreateWindowA(type, text, WS_VISIBLE | WS_CHILD | style, x, y, w, h,
                              g_hwnd, (HMENU)(INT_PTR)id, nullptr, nullptr);
    SendMessageA(ctrl, WM_SETFONT, (WPARAM)font, TRUE);
    list.push_back(ctrl);
    return ctrl;
}

std::string CellText(char c) { return std::string(1, c); }
std::string CellText(int v)  { return (v >= 1 && v <= 9) ? std::to_string(v) : ""; }

struct Snapshot {
    std::vector<std::vector<std::string>> cells;
    bgf::GameStatus status = bgf::GameStatus::IN_PROGRESS;
    std::string message;
    std::string turn;
};

template <class T>
Snapshot TakeSnapshot(const bgf::GameEngine<T>& game) {
    Snapshot s;
    s.status  = game.get_status();
    s.message = game.get_status_message();
    s.turn    = game.get_current_player().get_name();

    std::vector<std::vector<T>> matrix;
    if (s.status == bgf::GameStatus::IN_PROGRESS) matrix = game.get_board().get_display_matrix();
    else                                          matrix = game.get_board().get_board_matrix();

    for (const auto& row : matrix) {
        std::vector<std::string> textRow;
        for (T value : row) textRow.push_back(CellText(value));
        s.cells.push_back(textRow);
    }
    return s;
}

template <class T>
void LetComputerPlay(bgf::GameEngine<T>& game) {
    while (game.get_status() == bgf::GameStatus::IN_PROGRESS &&
           game.get_current_player().get_type() != bgf::PlayerType::HUMAN) {
        if (!game.step_ai()) break;
    }
}

bool IsOver() {
    if (g_numGame) return g_numGame->get_status() != bgf::GameStatus::IN_PROGRESS;
    return g_game->get_status() != bgf::GameStatus::IN_PROGRESS;
}

std::shared_ptr<bgf::Board<char>> MakeBoard(int gameId) {
    switch (gameId) {
    case GAME_INFINITY:     return std::make_shared<Infinite_Board>();
    case GAME_MEMORY:       return std::make_shared<MemoryBoard>();
    case GAME_SUS:          g_susBoard = std::make_shared<SUS_Board>(); return g_susBoard;
    case GAME_FOUR_IN_ROW:  return std::make_shared<Four_In_A_Row>();
    case GAME_FIVE_BY_FIVE: return std::make_shared<FiveByFiveBoard>();
    case GAME_WORD:         return std::make_shared<WordBoard>();
    case GAME_MISERE:       return std::make_shared<MisereBoard>();
    case GAME_DIAMOND:      return std::make_shared<DiamondBoard>();
    case GAME_FOUR_BY_FOUR: return std::make_shared<FourByFourBoard>();
    default:                return std::make_shared<PyramidBoard>();
    }
}

std::shared_ptr<bgf::Player<char>> MakeComputer(int gameId, const std::string& name, char symbol) {
    if (gameId == GAME_PYRAMID)      return std::make_shared<PyramidMinimaxPlayer>(name, symbol);
    if (gameId == GAME_FOUR_BY_FOUR) return std::make_shared<FourByFourAIPlayer>(name, symbol);
    return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
}

void BuildMenu() {
    MakeControl(g_menuControls, "STATIC", "FCAI Board Games", SS_CENTER,
                0, 20, CLIENT_W, 45, 0, g_titleFont);

    g_vsComputerBox = MakeControl(g_menuControls, "BUTTON", "Play against the computer",
                                  BS_AUTOCHECKBOX, 130, 75, 260, 26, ID_VS_COMPUTER, g_font);

    for (int i = 0; i < GAME_COUNT; ++i) {
        int x = 20 + (i % 2) * 245;
        int y = 120 + (i / 2) * 55;
        MakeControl(g_menuControls, "BUTTON", GAME_NAMES[i], 0, x, y, 225, 45, ID_MENU_GAME + i, g_font);
    }
}

void BuildGameScreen(int rows, int cols) {
    MakeControl(g_gameControls, "BUTTON", "Back to Menu", 0, 10, 10, 140, 32, ID_BACK, g_font);
    g_againButton = MakeControl(g_gameControls, "BUTTON", "Play Again", 0, 160, 10, 140, 32, ID_AGAIN, g_font);
    ShowWindow(g_againButton, SW_HIDE);
    g_statusLabel = MakeControl(g_gameControls, "STATIC", "", SS_CENTER, 0, 55, CLIENT_W, 25, 0, g_font);
    g_infoLabel   = MakeControl(g_gameControls, "STATIC", "", SS_CENTER, 0, 85, CLIENT_W, 25, 0, g_font);

    int cell = (cols <= 3) ? 100 : 65;
    int left = (CLIENT_W - cols * cell) / 2;
    g_cells.assign(rows, std::vector<HWND>(cols, nullptr));
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            g_cells[r][c] = MakeControl(g_gameControls, "BUTTON", "", 0,
                left + c * cell, GRID_Y + r * cell, cell, cell, ID_CELL + r * 10 + c, g_cellFont);

    int below = GRID_Y + rows * cell + 15;

    if (g_gameId == GAME_NUMERICAL) {
        for (int n = 1; n <= 9; ++n) {
            std::string text = std::to_string(n);
            g_numberButtons.push_back(MakeControl(g_gameControls, "BUTTON", text.c_str(), 0,
                10 + (n - 1) * 54, below, 48, 45, ID_NUMBER + n, g_font));
        }
    }
    if (g_gameId == GAME_WORD) {
        MakeControl(g_gameControls, "STATIC", "Letter:", 0, 150, below + 8, 60, 24, 0, g_font);
        g_letterBox = MakeControl(g_gameControls, "EDIT", "", WS_BORDER | ES_CENTER | ES_UPPERCASE,
                                  215, below + 4, 50, 32, 0, g_font);
        SendMessageA(g_letterBox, EM_SETLIMITTEXT, 1, 0);
    }
}

void ClearGameScreen() {
    for (HWND h : g_gameControls) DestroyWindow(h);
    g_gameControls.clear();
    g_cells.clear();
    g_numberButtons.clear();
    g_letterBox = nullptr;
    g_game.reset();
    g_numGame.reset();
    g_numBoard.reset();
    g_susBoard.reset();
}

void ShowMenu() {
    ClearGameScreen();
    for (HWND h : g_menuControls) ShowWindow(h, SW_SHOW);
}

void StartGame(int gameId, bool vsComputer) {
    ClearGameScreen();
    for (HWND h : g_menuControls) ShowWindow(h, SW_HIDE);

    g_gameId = gameId;
    g_vsComputer = vsComputer;
    g_selectedNumber = 0;
    g_fromRow = g_fromCol = -1;

    int rows, cols;

    if (gameId == GAME_NUMERICAL) {
        g_numBoard = std::make_shared<NumericalBoard>();
        auto p1 = std::make_shared<bgf::Player<int>>("Player 1 (odd)", 1, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<int>> p2;
        if (vsComputer) p2 = std::make_shared<bgf::RandomPlayer<int>>("Computer (even)", 2);
        else            p2 = std::make_shared<bgf::Player<int>>("Player 2 (even)", 2, bgf::PlayerType::HUMAN);

        std::array<std::shared_ptr<bgf::Player<int>>, 2> players = { p1, p2 };
        g_numGame = std::make_unique<bgf::GameEngine<int>>(g_numBoard, players, nullptr);
        rows = g_numBoard->get_rows();
        cols = g_numBoard->get_columns();
    }
    else {
        char s1 = 'X', s2 = 'O';
        if (gameId == GAME_SUS) { s1 = 'S'; s2 = 'U'; }

        auto board = MakeBoard(gameId);
        auto p1 = std::make_shared<bgf::Player<char>>(std::string("Player ") + s1, s1, bgf::PlayerType::HUMAN);
        std::shared_ptr<bgf::Player<char>> p2;
        if (vsComputer) p2 = MakeComputer(gameId, "Computer (" + std::string(1, s2) + ")", s2);
        else            p2 = std::make_shared<bgf::Player<char>>(std::string("Player ") + s2, s2, bgf::PlayerType::HUMAN);

        std::array<std::shared_ptr<bgf::Player<char>>, 2> players = { p1, p2 };
        g_game = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);
        rows = board->get_rows();
        cols = board->get_columns();
    }

    BuildGameScreen(rows, cols);
    UpdateScreen();
}

std::string DefaultInfo() {
    switch (g_gameId) {
    case GAME_SUS:
        return "Score S: " + std::to_string(g_susBoard->get_score_S()) +
               "      Score U: " + std::to_string(g_susBoard->get_score_U());
    case GAME_NUMERICAL:    return "Pick a number below, then click a cell";
    case GAME_WORD:         return "Type a letter in the box, then click a cell";
    case GAME_FOUR_IN_ROW:  return "Click a column to drop your mark";
    case GAME_FOUR_BY_FOUR: return "Click your piece, then an adjacent empty cell";
    case GAME_MEMORY:       return "Marks are hidden - remember them!";
    case GAME_INFINITY:     return "After 6 moves the oldest mark disappears";
    case GAME_FIVE_BY_FIVE: return "Most three-in-a-row lines wins (24 moves)";
    default:                return "";
    }
}

void UpdateScreen(const std::string& note) {
    Snapshot s = g_numGame ? TakeSnapshot(*g_numGame) : TakeSnapshot(*g_game);
    bool over = (s.status != bgf::GameStatus::IN_PROGRESS);

    for (size_t r = 0; r < s.cells.size(); ++r) {
        for (size_t c = 0; c < s.cells[r].size(); ++c) {
            SetWindowTextA(g_cells[r][c], s.cells[r][c].c_str());
            ShowWindow(g_cells[r][c], s.cells[r][c] == "#" ? SW_HIDE : SW_SHOW);
        }
    }

    std::string status = over ? s.message : "Turn: " + s.turn;
    SetWindowTextA(g_statusLabel, status.c_str());

    std::string info = note.empty() ? DefaultInfo() : note;
    if (over && g_gameId != GAME_SUS) info = "";
    SetWindowTextA(g_infoLabel, info.c_str());

    ShowWindow(g_againButton, over ? SW_SHOW : SW_HIDE);

    if (g_numGame) {
        bool oddTurn = (g_numGame->get_current_player().get_symbol() == 1);
        for (int n = 1; n <= 9; ++n) {
            bool allowed = !over && !g_numBoard->is_used(n) && ((n % 2 == 1) == oddTurn);
            EnableWindow(g_numberButtons[n - 1], allowed);
        }
    }
}

void PlayHumanMove(const bgf::Move<char>& move) {
    if (!g_game->submit_move(move)) {
        UpdateScreen("Invalid move, try again");
        return;
    }
    LetComputerPlay(*g_game);
    UpdateScreen();
}

void OnNumberClick(int n) {
    g_selectedNumber = n;
    UpdateScreen("Selected number " + std::to_string(n) + " - now click a cell");
}

void OnCellClick(int r, int c) {
    if (IsOver()) return;

    if (g_numGame) {
        if (g_selectedNumber == 0) { UpdateScreen("Pick a number first"); return; }
        if (!g_numGame->submit_move(bgf::Move<int>(r, c, g_selectedNumber))) {
            UpdateScreen("Invalid move, try again");
            return;
        }
        g_selectedNumber = 0;
        LetComputerPlay(*g_numGame);
        UpdateScreen();
        return;
    }

    char sym = g_game->get_current_player().get_symbol();

    if (g_gameId == GAME_FOUR_IN_ROW) {
        PlayHumanMove(bgf::Move<char>(0, c, sym));
    }
    else if (g_gameId == GAME_WORD) {
        char text[4] = {};
        GetWindowTextA(g_letterBox, text, 4);
        if (!std::isalpha((unsigned char)text[0])) {
            UpdateScreen("Type a letter (A-Z) in the box first");
            return;
        }
        PlayHumanMove(bgf::Move<char>(r, c, (char)std::toupper((unsigned char)text[0])));
    }
    else if (g_gameId == GAME_FOUR_BY_FOUR) {
        if (g_game->get_board().get_cell(r, c) == sym) {
            g_fromRow = r;
            g_fromCol = c;
            UpdateScreen("Piece selected - now click an adjacent empty cell");
        }
        else if (g_fromRow < 0) {
            UpdateScreen("Click one of your own pieces first");
        }
        else {
            int fromRow = g_fromRow, fromCol = g_fromCol;
            g_fromRow = g_fromCol = -1;
            PlayHumanMove(bgf::Move<char>(r, c, sym, fromRow, fromCol));
        }
    }
    else {
        PlayHumanMove(bgf::Move<char>(r, c, sym));
    }
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        g_hwnd = hwnd;
        g_font      = MakeFont(18, FW_NORMAL);
        g_cellFont  = MakeFont(40, FW_BOLD);
        g_titleFont = MakeFont(32, FW_BOLD);
        BuildMenu();
        return 0;

    case WM_COMMAND: {
        int id = LOWORD(wParam);

        if (id == ID_BACK) {
            ShowMenu();
        }
        else if (id == ID_AGAIN) {
            StartGame(g_gameId, g_vsComputer);
        }
        else if (id >= ID_MENU_GAME && id < ID_MENU_GAME + GAME_COUNT) {
            bool vsComputer = (SendMessageA(g_vsComputerBox, BM_GETCHECK, 0, 0) == BST_CHECKED);
            StartGame(id - ID_MENU_GAME, vsComputer);
        }
        else if (id > ID_NUMBER && id <= ID_NUMBER + 9) {
            OnNumberClick(id - ID_NUMBER);
        }
        else if (id >= ID_CELL && id < ID_CELL + 100) {
            OnCellClick((id - ID_CELL) / 10, (id - ID_CELL) % 10);
        }
        return 0;
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASSA wc = {};
    wc.lpfnWndProc   = WindowProc;
    wc.hInstance     = hInstance;
    wc.lpszClassName = "BoardGamesWindow";
    wc.hCursor       = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    RegisterClassA(&wc);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rect = { 0, 0, CLIENT_W, CLIENT_H };
    AdjustWindowRect(&rect, style, FALSE);

    HWND hwnd = CreateWindowA("BoardGamesWindow", "FCAI Board Games", style,
        CW_USEDEFAULT, CW_USEDEFAULT, rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, hInstance, nullptr);

    ShowWindow(hwnd, nCmdShow);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    return 0;
}
