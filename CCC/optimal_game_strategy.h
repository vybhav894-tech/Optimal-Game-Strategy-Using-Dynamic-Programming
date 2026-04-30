#ifndef OPTIMAL_GAME_STRATEGY_H
#define OPTIMAL_GAME_STRATEGY_H

#include <vector>
#include <iostream>
#include <iomanip>
#include <algorithm>

using namespace std;

/**
 * @file optimal_game_strategy.h
 * @brief Header file for Optimal Game Strategy using Dynamic Programming
 * 
 * This file contains the class definition for solving the optimal game strategy problem
 * where two players alternately pick coins from either end of an array.
 */

/**
 * @class OptimalGameStrategy
 * @brief Solver for the optimal game strategy problem using Dynamic Programming
 * 
 * Problem: Given an array of coins, two players take turns picking a coin from
 * either end of the array. Both players play optimally. Find the maximum score
 * the first player can achieve.
 * 
 * Time Complexity: O(n²)
 * Space Complexity: O(n²)
 */
class OptimalGameStrategy {
private:
    vector<int> coins;           ///< Array of coin values
    vector<vector<int>> dp;      ///< DP table for memoization
    vector<vector<int>> choice;  ///< Tracks moves (0=left, 1=right)
    int n;                       ///< Number of coins

public:
    /**
     * Constructor: Initialize the game with coins
     * 
     * @param coinArray Vector containing coin values
     * @throw invalid_argument if coinArray is empty
     */
    OptimalGameStrategy(vector<int> coinArray);

    /**
     * Solve using Memoization (Top-Down DP)
     * 
     * @param left Starting index of coins
     * @param right Ending index of coins
     * @param isPlayer1 Boolean indicating if it's player 1's turn
     * @return Maximum score the current player can achieve
     * 
     * Time: O(n²), Space: O(n²)
     */
    int solveWithMemoization(int left, int right, bool isPlayer1 = true);

    /**
     * Solve using Tabulation (Bottom-Up DP)
     * 
     * @return Maximum score for player 1
     * 
     * Time: O(n²), Space: O(n²)
     */
    int solveWithTabulation();

    /**
     * Solve using Optimized Approach (Score Difference)
     * 
     * Uses the concept of advantage (score difference) between players
     * 
     * @return Maximum score for player 1
     * 
     * Time: O(n²), Space: O(n²)
     */
    int solveOptimized();

    /**
     * Get the optimal sequence of coins picked by Player 1
     * 
     * Note: Must call solveWithMemoization first to populate choice table
     * 
     * @return Vector of coins picked by Player 1
     */
    vector<int> getOptimalMoves();

    /**
     * Print the DP table for visualization
     * 
     * Displays the DP values in a 2D grid format
     */
    void printDPTable() const;

    /**
     * Get a specific DP value
     * 
     * @param i Left index
     * @param j Right index
     * @return DP value at dp[i][j], or -1 if invalid
     */
    int getDPValue(int i, int j) const;

    /**
     * Get total number of coins
     * 
     * @return Number of coins in the game
     */
    int getCoinCount() const { return n; }

    /**
     * Get total sum of all coins
     * 
     * @return Sum of all coin values
     */
    int getTotalSum() const;

    /**
     * Print the coins array
     */
    void printCoins() const;
};

#endif // OPTIMAL_GAME_STRATEGY_H
