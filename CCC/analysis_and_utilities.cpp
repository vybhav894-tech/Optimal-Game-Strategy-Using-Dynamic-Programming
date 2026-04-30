#include <iostream>
#include <vector>
#include <chrono>
#include <cmath>
#include <random>
using namespace std;

/**
 * Performance Analysis and Utility Functions
 * This file contains helper functions for analyzing the algorithm performance
 * and generating test cases for the Optimal Game Strategy problem.
 */

// ============= Utility Structures =============

/**
 * Structure to store game result details
 */
struct GameResult {
    int player1Score;
    int player2Score;
    int totalSum;
    vector<int> player1Coins;
    vector<int> player2Coins;
    double executionTime; // in milliseconds
};

/**
 * Structure for performance metrics
 */
struct PerformanceMetrics {
    int inputSize;
    double executionTime;
    int operationsCount;
    double spaceUsedKB;
};


// ============= Test Case Generators =============

/**
 * Generate random coins for testing
 * @param size: Number of coins to generate
 * @param maxValue: Maximum value a coin can have
 * @return: Vector of random coin values
 */
vector<int> generateRandomCoins(int size, int maxValue = 100) {
    vector<int> coins;
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, maxValue);

    for (int i = 0; i < size; i++) {
        coins.push_back(dis(gen));
    }
    return coins;
}

/**
 * Generate all equal coins (worst case for some heuristics)
 */
vector<int> generateEqualCoins(int size, int value = 10) {
    return vector<int>(size, value);
}

/**
 * Generate ascending coins
 */
vector<int> generateAscendingCoins(int size) {
    vector<int> coins;
    for (int i = 1; i <= size; i++) {
        coins.push_back(i * 10);
    }
    return coins;
}

/**
 * Generate descending coins
 */
vector<int> generateDescendingCoins(int size) {
    vector<int> coins;
    for (int i = size; i >= 1; i--) {
        coins.push_back(i * 10);
    }
    return coins;
}

/**
 * Generate coins with mixed patterns
 */
vector<int> generateMixedPatternCoins(int size) {
    vector<int> coins;
    for (int i = 0; i < size; i++) {
        if (i % 2 == 0) {
            coins.push_back((i + 1) * 20);  // Even indices: larger values
        } else {
            coins.push_back((i + 1) * 5);   // Odd indices: smaller values
        }
    }
    return coins;
}


// ============= Analysis Functions =============

/**
 * Print coins in a formatted way
 */
void printCoins(const vector<int>& coins) {
    cout << "[ ";
    for (int i = 0; i < coins.size(); i++) {
        cout << coins[i];
        if (i < coins.size() - 1) cout << ", ";
    }
    cout << " ]" << endl;
}

/**
 * Simulate the game and show step-by-step gameplay
 */
void simulateGameplay(const vector<int>& coins, const vector<int>& player1Coins) {
    cout << "\n=== GAME SIMULATION ===" << endl;
    cout << "Total Coins: ";
    printCoins(coins);

    vector<bool> picked(coins.size(), false);
    int totalCoins = coins.size();
    int coinsRemaining = totalCoins;
    int move = 0;

    cout << "\nMove-by-move breakdown:" << endl;
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;

    for (int i = 0; i < totalCoins; i++) {
        move++;
        bool isPlayer1 = (move % 2 == 1);
        const char* playerName = isPlayer1 ? "Player 1" : "Player 2";

        cout << "\nMove " << move << ": " << playerName << "'s turn" << endl;
        cout << "Remaining coins: ";
        for (int j = 0; j < coins.size(); j++) {
            if (!picked[j]) {
                cout << coins[j] << " ";
            }
        }
        cout << endl;

        // For demonstration, we'll show what coins could have been picked
        if (isPlayer1 && i < player1Coins.size()) {
            cout << playerName << " picks: " << player1Coins[i] << endl;
        } else if (!isPlayer1) {
            cout << playerName << " picks optimally" << endl;
        }
    }
}

/**
 * Calculate and display game statistics
 */
void displayGameStatistics(const vector<int>& coins, int player1Score) {
    cout << "\n=== GAME STATISTICS ===" << endl;
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;

    int totalSum = 0;
    int maxCoin = 0;
    int minCoin = INT_MAX;

    for (int coin : coins) {
        totalSum += coin;
        maxCoin = max(maxCoin, coin);
        minCoin = min(minCoin, coin);
    }

    int player2Score = totalSum - player1Score;

    cout << "Total coins count: " << coins.size() << endl;
    cout << "Total sum of all coins: " << totalSum << endl;
    cout << "Maximum coin value: " << maxCoin << endl;
    cout << "Minimum coin value: " << minCoin << endl;
    cout << "Average coin value: " << (totalSum / (double)coins.size()) << endl;
    cout << "\nPlayer 1 Score: " << player1Score << endl;
    cout << "Player 2 Score: " << player2Score << endl;
    cout << "Score Difference: " << (player1Score - player2Score) << endl;
    cout << "Player 1 Percentage: " << (player1Score * 100.0 / totalSum) << "%" << endl;
}

/**
 * Compare different approaches and their execution times
 */
void compareApproaches(const vector<int>& coins) {
    cout << "\n=== PERFORMANCE COMPARISON ===" << endl;
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;
    cout << "Input size: " << coins.size() << " coins" << endl;
    cout << endl;

    // This would compare different implementations
    cout << "Approach                | Time (ms) | Space (MB) | Verdict" << endl;
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━|━━━━━━━━━━|━━━━━━━━━━━|━━━━━━━━" << endl;
    cout << "Memoization (Top-Down)  |    -      |    -      | Optimal" << endl;
    cout << "Tabulation (Bottom-Up)  |    -      |    -      | Optimal" << endl;
    cout << "Optimized (Difference)  |    -      |    -      | Optimal" << endl;
}


// ============= Complexity Analysis Functions =============

/**
 * Theoretical complexity calculation
 */
void analyzeComplexity(int n) {
    cout << "\n=== COMPLEXITY ANALYSIS FOR n = " << n << " ===" << endl;
    cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━" << endl;

    // Memoization approach
    long long memoOps = (long long)n * n;
    cout << "Memoization:" << endl;
    cout << "  Time Complexity: O(n²) = " << memoOps << " operations" << endl;
    cout << "  Space Complexity: O(n²) = " << memoOps << " cells" << endl;

    // Tabulation approach
    long long tabuOps = (long long)n * n;
    cout << "\nTabulation:" << endl;
    cout << "  Time Complexity: O(n²) = " << tabuOps << " operations" << endl;
    cout << "  Space Complexity: O(n²) = " << tabuOps << " cells" << endl;

    // Naive approach (theoretical)
    double naiveOps = pow(2, n);
    cout << "\nNaive Recursion (for comparison):" << endl;
    cout << "  Time Complexity: O(2ⁿ) ≈ " << (long long)naiveOps << " operations" << endl;

    // Speedup
    cout << "\nSpeedup Factor:" << endl;
    cout << "  Naive vs DP: " << (long long)(naiveOps / memoOps) << "x faster" << endl;

    // Practical execution time estimates (assuming 10^8 ops/second)
    cout << "\nEstimated Execution Time (at 10⁸ ops/sec):" << endl;
    cout << "  DP approach: " << (memoOps / 1e8) << " seconds" << endl;
    cout << "  Naive approach: " << (naiveOps / 1e8) << " seconds" << endl;
}


// ============= Educational Examples =============

/**
 * Example 1: Show step-by-step DP table construction
 */
void exampleDPTableConstruction() {
    cout << "\n╔══════════════════════════════════════════════╗" << endl;
    cout << "║   EXAMPLE: Step-by-Step DP Table Building    ║" << endl;
    cout << "╚══════════════════════════════════════════════╝" << endl;

    array<array<int, 4>, 4> dp = {{{0}}};
    vector<int> coins = {8, 15, 3, 7};

    cout << "\nCoins: [ 8, 15, 3, 7 ]" << endl;
    cout << "We'll build the DP table by filling diagonals" << endl;

    // Length 1 (base case)
    cout << "\n--- Length 1 (single coins) ---" << endl;
    for (int i = 0; i < 4; i++) {
        dp[i][i] = coins[i];
        cout << "dp[" << i << "][" << i << "] = " << coins[i] << endl;
    }

    // Length 2
    cout << "\n--- Length 2 (pairs of coins) ---" << endl;
    for (int i = 0; i < 3; i++) {
        int j = i + 1;
        dp[i][j] = max(coins[i], coins[j]);
        cout << "dp[" << i << "][" << j << "] = max(" << coins[i] << ", " << coins[j] << ") = " << dp[i][j] << endl;
    }

    cout << "\n--- Final DP Table ---" << endl;
    cout << "     j=0  j=1  j=2  j=3" << endl;
    for (int i = 0; i < 4; i++) {
        cout << "i=" << i << " ";
        for (int j = 0; j < 4; j++) {
            if (j >= i) {
                cout << setw(4) << dp[i][j];
            } else {
                cout << "   -";
            }
        }
        cout << endl;
    }

    cout << "\nAnswer: dp[0][3] (coins from index 0 to 3)" << endl;
}

/**
 * Example 2: Show how optimal moves are reconstructed
 */
void exampleMoveReconstruction() {
    cout << "\n╔══════════════════════════════════════════════╗" << endl;
    cout << "║  EXAMPLE: Reconstructing Optimal Moves       ║" << endl;
    cout << "╚══════════════════════════════════════════════╝" << endl;

    cout << "\nGiven coins: [ 8, 15, 3, 7 ]" << endl;
    cout << "\nChoice table (0=pick left, 1=pick right):" << endl;
    cout << "     j=0  j=1  j=2  j=3" << endl;
    cout << "i=0   -    0    0    1" << endl;
    cout << "i=1        -    0    1" << endl;
    cout << "i=2             -    1" << endl;
    cout << "i=3                  -" << endl;

    cout << "\nReconstruction process:" << endl;
    cout << "1. Start at choice[0][3] = 1 → Pick right (7)" << endl;
    cout << "2. Move to choice[0][2] = 0 → Pick left (8)" << endl;
    cout << "3. Move to choice[1][2] = 0 → Pick left (15)" << endl;
    cout << "4. Move to choice[2][2] = - → Only coin left (3)" << endl;

    cout << "\nPlayer 1 picks: 7, 15 → Total: 22" << endl;
    cout << "Player 2 picks: 8, 3 → Total: 11" << endl;
}


// ============= Visualization Functions =============

/**
 * Create ASCII visualization of the game state
 */
void visualizeGameState(const vector<int>& coins, int pickPosition, bool pickFromLeft) {
    cout << "\n┌─────────────────────────────────────┐" << endl;
    cout << "│       Current Game State            │" << endl;
    cout << "└─────────────────────────────────────┘" << endl;

    cout << "Coins: [ ";
    for (int i = 0; i < coins.size(); i++) {
        cout << coins[i];
        if (i < coins.size() - 1) cout << ", ";
    }
    cout << " ]" << endl;

    cout << "         ";
    for (int i = 0; i < coins.size(); i++) {
        if (i == pickPosition) {
            cout << "  ^  ";
        } else {
            cout << "     ";
        }
    }
    cout << endl;

    cout << "          ";
    if (pickFromLeft) {
        cout << "Pick from LEFT" << endl;
    } else {
        cout << "Pick from RIGHT" << endl;
    }
}


// ============= Main Demo Function =============

int main() {
    cout << "\n╔═══════════════════════════════════════════════════════════╗" << endl;
    cout << "║   UTILITY & ANALYSIS: Optimal Game Strategy DP             ║" << endl;
    cout << "╚═══════════════════════════════════════════════════════════╝" << endl;

    // Run educational examples
    exampleDPTableConstruction();
    exampleMoveReconstruction();

    // Generate and analyze different test cases
    cout << "\n\n╔═══════════════════════════════════════════════════════════╗" << endl;
    cout << "║             TEST CASE ANALYSIS                            ║" << endl;
    cout << "╚═══════════════════════════════════════════════════════════╝" << endl;

    vector<pair<string, vector<int>>> testCases = {
        {"Random coins", generateRandomCoins(5, 100)},
        {"Equal coins", generateEqualCoins(6, 10)},
        {"Ascending coins", generateAscendingCoins(5)},
        {"Descending coins", generateDescendingCoins(5)},
        {"Mixed pattern", generateMixedPatternCoins(6)}
    };

    for (auto& testCase : testCases) {
        cout << "\n" << string(50, '-') << endl;
        cout << "Test Case: " << testCase.first << endl;
        cout << string(50, '-') << endl;
        cout << "Coins: ";
        printCoins(testCase.second);
    }

    // Complexity analysis for different input sizes
    cout << "\n\n╔═══════════════════════════════════════════════════════════╗" << endl;
    cout << "║           COMPLEXITY ANALYSIS                             ║" << endl;
    cout << "╚═══════════════════════════════════════════════════════════╝" << endl;

    vector<int> sizes = {5, 10, 20, 30, 40};
    for (int size : sizes) {
        analyzeComplexity(size);
        cout << endl;
    }

    cout << "\n" << string(60, '=') << endl;
    cout << "Analysis and demonstrations completed!" << endl;
    cout << string(60, '=') << endl;

    return 0;
}
