#include <iostream>
#include <vector>
using namespace std;

int main() {
    int D;
    long long n;
    cin >> D >> n;

    // We have a complete binary tree of depth D with 2^D - 1 switches
    // All switches start closed (0)
    // When a ball hits a closed switch: it opens and ball goes left
    // When a ball hits an open switch: it closes and ball goes right

    // Position numbering: I believe positions refer to the final resting place
    // of the ball, numbered from 1 to 2^D from left to right

    int total_switches = (1 << D) - 1;
    int num_leaves = 1 << D;

    // Use 1-based indexing for the binary tree (heap representation)
    vector<bool> switches(total_switches + 1, false);

    int last_position = 0;

    // Simulate each ball
    for (long long ball = 0; ball < n; ball++) {
        int current = 1; // Start at root

        // Traverse down D-1 levels to reach a leaf position
        for (int level = 0; level < D; level++) {
            if (!switches[current]) {
                // Switch is closed, open it
                switches[current] = true;

                // Check if this is the last level (leaf)
                if (level == D - 1) {
                    // We're at a leaf position
                    last_position = current - (1 << D) + num_leaves;
                } else {
                    // Go left
                    current = current * 2;
                }
            } else {
                // Switch is open, close it
                switches[current] = false;

                // Check if this is the last level (leaf)
                if (level == D - 1) {
                    // We're at a leaf position
                    last_position = current - (1 << D) + num_leaves;
                } else {
                    // Go right
                    current = current * 2 + 1;
                }
            }
        }
    }

    // The problem asks for the final position
    // Based on the sample, for D=4 we expect position 10 for ball 3
    // Let me reconsider the tree structure

    // Actually, I think the positions might be numbered differently
    // Let's trace the sample manually:
    // D=4, n=3
    // Tree has 4 levels, leaves at positions 8-15 in heap indexing

    // Reset and try a different approach
    fill(switches.begin(), switches.end(), false);
    last_position = 0;
    vector<bool> leaf_states(num_leaves, false);

    for (long long ball = 0; ball < n; ball++) {
        int current = 1;
        int leaf_idx = 0;

        // Navigate the tree
        for (int level = 0; level < D - 1; level++) {
            if (!switches[current]) {
                switches[current] = true;
                leaf_idx = leaf_idx * 2; // Left
                current = current * 2;
            } else {
                switches[current] = false;
                leaf_idx = leaf_idx * 2 + 1; // Right
                current = current * 2 + 1;
            }
        }

        // Now we're at a parent of a leaf
        // Need to check the switch at this position to determine final leaf
        if (!switches[current]) {
            switches[current] = true;
            leaf_idx = leaf_idx * 2; // Left
        } else {
            switches[current] = false;
            leaf_idx = leaf_idx * 2 + 1; // Right
        }

        last_position = leaf_idx + 1;

        // Track which leaf has been visited
        // Actually, the problem asks for leaf node SWITCH states
        // This is confusing - if we only have 2^D - 1 switches
        // And 2^D leaves, then leaves don't have switches

        // Maybe the "leaf nodes" in the output refer to the last row of switches?
        // Those would be positions 8-15 in our heap for D=4

        // For now, let's track which leaf positions received balls
        leaf_states[leaf_idx] = true;
    }

    // Still not getting position 10... Let me try a completely different interpretation
    // What if the tree is numbered in-order rather than heap order?

    // Reset again
    vector<bool> tree(total_switches, false);
    last_position = 0;

    for (long long ball = 0; ball < n; ball++) {
        int node = 0; // 0-based index in array

        while (node < total_switches) {
            if (!tree[node]) {
                tree[node] = true;

                // Check if we're at a leaf level
                int level = 0;
                int temp = node + 1;
                while (temp > 1) {
                    temp /= 2;
                    level++;
                }

                if (level == D - 1) {
                    // We're at the last level of switches
                    last_position = node + 1;
                    break;
                } else {
                    // Go to left child
                    node = node * 2 + 1;
                }
            } else {
                tree[node] = false;

                // Check if we're at a leaf level
                int level = 0;
                int temp = node + 1;
                while (temp > 1) {
                    temp /= 2;
                    level++;
                }

                if (level == D - 1) {
                    // We're at the last level of switches
                    last_position = node + 1;
                    break;
                } else {
                    // Go to right child
                    node = node * 2 + 2;
                }
            }
        }
    }

    cout << last_position << endl;

    // Output the states of the last row of switches
    // For D=4, this would be positions 8-15 (indices 7-14)
    int start_idx = (1 << (D-1)) - 1;
    int end_idx = (1 << D) - 2;

    for (int i = start_idx; i <= end_idx; i++) {
        cout << (tree[i] ? "1" : "0");
        if (i < end_idx) cout << " ";
    }
    cout << endl;

    return 0;
}