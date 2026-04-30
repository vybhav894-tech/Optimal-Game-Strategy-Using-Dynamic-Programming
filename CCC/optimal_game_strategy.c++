#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
using namespace std;

/**
 * Optimal Game Strategy Using Dynamic Programming
 * 
 * Problem: Two players alternately pick a number from either end of an array.
 * Each player plays optimally to maximize their own score.
 * Find the maximum score the first player can achieve.
 */

class OptimalGameStrategy {
private:
    vector<int> coins;
    vector<vector<int>> dp;
    vector<vector<int>> choice; // To track which coin was picked (0=left, 1=right)
    int n;

public:
    /**
     * Constructor: Initialize the game with coins
     * @param coinArray: Array of coin values
     */
    OptimalGameStrategy(vector<int> coinArray) : coins(coinArray), n(coinArray.size()) {
        dp.assign(n, vector<int>(n, -1));
        choice.assign(n, vector<int>(n, -1));
    }

    /**
     * Memoization Approach: Recursive solution with caching
     * Time Complexity: O(n^2)
     * Space Complexity: O(n^2)
     * 
     * @param left: Left index of remaining coins
     * @param right: Right index of remaining coins
     * @param isPlayer1: True if it's player 1's turn, false for player 2
     * @return: Maximum score the current player can get
     */
    int solveWithMemoization(int left, int right, bool isPlayer1) {
        // Base case: only one coin left
        if (left == right) {
            return coins[left];
        }

        // If already computed, return the cached result
        if (dp[left][right] != -1) {
            return dp[left][right];
        }

        // Player picks left coin
        int pickLeft = coins[left] + solveWithMemoization(left + 1, right, !isPlayer1);

        // Player picks right coin
        int pickRight = coins[right] + solveWithMemoization(left, right - 1, !isPlayer1);

        // Both players play optimally - each chooses the option that maximizes their score
        dp[left][right] = max(pickLeft, pickRight);

        // Track which choice was made (for visualization)
        choice[left][right] = (pickLeft > pickRight) ? 0 : 1; // 0 for left, 1 for right

        return dp[left][right];
    }

    /**
     * Tabulation Approach: Bottom-up dynamic programming
     * Time Complexity: O(n^2)
     * Space Complexity: O(n^2)
     * 
     * @return: Maximum score the first player can achieve
     */
    int solveWithTabulation() {
        // Create DP table for range [i, j]
        vector<vector<int>> dpTable(n, vector<int>(n, 0));

        // Fill the DP table
        for (int len = 1; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;

                if (i == j) {
                    // Single coin: player picks it
                    dpTable[i][j] = coins[i];
                } else {
                    // Player can pick left or right coin
                    // If picks left, opponent plays optimally on [i+1, j]
                    int pickLeft = coins[i];

                    // If picks right, opponent plays optimally on [i, j-1]
                    int pickRight = coins[j];

                    // Max score = current coin + what remains after opponent plays
                    int remainingLeft = (i + 1 <= j) ? dpTable[i + 1][j] : 0;
                    int remainingRight = (i <= j - 1) ? dpTable[i][j - 1] : 0;

                    dpTable[i][j] = max(
                        pickLeft + (len - 1 - remainingLeft),
                        pickRight + (len - 1 - remainingRight)
                    );
                }
            }
        }

        return dpTable[0][n - 1];
    }

    /**
     * Optimized approach: Direct calculation considering opponent plays optimally
     * Time Complexity: O(n^2)
     * Space Complexity: O(n^2)
     * 
     * @return: Maximum score the first player can achieve
     */
    int solveOptimized() {
        if (n == 0) return 0;

        vector<vector<int>> diff(n, vector<int>(n, 0));

        // diff[i][j] = maximum advantage (score difference) the current player can achieve
        // over the opponent when coins are in range [i, j]

        for (int len = 1; len <= n; len++) {
            for (int i = 0; i <= n - len; i++) {
                int j = i + len - 1;

                if (i == j) {
                    diff[i][j] = coins[i];
                } else {
                    // If I pick coins[i], opponent gets diff[i+1][j], so my advantage is:
                    // coins[i] - diff[i+1][j]
                    int pickLeft = coins[i] - diff[i + 1][j];

                    // If I pick coins[j], opponent gets diff[i][j-1], so my advantage is:
                    // coins[j] - diff[i][j-1]
                    int pickRight = coins[j] - diff[i][j - 1];

                    diff[i][j] = max(pickLeft, pickRight);
                }
            }
        }

        // Calculate actual scores
        int totalSum = 0;
        for (int coin : coins) {
            totalSum += coin;
        }

        int player1Advantage = diff[0][n - 1];
        int player1Score = (totalSum + player1Advantage) / 2;

        return player1Score;
    }

    /**
     * Reconstruct the optimal moves made by player 1
     * @return: Vector of coins picked by player 1
     */
    vector<int> getOptimalMoves() {
        vector<int> player1Coins;
        int left = 0, right = n - 1;
        bool isPlayer1 = true;

        while (left <= right) {
            if (choice[left][right] == 0) { // Pick left
                if (isPlayer1) {
                    player1Coins.push_back(coins[left]);
                }
                left++;
            } else { // Pick right
                if (isPlayer1) {
                    player1Coins.push_back(coins[right]);
                }
                right--;
            }
            isPlayer1 = !isPlayer1;
        }

        return player1Coins;
    }

    /**
     * Print the DP table (for visualization and debugging)
     */
    void printDPTable() {
        cout << "\n=== DP Table ===" << endl;
        cout << "dp[i][j] = Maximum score when picking from coins[i...j]" << endl;

        cout << "\n     ";
        for (int j = 0; j < n; j++) {
            cout << setw(6) << "j=" << j;
        }
        cout << endl;

        for (int i = 0; i < n; i++) {
            cout << "i=" << i << " ";
            for (int j = 0; j < n; j++) {
                if (j >= i) {
                    cout << setw(6) << dp[i][j];
                } else {
                    cout << "      -";
                }
            }
            cout << endl;
        }
    }

    /**
     * Get the DP table value for a specific range
     */
    int getDPValue(int i, int j) {
        if (i > j || i < 0 || j >= n) return -1;
        return dp[i][j];
    }
};


// ============= Test and Demo Functions =============

/**
 * Test case 1: Simple example with 4 coins
 */
void testCase1() {
    cout << "\n" << string(50, '=') << endl;
    cout << "TEST CASE 1: Simple Example" << endl;
    cout << string(50, '=') << endl;

    vector<int> coins = {8, 15, 3, 7};
    cout << "Coins: ";
    for (int coin : coins) cout << coin << " ";
    cout << endl;

    OptimalGameStrategy game(coins);

    cout << "\n--- Using Memoization Approach ---" << endl;
    int result1 = game.solveWithMemoization(0, coins.size() - 1, true);
    cout << "Maximum score for Player 1: " << result1 << endl;
    game.printDPTable();

    cout << "\nOptimal moves by Player 1: ";
    vector<int> moves = game.getOptimalMoves();
    for (int coin : moves) cout << coin << " ";
    cout << endl;
}

/**
 * Test case 2: Larger example
 */
void testCase2() {
    cout << "\n" << string(50, '=') << endl;
    cout << "TEST CASE 2: Larger Example" << endl;
    cout << string(50, '=') << endl;

    vector<int> coins = {5, 3, 4, 11, 10};
    cout << "Coins: ";
    for (int coin : coins) cout << coin << " ";
    cout << endl;

    OptimalGameStrategy game(coins);

    cout << "\n--- Using Memoization Approach ---" << endl;
    int result1 = game.solveWithMemoization(0, coins.size() - 1, true);
    cout << "Maximum score for Player 1: " << result1 << endl;

    cout << "\n--- Using Tabulation Approach ---" << endl;
    OptimalGameStrategy game2(coins);
    int result2 = game2.solveWithTabulation();
    cout << "Maximum score for Player 1: " << result2 << endl;

    cout << "\n--- Using Optimized Approach ---" << endl;
    OptimalGameStrategy game3(coins);
    int result3 = game3.solveOptimized();
    cout << "Maximum score for Player 1: " << result3 << endl;
}

/**
 * Test case 3: Edge cases
 */
void testCase3() {
    cout << "\n" << string(50, '=') << endl;
    cout << "TEST CASE 3: Edge Cases" << endl;
    cout << string(50, '=') << endl;

    // Single coin
    cout << "\n--- Single Coin ---" << endl;
    vector<int> coins1 = {100};
    OptimalGameStrategy game1(coins1);
    cout << "Coins: 100" << endl;
    cout << "Max score: " << game1.solveWithMemoization(0, 0, true) << endl;

    // Two coins
    cout << "\n--- Two Coins ---" << endl;
    vector<int> coins2 = {50, 80};
    OptimalGameStrategy game2(coins2);
    cout << "Coins: 50 80" << endl;
    cout << "Max score: " << game2.solveWithMemoization(0, 1, true) << endl;

    // Equal coins
    cout << "\n--- All Equal Coins ---" << endl;
    vector<int> coins3 = {10, 10, 10, 10};
    OptimalGameStrategy game3(coins3);
    cout << "Coins: 10 10 10 10" << endl;
    cout << "Max score: " << game3.solveWithMemoization(0, 3, true) << endl;
}

/**
 * Interactive test
 */
void interactiveTest() {
    cout << "\n" << string(50, '=') << endl;
    cout << "INTERACTIVE TEST" << endl;
    cout << string(50, '=') << endl;

    int n;
    cout << "Enter number of coins: ";
    cin >> n;

    if (n <= 0 || n > 20) {
        cout << "Invalid input. Number of coins should be between 1 and 20." << endl;
        return;
    }

    vector<int> coins(n);
    cout << "Enter coin values: ";
    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    OptimalGameStrategy game(coins);
    int result = game.solveWithMemoization(0, n - 1, true);

    cout << "\nMaximum score for Player 1: " << result << endl;

    int totalSum = 0;
    for (int coin : coins) totalSum += coin;
    cout << "Maximum score for Player 2: " << (totalSum - result) << endl;

    game.printDPTable();
}

// ============= Main Function =============

int main() {
    cout << "\n╔═══════════════════════════════════════════════════════════╗" << endl;
    cout << "║      OPTIMAL GAME STRATEGY USING DYNAMIC PROGRAMMING       ║" << endl;
    cout << "╚═══════════════════════════════════════════════════════════╝" << endl;

    // Run all test cases
    testCase1();
    testCase2();
    testCase3();

    // Uncomment the line below for interactive testing
    // interactiveTest();

    cout << "\n" << string(50, '=') << endl;
    cout << "All tests completed successfully!" << endl;
    cout << string(50, '=') << endl;

    return 0;
}
