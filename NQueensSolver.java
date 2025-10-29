import java.util.Scanner;

class NQueensSolver {
    static final int SIZE = 10;
    static int[][] chessboard = new int[SIZE][SIZE];

    static void displaySolution(int n) {
        System.out.println("\nOne of the Possible Arrangements:");
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                System.out.print(chessboard[i][j] == 1 ? "Q " : "- ");
            }
            System.out.println();
        }
    }

    static boolean isPositionSafe(int row, int col, int n) {
        for (int i = 0; i < col; i++)
            if (chessboard[row][i] == 1)
                return false;

        for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
            if (chessboard[i][j] == 1)
                return false;

        for (int i = row, j = col; i < n && j >= 0; i++, j--)
            if (chessboard[i][j] == 1)
                return false;

        return true;
    }

    static boolean placeQueens(int col, int n) {
        if (col >= n) {
            displaySolution(n);
            return true;
        }

        boolean foundSolution = false;
        for (int i = 0; i < n; i++) {
            if (isPositionSafe(i, col, n)) {
                chessboard[i][col] = 1;
                foundSolution = placeQueens(col + 1, n) || foundSolution;
                chessboard[i][col] = 0;
            }
        }
        return foundSolution;
    }

    public static void main(String[] args) {
        Scanner scanner = new Scanner(System.in);
        System.out.print("Enter the number of Queens (N): ");
        int n = scanner.nextInt();
        scanner.close();

        if (n < 1 || n > SIZE) {
            System.out.println("Invalid input! Please enter a value between 1 and " + SIZE + ".");
            return;
        }

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                chessboard[i][j] = 0;

        if (!placeQueens(0, n))
            System.out.println("\nNo possible arrangement found for " + n
                    + " Queens.");
    }
}