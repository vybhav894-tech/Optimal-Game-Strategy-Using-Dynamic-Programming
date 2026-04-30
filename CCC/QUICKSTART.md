# QUICK START GUIDE

## Project: Optimal Game Strategy Using Dynamic Programming

---

## 📂 Project Structure

```
CCC/
├── optimal_game_strategy.cpp    # Main implementation with test cases
├── optimal_game_strategy.h      # Header file with class definition
├── analysis_and_utilities.cpp   # Utility functions and performance analysis
├── README.md                    # Comprehensive documentation
├── QUICKSTART.md                # This file
└── Makefile                     # Build automation
```

---

## 🚀 Quick Setup

### Prerequisites
- **C++ Compiler**: GCC 7.0+ or Clang
- **OS**: Windows, Linux, or macOS

### On Windows
```bash
# If you have MinGW installed:
g++ -std=c++17 -o optimal_game_strategy optimal_game_strategy.cpp
./optimal_game_strategy

# Or with make
make run
```

### On Linux/macOS
```bash
# Using GCC
g++ -std=c++17 -o optimal_game_strategy optimal_game_strategy.cpp
./optimal_game_strategy

# Or using make
make run
```

---

## 🎮 Running the Project

### Option 1: Direct Compilation
```bash
# Compile
g++ -std=c++17 -o optimal_game_strategy optimal_game_strategy.cpp

# Run
./optimal_game_strategy        # On Linux/Mac
optimal_game_strategy.exe      # On Windows
```

### Option 2: Using Makefile (Recommended)
```bash
# Build everything
make

# Run main program
make run

# Run analysis program
make run-analysis

# Run all programs
make run-all

# Clean up
make clean
```

---

## 📝 What Each File Does

### `optimal_game_strategy.cpp`
**Main implementation file** containing:
- `OptimalGameStrategy` class with three solving approaches
- Three test cases with examples
- Interactive testing mode
- Complete with memoization, tabulation, and optimized methods

**Key Functions:**
- `solveWithMemoization()` - Top-down DP approach
- `solveWithTabulation()` - Bottom-up DP approach
- `solveOptimized()` - Score difference approach
- Test cases: `testCase1()`, `testCase2()`, `testCase3()`

**To Run:**
```bash
make run
# or
g++ -std=c++17 -o optimal_game_strategy optimal_game_strategy.cpp && ./optimal_game_strategy
```

### `analysis_and_utilities.cpp`
**Utility and analysis file** containing:
- Test case generators (random, equal, ascending, etc.)
- Performance analysis functions
- Educational examples showing DP table construction
- Move reconstruction visualization
- Complexity calculation

**Key Functions:**
- `generateRandomCoins()` - Create random test cases
- `analyzeComplexity()` - Show O(n²) vs O(2ⁿ) comparison
- `exampleDPTableConstruction()` - Learn DP step-by-step
- `compareApproaches()` - Performance comparison

**To Run:**
```bash
make run-analysis
# or
g++ -std=c++17 -o analysis_and_utilities analysis_and_utilities.cpp && ./analysis_and_utilities
```

### `optimal_game_strategy.h`
Class definition and documentation in header format. Use this for including the class in your own programs.

### `README.md`
Comprehensive documentation covering:
- Problem explanation
- Algorithm details
- Complexity analysis
- Code structure
- Real-world applications
- FAQs

### `Makefile`
Build automation. Simplifies compilation and running.

---

## 💡 Problem Explanation

Two players take turns picking coins from **either end** of an array:

```
Coins: [8, 15, 3, 7]

Player 1's options: Pick 8 or pick 7
Player 2's options: Depends on Player 1's choice
...

Goal: Find maximum score Player 1 can achieve
Answer: 22
```

---

## 🧪 Example Usage

### Basic Usage
```cpp
#include <iostream>
#include <vector>
using namespace std;

// Inside main():
vector<int> coins = {8, 15, 3, 7};

OptimalGameStrategy game(coins);
int result = game.solveWithMemoization(0, coins.size() - 1, true);

cout << "Maximum score: " << result << endl;  // Output: 22
```

### Interactive Mode
Edit `optimal_game_strategy.cpp` and uncomment:
```cpp
interactiveTest();
```

Then run and input your own test cases!

---

## 📊 Sample Outputs

### Test Case 1
```
Input:  [8, 15, 3, 7]
Output: Maximum score for Player 1 = 22
```

### Test Case 2
```
Input:  [5, 3, 4, 11, 10]
Output: Maximum score for Player 1 = 20
```

### Complexity Analysis
```
For n = 10:
  DP Approach: 100 operations
  Naive Approach: 1024 operations
  Speedup: 10x faster

For n = 20:
  DP Approach: 400 operations
  Naive Approach: 1,048,576 operations
  Speedup: 2624x faster!
```

---

## 🔧 Customization

### Change Compiler
Edit `Makefile`:
```makefile
CXX = clang++  # or g++, or icpc, etc.
```

### Change Optimization Flags
Edit `Makefile`:
```makefile
CXXFLAGS = -std=c++17 -Wall -Wextra -O3  # Higher optimization
```

### Add Your Own Test Cases
Edit `optimal_game_strategy.cpp` and add to `main()`:
```cpp
void testCaseYours() {
    vector<int> coins = {your, custom, coins};
    OptimalGameStrategy game(coins);
    int result = game.solveWithMemoization(0, coins.size() - 1, true);
    cout << "Result: " << result << endl;
}
```

---

## 📈 Performance Tips

For **large inputs** (n > 100):
- Use `solveWithTabulation()` - slightly faster
- Use `solveOptimized()` - most elegant

For **debugging**:
- Use `printDPTable()` to visualize the solution
- Use `getOptimalMoves()` to see which coins were picked

For **memory issues**:
- The current solution uses O(n²) space
- For very large n, consider space-optimized variants

---

## 🐛 Troubleshooting

### Compilation Error: "No such file"
Make sure you're in the right directory:
```bash
cd "C:\Users\vybhav\OneDrive\Desktop\CCC"
```

### Compilation Error: "undefined reference"
Compile with both files:
```bash
g++ -std=c++17 optimal_game_strategy.cpp analysis_and_utilities.cpp -o main
```

### Permission Denied (Linux/Mac)
Make the executable:
```bash
chmod +x optimal_game_strategy
./optimal_game_strategy
```

### Makefile Not Found
You need the `Makefile` in the same directory as `.cpp` files.

---

## 📚 Learning Path

1. **Start Here**: Read the problem description in `README.md`
2. **Understand**: Study the three approaches in `optimal_game_strategy.cpp`
3. **Visualize**: Run `analysis_and_utilities.cpp` to see examples
4. **Practice**: Modify test cases and run them
5. **Optimize**: Compare different approaches' performance
6. **Apply**: Use concepts in your own projects

---

## 🎓 What You'll Learn

✅ Dynamic Programming fundamentals
✅ Memoization vs Tabulation
✅ Game Theory concepts
✅ Time and Space complexity analysis
✅ Algorithm optimization techniques
✅ C++ STL and best practices

---

## 📞 FAQ

**Q: How do I run with custom inputs?**
A: Uncomment `interactiveTest();` in `main()` and recompile.

**Q: What's the difference between the three approaches?**
A: All have same complexity but different implementation styles:
- Memoization: Recursive, top-down, intuitive
- Tabulation: Iterative, bottom-up, avoids recursion
- Optimized: Uses score difference, most elegant

**Q: Can I use this code in my project?**
A: Yes! It's provided for educational purposes.

---

## 🚀 Next Steps

- ✅ Compile and run the program
- ✅ Understand the three different approaches  
- ✅ Modify test cases to experiment
- ✅ Read the full README.md for details
- ✅ Explore the analysis utilities
- ✅ Apply DP concepts to other problems

---

## 📞 Group Members

**Project**: Optimal Game Strategy Using Dynamic Programming

- **Dara Thrinadh Sai Vybhav** - AP24110010014
- **Saripudi Deepthi** - AP2411001011836
- **Shaik Kishad Ahamed** - AP24110010011
- **Tokala Bhargav Sai**

---

**Happy Learning! 🎉**

For detailed documentation, see `README.md`
