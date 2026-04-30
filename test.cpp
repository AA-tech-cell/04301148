#include <bits/stdc++.h>
using namespace std;

const int kBoardSize = 15;
vector<vector<char>> board(kBoardSize, vector<char>(kBoardSize, '.'));

void PrintBoard() {
    cout << "   ";
    for (int j = 0; j < kBoardSize; ++j) {
        cout << setw(2) << j + 1;
    }
    cout << '\n';
    for (int i = 0; i < kBoardSize; ++i) {
        cout << setw(2) << i + 1 << ' ';
        for (int j = 0; j < kBoardSize; ++j) {
            cout << ' ' << board[i][j];
        }
        cout << '\n';
    }
}

bool CheckWin(int row, int col, char player) {
    const int dirs[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
    for (int d = 0; d < 4; ++d) {
        int count = 1;
        int dr = dirs[d][0];
        int dc = dirs[d][1];
        for (int step = 1; step < 5; ++step) {
            int nr = row + dr * step;
            int nc = col + dc * step;
            if (nr < 0 || nr >= kBoardSize || nc < 0 || nc >= kBoardSize) break;
            if (board[nr][nc] == player) ++count;
            else break;
        }
        for (int step = 1; step < 5; ++step) {
            int nr = row - dr * step;
            int nc = col - dc * step;
            if (nr < 0 || nr >= kBoardSize || nc < 0 || nc >= kBoardSize) break;
            if (board[nr][nc] == player) ++count;
            else break;
        }
        if (count >= 5) return true;
    }
    return false;
}

int main() {
    cout << "五子棋 (Gomoku)\n";
    cout << "输入行列，格式: row col，行和列范围 1-" << kBoardSize << "。" << '\n';
    PrintBoard();

    char player = 'X';
    for (int move = 0; move < kBoardSize * kBoardSize; ++move) {
        int row, col;
        cout << "玩家 " << player << " 请输入: ";
        if (!(cin >> row >> col)) {
            cout << "输入无效，游戏结束。" << '\n';
            return 0;
        }
        if (row < 1 || row > kBoardSize || col < 1 || col > kBoardSize) {
            cout << "位置超出范围，请重新输入。" << '\n';
            --move;
            continue;
        }
        int r = row - 1;
        int c = col - 1;
        if (board[r][c] != '.') {
            cout << "该位置已被占用，请重新输入。" << '\n';
            --move;
            continue;
        }
        board[r][c] = player;
        PrintBoard();
        if (CheckWin(r, c, player)) {
            cout << "玩家 " << player << " 获胜！" << '\n';
            return 0;
        }
        player = (player == 'X' ? 'O' : 'X');
    }
    cout << "棋盘已满，平局。" << '\n';
    return 0;
}
