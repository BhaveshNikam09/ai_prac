#include <iostream>
using namespace std;

class NQueens {
    int board[20][20];
    int n;
    int count;
    
public:
    NQueens(int size) {
        n = size;
        count = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                board[i][j] = 0;
    }
    
    void print() {
        cout << "Solution " << ++count << ":\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                cout << (board[i][j] ? "Q " : ". ");
            }
            cout << "\n";
        }
        cout << "\n";
    }
    
    bool isSafe(int row, int col) {
        // Check column
        for (int i = 0; i < row; i++)
            if (board[i][col]) return false;
        
        // Check left diagonal
        for (int i = row - 1, j = col - 1; i >= 0 && j >= 0; i--, j--)
            if (board[i][j]) return false;
        
        // Check right diagonal
        for (int i = row - 1, j = col + 1; i >= 0 && j < n; i--, j++)
            if (board[i][j]) return false;
        
        return true;
    }
    
    void solve(int row) {
        if (row == n) {
            print();
            return;
        }
        
        for (int col = 0; col < n; col++) {
            if (isSafe(row, col)) {
                board[row][col] = 1;
                solve(row + 1);
                board[row][col] = 0;
            }
        }
    }
    
    int getCount() {
        return count;
    }
};

int main() {
    int n;
    cout << "Enter N: ";
    cin >> n;
    
    NQueens nq(n);
    nq.solve(0);
    
    cout << "Total solutions: " << nq.getCount() << "\n";
    return 0;
}