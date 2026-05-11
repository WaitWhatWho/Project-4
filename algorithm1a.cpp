#include <iostream>
#include <vector>
using namespace std;

/*
 * subset_totals()
 * ---------------
 * Helper function that computes the total number of stocks and
 * the total monetary value for a given subset (candidate).
 *
 * Parameters:
 *   items     - full list of companies as {stocks, value} pairs
 *   candidate - list of indices into 'items' representing the subset
 *
 * Returns:
 *   A pair {total_stocks, total_value} for the subset
 */
pair<int,int> subset_totals(const vector<pair<int,int>>& items,
                             const vector<int>& candidate) {
    int stocks = 0, value = 0;

    // Accumulate stocks and value for each selected company index
    for (int idx : candidate) {
        stocks += items[idx].first;   // items[idx].first  = number of stocks
        value  += items[idx].second;  // items[idx].second = monetary value
    }

    return {stocks, value};
}

/*
 * stock_maximization_exhaustive()
 * --------------------------------
 * Core exhaustive algorithm. Iterates over every possible non-empty
 * subset of companies using a bitmask (an integer whose bits indicate
 * which companies are included in the current subset).
 *
 * For each subset:
 *   1. Build the candidate list from the set bits in the mask
 *   2. Compute total stocks and total value via subset_totals()
 *   3. If value is within budget AND stocks exceed the current best,
 *      update the best result
 *
 * Parameters:
 *   M     - total available budget (maximum allowable spend)
 *   items - list of companies as {stocks, value} pairs
 *
 * Returns:
 *   A pair {max_stocks, best_indices} where best_indices holds
 *   the 0-based indices of the selected companies
 */
pair<int, vector<int>> stock_maximization_exhaustive(int M,
                                                      const vector<pair<int,int>>& items) {
    int n = items.size();       // number of companies
    int best_stocks = 0;        // best (maximum) stock count found so far
    vector<int> best_candidate; // indices of companies in the best subset

    // Total number of subsets = 2^n
    // Start mask at 1 to skip the empty subset (mask = 0)
    int total_subsets = 1 << n;  // bit shift: equivalent to 2^n

    for (int mask = 1; mask < total_subsets; ++mask) {

        // Build the candidate list from the set bits of 'mask'
        // If bit i is set (1), company i is included in this subset
        vector<int> candidate;
        for (int i = 0; i < n; ++i)
            if (mask & (1 << i))       // bitwise AND to check if bit i is set
                candidate.push_back(i);

        // Compute total stocks and value for this candidate subset
        auto [stocks, value] = subset_totals(items, candidate);

        // Only consider subsets within budget; among those, keep
        // the one with the greatest total number of stocks
        if (value <= M && stocks > best_stocks) {
            best_stocks    = stocks;
            best_candidate = candidate;
        }
    }

    return {best_stocks, best_candidate};
}

/*
 * main()
 * ------
 * Entry point. Prompts the user to enter company data and budget,
 * calls the exhaustive algorithm, then prints the results.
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

    // --- Run the exhaustive algorithm ---
    auto [best_stocks, best_indices] = stock_maximization_exhaustive(M, items);

    // --- Print Results ---
    cout << "Max stocks purchasable: " << best_stocks << "\n";

    // Print the 0-based indices of the selected companies
    cout << "Selected indices: [";
    for (int i = 0; i < (int)best_indices.size(); ++i) {
        if (i) cout << ", ";
        cout << best_indices[i];
    }
    cout << "]\n";

    // Tally and display the total value spent
    int total_val = 0;
    for (int idx : best_indices) total_val += items[idx].second;
    cout << "Total value spent: " << total_val << " / " << M << "\n";

    return 0;
}
