#include <iostream>
using namespace std;

char board[3][3] = {{'1','2','3'},{'4','5','6'},{'7','8','9'}};
char player = 'X';

void displayBoard() {
    cout << "\n";
    for(int i = 0; i < 3; i++) {
        cout << " ";
        for(int j = 0; j < 3; j++) {
            cout << board[i][j];
            if(j < 2) cout << " | ";
        }
        cout << "\n";
        if(i < 2) cout << "---|---|---\n";
    }
    cout << "\n";
}

bool makeMove(int choice) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;
    
    if(board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = player;
        return true;
    }
    return false;
}

char checkWin() {
    // Check rows
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    }
    
    // Check columns
    for(int i = 0; i < 3; i++) {
        if(board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    
    // Check diagonals
    if(board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if(board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];
    
    return '/';
}

bool checkDraw() {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[i][j] != 'X' && board[i][j] != 'O')
                return false;
        }
    }
    return true;
}

void switchPlayer() {
    player = (player == 'X') ? 'O' : 'X';
}

int main() {
    int choice;
    char winner = '/';
    
    cout << "=== TIC TAC TOE ===" << endl;
    cout << "Player 1: X | Player 2: O" << endl;
    
    while(true) {
        displayBoard();
        cout << "Player " << player << ", enter position (1-9): ";
        cin >> choice;
        
        if(choice < 1 || choice > 9) {
            cout << "Invalid input! Choose 1-9.\n";
            continue;
        }
        
        if(!makeMove(choice)) {
            cout << "Position already taken! Try again.\n";
            continue;
        }
        
        winner = checkWin();
        if(winner != '/') {
            displayBoard();
            cout << "Player " << winner << " wins!\n";
            break;
        }
        
        if(checkDraw()) {
            displayBoard();
            cout << "It's a draw!\n";
            break;
        }
        
        switchPlayer();
    }
    
    return 0;
}