#include "Board.h"
#include <iostream>
using namespace std;

Board::Board() { initBoard(); }

void Board::initBoard() {
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++)
            total_block[y][x] = (x == 0 || x == width - 1 || y == height - 1) ? 1 : 0;
}

void Board::showBoard() const {
    cout << "\n                  TETRIS GAME\n";
    for (int y = 0; y < height; y++) {
        cout << "                  ";
        for (int x = 0; x < width; x++) {
            int cell = total_block[y][x];
            if (cell == 0) cout << "  ";
            else if (cell == 2) cout << "P ";
            else if (cell == 3) cout << "R ";
            else cout << " ��";
        }
        cout << '\n';
    }
    cout << '\n';
}

bool Board::canPlaceBlock(const char shape[4][4], int x, int y) const {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            if (shape[i][j] == 0) continue;
            int xx = x + j, yy = y + i;
            if (xx < 1 || xx >= width - 1 || yy >= height - 1) return false;
            if (yy >= 0 && total_block[yy][xx] != 0) return false;
        }
    return true;
}

void Board::setBlock(const char shape[4][4], int x, int y) {
    if (!canPlaceBlock(shape, x, y)) return;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (shape[i][j] != 0 && y + i >= 0)
                setCell(x + j, y + i, CellType::Crop);
}

int Board::checkFullLine() {
    int lines = 0;
    for (int y = height - 2; y >= 0; y--) {
        bool full = true;
        for (int x = 1; x < width - 1; x++)
            if (total_block[y][x] == 0) { full = false; break; }
        if (full) {
            for (int row = y; row > 0; row--)
                for (int x = 1; x < width - 1; x++)
                    total_block[row][x] = total_block[row - 1][x];
            for (int x = 1; x < width - 1; x++) total_block[0][x] = 0;
            lines++;
            y++;
        }
    }
    return lines;
}

CellType Board::getCell(int x, int y) const {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return CellType::Wall;
    switch (total_block[y][x]) {
        case 1: return CellType::Wall;
        case 2: return CellType::Crop;
        case 3: return CellType::Stone;
        default: return CellType::Empty;
    }
}
void Board::setCell(int x, int y, CellType value) {
    if (x > 0 && x < WIDTH - 1 && y >= 0 && y < HEIGHT - 1)
        total_block[y][x] = static_cast<char>(value);
}
