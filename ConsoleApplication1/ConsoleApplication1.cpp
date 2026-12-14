#include <iostream>
#include <vector>
#include <ctime>
using namespace std;

const int SIZE = 5;
const int MINES = 5;

void initBoard(int board[SIZE][SIZE], int visible[SIZE][SIZE]) {
  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      board[row][col] = 0;
      visible[row][col] = 0; 
    }
  }

  srand(time(0));
  int placed = 0;
  while (placed < MINES) {
    int r = rand() % SIZE;
    int c = rand() % SIZE;
    if (board[r][c] != -1) {
      board[r][c] = -1;
      placed++;
    }
  }

  for (int row = 0; row < SIZE; row++) {
    for (int col = 0; col < SIZE; col++) {
      if (board[row][col] == -1) continue;
      int count = 0;
      for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
          int nr = row + dr;
          int nc = col + dc;
          if (nr >= 0 && nr < SIZE && nc >= 0 && nc < SIZE && board[nr][nc] == -1) {
            count++;
          }
        }
      }
      board[row][col] = count;
    }
  }
}

void printBoard(int board[SIZE][SIZE], int visible[SIZE][SIZE]) {
  system("cls");
  cout << "   ";
  for (int i = 0; i < SIZE; i++) cout << i << " ";
  cout << "\n";
  for (int row = 0; row < SIZE; row++) {
    cout << row << "  ";
    for (int col = 0; col < SIZE; col++) {
      if (visible[row][col] == 0) cout << "# ";
      else if (visible[row][col] == 2) cout << "F ";
      else {
        if (board[row][col] == -1) cout << "* ";
        else cout << board[row][col] << " ";
      }
    }
    cout << "\n";
  }
}

int main() {
  int board[SIZE][SIZE];
  int visible[SIZE][SIZE];
  initBoard(board, visible);

  while (true) {
    printBoard(board, visible);
    cout << "Enter row and col: ";
    int r, c;
    cin >> r >> c;
    if (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
      visible[r][c] = 1;
      if (board[r][c] == -1) {
        printBoard(board, visible);
        cout << "Game Over! You hit a mine.\n";
        break;
      }
    }
  }
  return 0;
}