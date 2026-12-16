#define NOMINMAX
#include <windows.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <memory>
#include <string>
#include <type_traits>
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
    NUM_GAME, INFINITY_GAME, MEMORY_GAME, SUS_GAME, FOUR_ROW,
    FIVE_GAME, WORD_GAME, MISERE_GAME, DIAMOND_GAME, FOUR_GAME, PYRAMID_GAME, GAME_COUNT
};
const char* names[GAME_COUNT] = {
    "Numerical Tic-Tac-Toe", "Infinity Tic-Tac-Toe", "Memory Tic-Tac-Toe", "SUS",
    "Four-in-a-row", "5 x 5 Tic-Tac-Toe", "Word Tic-Tac-Toe", "Misere Tic-Tac-Toe",
    "Diamond Tic-Tac-Toe", "4 x 4 Tic-Tac-Toe", "Pyramid Tic-Tac-Toe"
};
constexpr int BACK_ID = 11, AGAIN_ID = 12, MENU_ID = 100, CELL_ID = 1000, NUMBER_ID = 2000;
constexpr int HUMAN_MODE = 0, RANDOM_MODE = 1, SMART_MODE = 2;
constexpr UINT_PTR BOT_TIMER = 1;

HWND windowHandle, choices[2], statusLabel, infoLabel, againButton, letterBox;
HFONT normalFont, titleFont, cellFont;
std::vector<HWND> menuControls, gameControls, numbers;
std::vector<std::vector<HWND>> cells;
std::unique_ptr<bgf::GameEngine<char>> game;
std::unique_ptr<bgf::GameEngine<int>> numGame;
std::shared_ptr<NumericalBoard> numBoard;
std::shared_ptr<SUS_Board> susBoard;
int gameId, selectedNumber, fromRow = -1, fromCol = -1;

HFONT MakeFont(int height, int weight) {
    return CreateFontA(height, 0, 0, 0, weight, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
}


struct Item { HWND handle; int x, y, w, h; };
std::vector<Item> layout;
size_t menuSize = 0;
int designHeight = 465;

HWND MakeControl(const char* type, const char* text, DWORD style,
    int x, int y, int w, int h, int id = 0, HFONT font = nullptr) {
    HWND ctrl = CreateWindowA(type, text, WS_VISIBLE | WS_CHILD | style, x, y, w, h,
        windowHandle, (HMENU)(INT_PTR)id, nullptr, nullptr);
    SendMessageA(ctrl, WM_SETFONT, (WPARAM)(font ? font : normalFont), TRUE);
    layout.push_back({ ctrl, x, y, w, h });
    (menuSize ? gameControls : menuControls).push_back(ctrl);
    return ctrl;
}

void ResizeScreen() {
    RECT area{};
    GetClientRect(windowHandle, &area);
    int width = area.right, height = area.bottom;
    if (width <= 0 || height <= 0) return;
    bool menu = gameControls.empty();
    int baseHeight = menu ? 465 : designHeight;
    double scale = std::min(width / 500.0, height / double(baseHeight));
    double sx = menu ? std::min(width / 500.0, scale * 1.35) : scale;
    int left = int((width - 500 * sx) / 2), top = int((height - baseHeight * scale) / 2);
    HFONT oldNormal = normalFont, oldTitle = titleFont, oldCell = cellFont;
    normalFont = MakeFont(int(18 * scale), FW_NORMAL);
    titleFont = MakeFont(int(32 * scale), FW_BOLD);
    cellFont = MakeFont(int(40 * scale), FW_BOLD);
    for (size_t i = 0; i < layout.size(); ++i) {
        auto a = layout[i];
        HFONT font = i == 0 ? titleFont : normalFont;
        int id = GetDlgCtrlID(a.handle);
        if (id >= CELL_ID && id < NUMBER_ID) font = cellFont;
        SendMessageA(a.handle, WM_SETFONT, (WPARAM)font, TRUE);
        if ((i < menuSize) == menu)
            MoveWindow(a.handle, left + int(a.x * sx), top + int(a.y * scale),
                int(a.w * sx), int(a.h * scale), TRUE);
    }
    DeleteObject(oldNormal);
    DeleteObject(oldTitle);
    DeleteObject(oldCell);
}

void BuildMenu() {
    MakeControl("STATIC", "FCAI Board Games", SS_CENTER, 0, 8, 500, 40, 0, titleFont);
    for (int i = 0; i < 2; ++i) {
        int x = 15 + i * 245;
        MakeControl("STATIC", i ? "Player 2" : "Player 1", SS_CENTER, x, 50, 75, 25);
        choices[i] = MakeControl("COMBOBOX", "", CBS_DROPDOWNLIST | WS_VSCROLL,
            x + 78, 47, 150, 125, 20 + i);
        for (const char* label : { "Human", "Random", "Smart AI" })
            SendMessageA(choices[i], CB_ADDSTRING, 0, (LPARAM)label);
        SendMessageA(choices[i], CB_SETCURSEL, 0, 0);
    }
    MakeControl("STATIC", "Smart AI: Pyramid and 4 x 4 only", SS_CENTER, 0, 84, 500, 24);
    for (int i = 0; i < GAME_COUNT; ++i)
        MakeControl("BUTTON", names[i], 0, 15 + i % 2 * 245, 115 + i / 2 * 57, 225, 46, MENU_ID + i);
    menuSize = layout.size();
}

std::shared_ptr<bgf::Board<char>> MakeBoard() {
    switch (gameId) {
    case INFINITY_GAME: return std::make_shared<Infinite_Board>();
    case MEMORY_GAME: return std::make_shared<MemoryBoard>();
    case SUS_GAME: susBoard = std::make_shared<SUS_Board>(); return susBoard;
    case FOUR_ROW: return std::make_shared<Four_In_A_Row>();
    case FIVE_GAME: return std::make_shared<FiveByFiveBoard>();
    case WORD_GAME: return std::make_shared<WordBoard>();
    case MISERE_GAME: return std::make_shared<MisereBoard>();
    case DIAMOND_GAME: return std::make_shared<DiamondBoard>();
    case FOUR_GAME: return std::make_shared<FourByFourBoard>();
    default: return std::make_shared<PyramidBoard>();
    }
}

template<class T>
std::shared_ptr<bgf::Player<T>> MakePlayer(int mode, T symbol, std::string name) {
    if (mode == RANDOM_MODE) return std::make_shared<bgf::RandomPlayer<T>>(name + " (Random)", symbol);
    if constexpr (std::is_same_v<T, char>) {
        if (mode == SMART_MODE) {
            if (gameId == PYRAMID_GAME) return std::make_shared<PyramidMinimaxPlayer>(name + " (AI)", symbol);
            return std::make_shared<FourByFourAIPlayer>(name + " (AI)", symbol);
        }
    }
    return std::make_shared<bgf::Player<T>>(name, symbol, bgf::PlayerType::HUMAN);
}

void BuildGameScreen(int rows, int cols) {
    MakeControl("BUTTON", "Back to Menu", 0, 10, 10, 140, 32, BACK_ID);
    againButton = MakeControl("BUTTON", "Play Again", 0, 160, 10, 140, 32, AGAIN_ID);
    statusLabel = MakeControl("STATIC", "", SS_CENTER, 0, 55, 500, 25);
    infoLabel = MakeControl("STATIC", "", SS_CENTER, 0, 85, 500, 25);
    int cell = std::min(105, 470 / cols), left = (500 - cols * cell) / 2;
    cells.assign(rows, std::vector<HWND>(cols));
    for (int r = 0; r < rows; ++r)
        for (int c = 0; c < cols; ++c)
            cells[r][c] = MakeControl("BUTTON", "", 0, left + c * cell, 120 + r * cell,
                cell, cell, CELL_ID + r * 10 + c, cellFont);
    int below = 135 + rows * cell;
    designHeight = below + 5;
    if (numGame) {
        designHeight += 55;
        for (int n = 1; n <= 9; ++n)
            numbers.push_back(MakeControl("BUTTON", std::to_string(n).c_str(), 0,
                10 + (n - 1) * 54, below, 48, 45, NUMBER_ID + n));
    }
    if (gameId == WORD_GAME) {
        designHeight += 45;
        MakeControl("STATIC", "Letter:", 0, 150, below + 8, 60, 24);
        letterBox = MakeControl("EDIT", "", WS_BORDER | ES_CENTER | ES_UPPERCASE, 215, below, 50, 32);
        SendMessageA(letterBox, EM_SETLIMITTEXT, 1, 0);
    }
    ResizeScreen();
}

void ClearGameScreen() {
    KillTimer(windowHandle, BOT_TIMER);
    for (HWND h : gameControls) DestroyWindow(h);
    layout.resize(menuSize);
    gameControls.clear();
    cells.clear();
    numbers.clear();
    letterBox = nullptr;
    game.reset(); numGame.reset(); numBoard.reset(); susBoard.reset();
    selectedNumber = 0;
    fromRow = fromCol = -1;
}

std::string DefaultInfo() {
    switch (gameId) {
    case SUS_GAME: return "Score S: " + std::to_string(susBoard->get_score_S()) +
        "      Score U: " + std::to_string(susBoard->get_score_U());
    case NUM_GAME: return "Pick a number below, then click a cell";
    case WORD_GAME: return "Type a letter in the box, then click a cell";
    case FOUR_ROW: return "Click a column to drop your mark";
    case FOUR_GAME: return "Click your piece, then an adjacent empty cell";
    case MEMORY_GAME: return "Marks are hidden - remember them!";
    case INFINITY_GAME: return "After 6 moves the oldest mark disappears";
    case FIVE_GAME: return "Most three-in-a-row lines wins (24 moves)";
    default: return "";
    }
}

std::string CellText(char c) { return std::string(1, c); }
std::string CellText(int n) { return n >= 1 && n <= 9 ? std::to_string(n) : ""; }

template<class T>
bool HumanTurn(const bgf::GameEngine<T>& engine) {
    return engine.get_status() == bgf::GameStatus::IN_PROGRESS &&
        engine.get_current_player().get_type() == bgf::PlayerType::HUMAN;
}

template<class T>
void UpdateScreen(const bgf::GameEngine<T>& engine, std::string note = "") {
    bool over = engine.get_status() != bgf::GameStatus::IN_PROGRESS;
    bool human = HumanTurn(engine);
    const auto& player = engine.get_current_player();
    auto matrix = over ? engine.get_board().get_board_matrix() : engine.get_board().get_display_matrix();
    for (size_t r = 0; r < cells.size(); ++r)
        for (size_t c = 0; c < cells[r].size(); ++c) {
            std::string text = CellText(matrix[r][c]);
            SetWindowTextA(cells[r][c], text.c_str());
            ShowWindow(cells[r][c], text == "#" ? SW_HIDE : SW_SHOW);
        }
    std::string status = over ? engine.get_status_message() : "Turn: " + player.get_name();
    SetWindowTextA(statusLabel, status.c_str());
    if (note.empty() && (human || gameId == SUS_GAME)) note = DefaultInfo();
    SetWindowTextA(infoLabel, note.c_str());
    ShowWindow(againButton, over ? SW_SHOW : SW_HIDE);
    if (letterBox) EnableWindow(letterBox, human);
    if (numGame)
        for (int n = 1; n <= 9; ++n)
            EnableWindow(numbers[n - 1], human && !numBoard->is_used(n) &&
                (n % 2 == 1) == (player.get_symbol() == 1));
  
    if (!over && !human) SetTimer(windowHandle, BOT_TIMER, 500, nullptr);
}

void StartGame(int id) {
    int a = int(SendMessageA(choices[0], CB_GETCURSEL, 0, 0));
    int b = int(SendMessageA(choices[1], CB_GETCURSEL, 0, 0));
    if ((a == SMART_MODE || b == SMART_MODE) && id != FOUR_GAME && id != PYRAMID_GAME) {
        MessageBoxA(windowHandle, "Choose Human or Random for this game.", "Smart AI unavailable", MB_OK);
        return;
    }
    ClearGameScreen();
    for (HWND h : menuControls) ShowWindow(h, SW_HIDE);
    gameId = id;
    if (id == NUM_GAME) {
        numBoard = std::make_shared<NumericalBoard>();
        auto players = std::array{ MakePlayer(a, 1, "Player 1 (odd)"), MakePlayer(b, 2, "Player 2 (even)") };
        numGame = std::make_unique<bgf::GameEngine<int>>(numBoard, players, nullptr);
        BuildGameScreen(numBoard->get_rows(), numBoard->get_columns());
        UpdateScreen(*numGame);
    }
    else {
        auto board = MakeBoard();
        char first = id == SUS_GAME ? 'S' : 'X', second = id == SUS_GAME ? 'U' : 'O';
        auto players = std::array{ MakePlayer(a, first, std::string("Player ") + first),
                                  MakePlayer(b, second, std::string("Player ") + second) };
        game = std::make_unique<bgf::GameEngine<char>>(board, players, nullptr);
        BuildGameScreen(board->get_rows(), board->get_columns());
        UpdateScreen(*game);
    }
}

template<class T>
void ComputerTurn(bgf::GameEngine<T>& engine) {
    if (HumanTurn(engine) || engine.get_status() != bgf::GameStatus::IN_PROGRESS) return;
    if (engine.step_ai()) UpdateScreen(engine);
    else {
        SetWindowTextA(infoLabel, "Computer could not play. Check valid moves.");
        ShowWindow(againButton, SW_SHOW);
    }
}

void OnCellClick(int r, int c) {
    if (numGame) {
        if (!HumanTurn(*numGame)) return;
        if (!selectedNumber) return UpdateScreen(*numGame, "Pick a number first");
        if (!numGame->submit_move(bgf::Move<int>(r, c, selectedNumber)))
            return UpdateScreen(*numGame, "Invalid move, try again");
        selectedNumber = 0;
        return UpdateScreen(*numGame);
    }
    if (!game || !HumanTurn(*game)) return;
    char sym = game->get_current_player().get_symbol();
    if (gameId == FOUR_ROW) r = 0;
    if (gameId == WORD_GAME) {
        char text[4]{};
        GetWindowTextA(letterBox, text, 4);
        unsigned char ch = static_cast<unsigned char>(text[0]);
        if (!std::isalpha(ch)) return UpdateScreen(*game, "Type a letter (A-Z) first");
        sym = char(std::toupper(ch));
    }
    if (gameId == FOUR_GAME) {
        if (game->get_board().get_cell(r, c) == sym) {
            fromRow = r; fromCol = c;
            return UpdateScreen(*game, "Piece selected - now click an adjacent empty cell");
        }
        if (fromRow < 0) return UpdateScreen(*game, "Click one of your own pieces first");
    }
    auto move = fromRow < 0 ? bgf::Move<char>(r, c, sym) : bgf::Move<char>(r, c, sym, fromRow, fromCol);
    fromRow = fromCol = -1;
    UpdateScreen(*game, game->submit_move(move) ? "" : "Invalid move, try again");
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE:
        windowHandle = hwnd;
        BuildMenu();
        ResizeScreen();
        return 0;
    case WM_SIZE:
        if (menuSize && wParam != SIZE_MINIMIZED) ResizeScreen();
        return 0;
    case WM_TIMER:
        if (wParam == BOT_TIMER) {
            KillTimer(hwnd, BOT_TIMER);
            if (numGame) ComputerTurn(*numGame);
            else if (game) ComputerTurn(*game);
        }
        return 0;
    case WM_COMMAND: {
        int id = LOWORD(wParam);
        if (id == BACK_ID) {
            ClearGameScreen();
            ResizeScreen();
            for (HWND h : menuControls) ShowWindow(h, SW_SHOW);
        }
        else if (id == AGAIN_ID) StartGame(gameId);
        else if (id >= MENU_ID && id < MENU_ID + GAME_COUNT) StartGame(id - MENU_ID);
        else if (id > NUMBER_ID && id <= NUMBER_ID + 9 && numGame && HumanTurn(*numGame)) {
            selectedNumber = id - NUMBER_ID;
            UpdateScreen(*numGame, "Selected number " + std::to_string(selectedNumber) + " - now click a cell");
        }
        else if (id >= CELL_ID && id < CELL_ID + 100)
            OnCellClick((id - CELL_ID) / 10, (id - CELL_ID) % 10);
        return 0;
    }
    case WM_DESTROY:
        KillTimer(hwnd, BOT_TIMER);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE, LPSTR, int) {
    WNDCLASSA wc{};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = instance;
    wc.lpszClassName = "BoardGamesWindow";
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    if (!RegisterClassA(&wc)) return 1;
    HWND hwnd = CreateWindowA(wc.lpszClassName, "FCAI Board Games", WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 800, 650, nullptr, nullptr, instance, nullptr);
    if (!hwnd) return 1;
    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    MSG msg{};
    while (GetMessageA(&msg, nullptr, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    DeleteObject(normalFont);
    DeleteObject(titleFont);
    DeleteObject(cellFont);
    return int(msg.wParam);
}
