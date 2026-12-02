
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include "graph.h"

void dijkstra(Edge g[V][V], int startNode, int targetNode)
{
    if (startNode < 0 || startNode >= V ||
        targetNode < 0 || targetNode >= V) {
        printf("Invalid vertex\n");
        return;
    }

    int dist[V];
    int parent[V];
    bool visited[V];

    // Initialize distances, parents and visited array
    for (int i = 0; i < V; i++) {
        dist[i] = INT_MAX;
        parent[i] = -1;
        visited[i] = false;
    }

    dist[startNode] = 0;

    // Dijkstra's algorithm
    for (int count = 0; count < V; count++) {
        int u = -1;
        int min_dist = INT_MAX;

        // Find the unvisited vertex with minimum distance
        for (int i = 0; i < V; i++) {
            if (!visited[i] && dist[i] < min_dist) {
                min_dist = dist[i];
                u = i;
            }
        }

        // No more reachable vertices
        if (u == -1)
            break;

        visited[u] = true;

        // Destination shortest distance is finalized
        if (u == targetNode)
            break;

        // Relax outgoing edges
        for (int v = 0; v < V; v++) {
            if (g[u][v].exists &&
                !visited[v] &&
                g[u][v].weight >= 0 &&
                g[u][v].weight <= INT_MAX - dist[u]) {

                int new_dist = dist[u] + g[u][v].weight;

                if (new_dist < dist[v]) {
                    dist[v] = new_dist;
                    parent[v] = u;
                }
            }
        }
    }

    // Check whether the target is reachable
    if (dist[targetNode] == INT_MAX) {
        printf("No path exists from %d to %d\n",
               startNode, targetNode);
        return;
    }

    printf("Minimum cost from %d to %d: %d\n",
           startNode, targetNode, dist[targetNode]);

    // Reconstruct shortest path
    int path[V];
    int length = 0;

    for (int at = targetNode; at != -1; at = parent[at]) {
        path[length++] = at;
    }

    printf("Shortest path: ");

    for (int i = length - 1; i >= 0; i--) {
        printf("%d", path[i]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\n");
}
