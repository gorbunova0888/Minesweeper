#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

const int SIZE = 5;
const int MINES = 5;

union CellValue {
  int neighborCount;
  int mineId;
};

struct Cell {
  CellValue value;
  bool isMine;
};

void initBoard(Cell board[SIZE][SIZE], int visible[SIZE][SIZE]) {
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      board[row][col].value.neighborCount = 0;
      board[row][col].isMine = false;
      visible[row][col] = 0;
    }
  }
}

void placeMines(Cell board[SIZE][SIZE], int safeRow, int safeCol) {
  srand(time(0));
  int placed = 0;
  int mineNumber = 1;
  while (placed < MINES) {
    int r = rand() % SIZE;
    int c = rand() % SIZE;
    if (!board[r][c].isMine && !(r == safeRow && c == safeCol)) {
      board[r][c].isMine = true;
      board[r][c].value.mineId = mineNumber;
      mineNumber++;
      placed++;
    }
  }

  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      if (board[row][col].isMine) continue;
      int count = 0;
      for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
          int nr = row + dr;
          int nc = col + dc;
          if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && board[nr][nc].isMine) {
            count++;
          }
        }
      }
      board[row][col].value.neighborCount = count;
    }
  }
}

void printBoard(Cell board[SIZE][SIZE], int visible[SIZE][SIZE]) {
  system("cls");
  cout << "Size of Cell: " << sizeof(Cell) << " bytes\n";
  cout << "Size of board: " << sizeof(Cell) * SIZE * SIZE << " bytes\n";
  cout << "   ";
  for (int i = 0; i < SIZE; i++) cout << i << " ";
  cout << "\n";
  for (int row = 0; row < SIZE; row++) {
    cout << row << "  ";
    for (int col = 0; col < SIZE; col++) {
      if (visible[row][col] == 0) cout << "# ";
      else if (visible[row][col] == 2) cout << "F ";
      else {
        if (board[row][col].isMine) cout << "* ";
        else cout << board[row][col].value.neighborCount << " ";
      }
    }
    cout << "\n";
  }
}

void openCell(Cell board[SIZE][SIZE], int visible[SIZE][SIZE], int r, int c, int& openedCount) {
  if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) return;
  if (visible[r][c] != 0) return;
  if (board[r][c].isMine) return;

  visible[r][c] = 1;
  openedCount++;

  if (board[r][c].value.neighborCount == 0) {
    for (int dr = -1; dr <= 1; dr++) {
      for (int dc = -1; dc <= 1; dc++) {
        if (dr == 0 && dc == 0) continue;
        openCell(board, visible, r + dr, c + dc, openedCount);
      }
    }
  }
}

int main() {
  Cell board[SIZE][SIZE];
  int visible[SIZE][SIZE];
  initBoard(board, visible);

  int openedCount = 0;
  bool minesPlaced = false;

  while (true) {
    printBoard(board, visible);
    cout << "Enter command (o - open, f - flag), row, col: ";
    char cmd;
    int r, c;
    cin >> cmd >> r >> c;

    if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) continue;

    if (cmd == 'o') {
      if (visible[r][c] == 0) {
        if (!minesPlaced) {
          placeMines(board, r, c);
          minesPlaced = true;
        }
        if (board[r][c].isMine) {
          visible[r][c] = 1;
          printBoard(board, visible);
          cout << "Game Over! You hit a mine.\n";
          break;
        }
        openCell(board, visible, r, c, openedCount);
        if (openedCount == SIZE * SIZE - MINES) {
          printBoard(board, visible);
          cout << "You win!\n";
          break;
        }
      }
    } else if (cmd == 'f') {
      if (visible[r][c] == 0) visible[r][c] = 2;
      else if (visible[r][c] == 2) visible[r][c] = 0;
    }
  }
  return 0;
}