#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;

// Represents each item with weight, value and value/weight ratio
struct Item {
    int weight, value;
    double ratio;   // ratio = value / weight → used for greedy upper bound
};

// Node representation in the Branch & Bound decision tree
struct Node {
    int level;      // Index of item being considered
    int profit;     // Total profit accumulated so far
    int weight;     // Total weight accumulated
    double bound;   // Upper bound (best possible profit from this node)
};

// Sort items based on ratio (highest ratio first)
// Helps in calculating optimistic (upper bound) profit
bool cmp(Item a, Item b) {
    return a.ratio > b.ratio;
}

// Function to calculate upper bound for a node
double findBound(Node u, int W, vector<Item> &items) {

    // If weight already exceeds capacity, no further profit possible
    if (u.weight >= W) return 0;

    double profitBound = u.profit; // start with current profit
    int totalWeight = u.weight;
    int i = u.level + 1;           // check next item from current level

    // Add full items greedily as long as totalWeight does not exceed W
    while (i < items.size() && totalWeight + items[i].weight <= W) {
        totalWeight += items[i].weight;
        profitBound += items[i].value;
        i++;
    }

    // If not all items fit fully, take fractional part of next item
    if (i < items.size())
        profitBound += (W - totalWeight) * items[i].ratio;

    return profitBound;  // maximum (optimistic) profit possible from this node
}

// Branch & Bound 0/1 Knapsack function
int knapsackBB(int W, vector<Item> &items) {

    // Sort items by descending value/weight ratio (greedy preparation)
    sort(items.begin(), items.end(), cmp);

    queue<Node> q;  // queue for BFS based node exploration
    Node u, v;

    // Start with root node (before selecting any item)
    u = {-1, 0, 0, 0};
    q.push(u);

    int maxProfit = 0;  // stores final best profit

    // BFS loop till queue becomes empty
    while (!q.empty()) {
        u = q.front(); 
        q.pop();

        // Next decision level (consider next item)
        v.level = u.level + 1;

        // ----------------------------------------------------
        // ✅ CASE 1: Include current item at v.level
        // ----------------------------------------------------
        v.weight = u.weight + items[v.level].weight;
        v.profit = u.profit + items[v.level].value;

        // Check if this branch is valid and improves profit
        if (v.weight <= W && v.profit > maxProfit)
            maxProfit = v.profit;

        // Calculate bound for this "include item" decision
        v.bound = findBound(v, W, items);

        // If bound is promising, explore further
        if (v.bound > maxProfit)
            q.push(v);

        // ----------------------------------------------------
        // ✅ CASE 2: Exclude current item
        // ----------------------------------------------------
        v.weight = u.weight;       // keep previous weight
        v.profit = u.profit;       // keep previous profit

        // Calculate bound for "exclude item" decision
        v.bound = findBound(v, W, items);

        // Only explore if potential profit is greater
        if (v.bound > maxProfit)
            q.push(v);
    }

    return maxProfit;
}

int main() {
    int W = 50;  // Maximum weight capacity of knapsack

    // Items: {weight, value}
    vector<Item> items = {
        {10, 60}, {20, 100}, {30, 120}
    };

    // Pre-calculate value/weight ratio
    for (auto &item : items)
        item.ratio = (double)item.value / item.weight;

    cout << "Maximum Profit = " << knapsackBB(W, items);
    return 0;
}
