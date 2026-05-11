#include <iostream>
#include <vector>
using namespace std;

/*
 * Global memoization table.
 * dp[i][remaining] = max stocks achievable considering companies
 *                    i..n-1 with 'remaining' budget.
 * Initialized to -1 to mark uncomputed states.
 */
vector<vector<int>> dp;

/*
 * dp_solve()
 * ----------
 * Recursive function that computes the maximum number of stocks
 * obtainable from companies[i..n-1] given a remaining budget.
 *
 * At each step it considers two choices:
 *   - Skip company i: recurse with i+1, same remaining budget
 *   - Take company i (if affordable): add its stocks, recurse
 *     with i+1 and reduced budget
 *
 * The result is memoized in dp[i][remaining] so each unique
 * (i, remaining) pair is only solved once.
 *
 * Parameters:
 *   i         - current company index being considered
 *   remaining - budget still available
 *   items     - list of companies as {stocks, value} pairs
 *
 * Returns:
 *   Maximum stocks obtainable from companies[i..n-1] with given budget
 */
int dp_solve(int i, int remaining, const vector<pair<int,int>>& items) {

    // Base case: no more companies to consider, or budget exhausted
    if (i == (int)items.size() || remaining <= 0) return 0;

    // Return cached result if this subproblem was already solved
    if (dp[i][remaining] != -1) return dp[i][remaining];

    // Choice 1: skip company i entirely — move to next company
    int skip = dp_solve(i + 1, remaining, items);

    // Choice 2: take company i — only possible if its value fits in budget
    int take = 0;
    if (items[i].second <= remaining)
        // Add this company's stocks, then solve remaining companies
        // with the reduced budget (remaining - cost of company i)
        take = items[i].first + dp_solve(i + 1, remaining - items[i].second, items);

    // Store and return the better of the two choices
    dp[i][remaining] = max(skip, take);
    return dp[i][remaining];
}

/*
 * traceback()
 * -----------
 * After dp_solve() fills the memoization table, this function
 * walks forward through the table to reconstruct which companies
 * were actually selected in the optimal solution.
 *
 * At each company i, it re-evaluates the skip vs. take decision
 * using already-cached dp values. If taking company i leads to a
 * strictly better result than skipping, it was selected.
 *
 * Parameters:
 *   i         - starting company index (typically 0)
 *   remaining - starting budget (typically M)
 *   items     - list of companies as {stocks, value} pairs
 *
 * Returns:
 *   Vector of 0-based indices of the selected companies
 */
vector<int> traceback(int i, int remaining, const vector<pair<int,int>>& items) {
    vector<int> selected;

    while (i < (int)items.size() && remaining > 0) {

        // What is the best result if we skip company i?
        int skip = dp_solve(i + 1, remaining, items);

        // What is the best result if we take company i?
        int take = 0;
        if (items[i].second <= remaining)
            take = items[i].first + dp_solve(i + 1, remaining - items[i].second, items);

        if (take > skip) {
            // Taking company i was the better choice — record it
            selected.push_back(i);
            remaining -= items[i].second;  // deduct its cost from the budget
        }
        // Move to next company regardless of choice
        ++i;
    }

    return selected;
}

/*
 * stock_maximization_dp()
 * -----------------------
 * Driver function for the dynamic programming approach.
 * Initializes the memoization table, runs dp_solve() to find
 * the maximum stock count, then uses traceback() to recover
 * which companies were selected.
 *
 * Parameters:
 *   M     - total investment budget
 *   items - list of companies as {stocks, value} pairs
 *
 * Returns:
 *   A pair {max_stocks, best_indices}
 */
pair<int, vector<int>> stock_maximization_dp(int M,
                                              const vector<pair<int,int>>& items) {
    // Initialize memoization table with -1 (uncomputed)
    // Dimensions: n companies x (M+1) possible budget values
    dp.assign(items.size(), vector<int>(M + 1, -1));

    // Compute optimal stock count starting from company 0 with full budget M
    int best_stocks = dp_solve(0, M, items);

    // Recover the selected company indices via traceback
    vector<int> best_indices = traceback(0, M, items);

    return {best_stocks, best_indices};
}

/*
 * main()
 * ------
 * Entry point. Prompts the user to enter company data and budget,
 * calls the DP algorithm, then prints the results.
 */
int main() {
    // --- User Input: number of companies ---
    int n;
    cout << "Enter number of companies: ";
    cin >> n;

    // --- User Input: stocks and value for each company ---
    // Each item stored as a pair: {num_stocks, monetary_value}
    vector<pair<int,int>> items(n);
    cout << "Enter each company's stocks and value:\n";
    for (int i = 0; i < n; ++i) {
        cout << "  Company " << i << " - stocks: ";
        cin >> items[i].first;   // number of available stocks
        cout << "  Company " << i << " - value:  ";
        cin >> items[i].second;  // cumulative monetary value of those stocks
    }

    // --- User Input: investment budget ---
    int M;
    cout << "Enter budget (M): ";
    cin >> M;

    // Echo the input back for confirmation
    cout << "\nItems (stocks, value): ";
    for (auto& p : items) cout << "[" << p.first << "," << p.second << "] ";
    cout << "\nBudget M = " << M << "\n\n";

    // --- Run the dynamic programming algorithm ---
    auto [best_stocks, best_indices] = stock_maximization_dp(M, items);

    // --- Print Results ---
    cout << "Max stocks purchasable: " << best_stocks << "\n";

    // Print the 0-based indices of the selected companies
    cout << "Selected indices: [";
    for (int i = 0; i < (int)best_indices.size(); ++i) {
        if (i) cout << ", ";
        cout << best_indices[i];
    }
    cout << "]\n";

    // Tally and display total value spent
    int total_val = 0;
    for (int idx : best_indices) total_val += items[idx].second;
    cout << "Total value spent: " << total_val << " / " << M << "\n";

    return 0;
}
