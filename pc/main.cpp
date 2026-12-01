#define NOMINMAX
#include <windows.h>
#include <conio.h>

#include <chrono>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "Engine.h"

namespace {

void enableAnsi() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hOut, &mode)) {
        SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

const char* colorCode(int id) {
    switch (id) {
        case 1: return "\033[93m";        // square - żółty
        case 2: return "\033[95m";        // T      - fioletowy
        case 3: return "\033[96m";        // I      - cyjan
        case 4: return "\033[38;5;208m";  // LR     - pomarańczowy
        case 5: return "\033[94m";        // LL     - niebieski
        case 6: return "\033[92m";        // SR     - zielony
        case 7: return "\033[91m";        // SL     - czerwony
        default: return "\033[0m";
    }
}

void renderConsole(const Engine& engine) {
    const Board& board = engine.getBoard();
    int w = board.getWidth();
    int h = board.getHeight();

    std::vector<std::vector<int>> view(h, std::vector<int>(w, 0));
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            view[y][x] = board.getCell(x, y);
        }
    }

    if (const Block* active = engine.getBlock()) {
        int color = active->getColor();
        for (const auto& p : active->getBlocks()) {
            if (p.y >= 0 && p.y < h && p.x >= 0 && p.x < w) {
                view[p.y][p.x] = color;
            }
        }
    }

    // Budujemy całą klatkę w jednym stringu, żeby konsola nie migotała
    std::string out;
    out.reserve(2048);
    out += "\033[H"; // Kursor w lewy górny róg
    out += "PTS: " + std::to_string(engine.getPoints()) +
           "   HI: " + std::to_string(engine.getHighScore()) + "\033[K\n";

    out += "+";
    for (int x = 0; x < w; ++x) out += "--";
    out += "+\033[K\n";

    for (int y = 0; y < h; ++y) {
        out += "|";
        for (int x = 0; x < w; ++x) {
            if (view[y][x] == 0) {
                out += " .";
            } else {
                out += colorCode(view[y][x]);
                out += "[]\033[0m";
            }
        }
        out += "|\033[K\n";
    }

    out += "+";
    for (int x = 0; x < w; ++x) out += "--";
    out += "+\033[K\n";

    if (engine.isGameOver()) {
        out += "\033[91mGAME OVER!\033[0m  [R] Nowa gra  [Q] Wyjscie\033[K\n";
    } else {
        out += "[A/D lub strzalki] Ruch  [W/Spacja] Obrot  [S] Dol  [R] Reset  [Q] Wyjscie\033[K\n";
    }

    std::cout << out << std::flush;
}

} // namespace

int main() {
    enableAnsi();
    std::cout << "\033[2J\033[?25l"; // Wyczyść ekran i ukryj kursor

    Engine game(true);
    constexpr auto DROP_INTERVAL = std::chrono::milliseconds(400);
    auto lastDrop = std::chrono::steady_clock::now();

    bool running = true;
    bool dirty = true;

    while (running) {
        while (_kbhit()) {
            int ch = _getch();
            if (ch == 0 || ch == 224) { // Klawisze strzałek
                int arrow = _getch();
                if (!game.isGameOver()) {
                    if (arrow == 75)      { game.moveBlock(-1, 0); dirty = true; }
                    else if (arrow == 77) { game.moveBlock(1, 0);  dirty = true; }
                    else if (arrow == 80) { game.moveBlock(0, 1);  dirty = true; }
                    else if (arrow == 72) { game.rotateBlock();    dirty = true; }
                }
            } else {
                if (ch == 'q' || ch == 'Q' || ch == 27) {
                    running = false;
                } else if (ch == 'r' || ch == 'R') {
                    game.reset();
                    lastDrop = std::chrono::steady_clock::now();
                    dirty = true;
                } else if (!game.isGameOver()) {
                    if (ch == 'a' || ch == 'A')                  { game.moveBlock(-1, 0); dirty = true; }
                    else if (ch == 'd' || ch == 'D')             { game.moveBlock(1, 0);  dirty = true; }
                    else if (ch == 's' || ch == 'S')             { game.moveBlock(0, 1);  dirty = true; }
                    else if (ch == 'w' || ch == 'W' || ch == ' ') { game.rotateBlock();    dirty = true; }
                }
            }
        }

        auto now = std::chrono::steady_clock::now();
        if (!game.isGameOver() && (now - lastDrop >= DROP_INTERVAL)) {
            lastDrop = now;
            game.moveBlock(0, 1);
            dirty = true;
        }

        if (dirty) {
            renderConsole(game);
            dirty = false;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(15));
    }

    std::cout << "\033[?25h\033[0m\n"; // Przywróć kursor
    return 0;
}