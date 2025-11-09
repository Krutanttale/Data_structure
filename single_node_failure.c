#include <stdio.h>

int main() {
    // Array where 1 means node is UP (Active), 0 means node is DOWN (Failed)
    int node_status[] = {1, 1, 0, 1, 1}; // Node 3 (index 2) is down
    int num_nodes = 5;
    int failed_count = 0;
    int failed_id = -1;

    printf("--- Checking Node Health (1=UP, 0=DOWN) ---\n");

    // Loop through all nodes to check their status
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %d status: %d\n", i + 1, node_status[i]);

        if (node_status[i] == 0) {
            failed_count++;
            failed_id = i + 1; // Store the ID (1-based index)
        }
    }

    printf("\n--- Result ---\n");

    // Check for single node failure
    if (failed_count == 1) {
        printf("✅ Single Node Failure Detected!\n");
        printf("   Failed Node ID: **%d**\n", failed_id);
    } else if (failed_count > 1) {
        printf("⚠️ Multiple failures detected (%d total).\n", failed_count);
    } else {
        printf("✨ All nodes are active (0 failures).\n");
    }

    return 0;
}
