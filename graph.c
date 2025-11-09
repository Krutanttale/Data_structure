#include <stdio.h>
#include <stdbool.h>

#define MAX_NODES 5

int adj[MAX_NODES][MAX_NODES] = {0};


bool DFS_isCyclicUtil(int v, bool visited[], int parent) {
    visited[v] = true;

    for (int i = 0; i < MAX_NODES; i++) {
        if (adj[v][i] == 1) {

            if (!visited[i]) {
                if (DFS_isCyclicUtil(i, visited, v)) {
                    return true;
                }
            }
            else if (i != parent) {
                return true; // Found a back edge!
            }
        }
    }
    return false;
}

int main() {
    bool visited[MAX_NODES] = {false};


    adj[0][1] = 1;
    adj[1][0] = 1;

    adj[1][2] = 1;
    adj[2][1] = 1;

    adj[2][0] = 1;
    adj[0][2] = 1;

    adj[3][4] = 1;
    adj[4][3] = 1;

    printf("--- Cycle Detection (Adjacency Matrix) ---\n");
    printf("Graph Edges (0-based): (0,1), (1,2), (2,0), (3,4)\n");

    bool cycle_found = false;

    for (int i = 0; i < MAX_NODES; i++) {
        if (!visited[i]) {
            if (DFS_isCyclicUtil(i, visited, -1)) {
                cycle_found = true;
                break;
            }
        }
    }

    printf("\n--- Result ---\n");
    if (cycle_found) {
        printf(" The graph contains a cycle.\n");
    } else {
        printf(" The graph does not contain a cycle.\n");
    }

    return 0;
}
